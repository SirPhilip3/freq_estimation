# C++ class diagram

The diagram below documents the main classes in the C++ implementation. It can
be rendered by VS Code extensions that support Mermaid, or by opening the file
in a Mermaid-compatible Markdown viewer.

```mermaid
classDiagram
    class Sketch {
        <<abstract>>
        +insert(element: uint64_t) void
        +estimate(element: uint64_t) int64_t
    }

    class MisraGries {
        -table: vector<pair<uint64_t, uint64_t>>
        -k: size_t
        +MisraGries(epsilon: float)
        +insert(element: uint64_t) void
        +estimate(element: uint64_t) int64_t
        +printState() void
        +getK() size_t
    }

    class CountMin {
        -t: size_t
        -s: size_t
        -table: vector~vector~uint64_t~~
        -hashFunctions: vector~KWiseIndependentHashFamily~
        -conservativeUpdate: bool
        +CountMin(epsilon: float, delta: float, conservativeUpdate: bool)
        +insert(element: uint64_t) void
        +estimate(element: uint64_t) int64_t
        +printState() void
        +getT() size_t
        +getS() size_t
    }

    class CountSketch {
        -t: size_t
        -b: size_t
        -table: vector~vector~int64_t~~
        -bucketHashes: vector~KWiseIndependentHashFamily~
        -signHashes: vector~KWiseIndependentHashFamily~
        +CountSketch(error: float, delta: float)
        +insert(x: uint64_t) void
        +estimate(y: uint64_t) int64_t
        +printState() void
    }

    class KWiseIndependentHashFamily {
        -polynomialCoefficients: vector~uint64_t~
        -k: size_t
        -outputRange: size_t
        +KWiseIndependentHashFamily(k: size_t, outputRange: size_t, seed: int)
        +hash(x: uint64_t) size_t
    }

    class UniversalHash {
        -rand_a: long long
        -rand_b: long long
        -p: long long
        -m: long long
        +UniversalHash(m: long long)
        +hash(x: long long) long long
        +printState() void
    }

    class SketchManager {
        -misra_gries: unique_ptr~MisraGries~
        -count_min: unique_ptr~CountMin~
        -count_min_cu: unique_ptr~CountMin~
        -count_sketch: unique_ptr~CountSketch~
        -epsilon: float
        -delta: float
        -exact_counts: unordered_map~uint64_t, uint64_t~
        +validation_enabled: bool
        +enableMisraGries() void
        +enableCountMin() void
        +enableCountMinCU() void
        +enableCountSketch() void
        +insert(element: uint64_t) void
        +estimate(element: uint64_t) void
        +printState() void
        +validate(element: uint64_t) vector~ValidationResult~
    }

    class ValidationResult {
        <<struct>>
        +element: uint64_t
        +exact_count: uint64_t
        +sketch_estimate: int64_t
        +error: int64_t
        +sketch_name: string
    }

    class StreamService {
        -sketchManager: SketchManager&
        -stats: Stats
        -worker: thread
        +start() void
        +stop() void
        +status() bool
        +get_stats() Stats&
    }

    class OfflineStreamService {
        -sketchManager: SketchManager&
        -from_file: bool
        +run(input_stream: istream&) void
    }

    class TUI {
        -sketchManager: SketchManager&
        -streamService: StreamService&
        -commandHandlers: unordered_map~string, CommandHandler~
        -isOfflineMode: bool
        +running: bool
        +run() void
    }

    class Stats {
        -total_delay_stats: TimingStats
        -decypher_delay_stats: TimingStats
        -insertion_delay_stats: TimingStats
        +add_total_delay(nanoseconds: double) void
        +add_decypher_delay(nanoseconds: double) void
        +add_insertion_delay(nanoseconds: double) void
        +printStats() void
    }

    class TimingStats {
        <<struct>>
        +count: uint64_t
        +total_ns: double
        +minimum_ns: double
        +maximum_ns: double
        +mean_ns: double
        +variance_ns() double
        +add(duration_ns: double) void
    }

    Sketch <|-- MisraGries
    Sketch <|-- CountMin
    Sketch <|-- CountSketch

    SketchManager *-- "0..1" MisraGries : owns
    SketchManager *-- "0..1" CountMin : owns
    SketchManager *-- "0..1" CountSketch : owns
    SketchManager ..> ValidationResult : produces

    CountMin *-- "t" KWiseIndependentHashFamily : uses
    CountSketch *-- "2t" KWiseIndependentHashFamily : uses

    StreamService o--> SketchManager : references
    OfflineStreamService o--> SketchManager : references
    TUI o--> SketchManager : references
    TUI o--> StreamService : references
    StreamService *-- Stats : owns
    Stats *-- "3" TimingStats : contains

    note for CountMin "One instance is used for normal updates and another for conservative updates (CountMinCU)."
    note for UniversalHash "Standalone utility; current sketch implementations use KWiseIndependentHashFamily."
```

## Entry points

- `live_data_stream.cpp` creates `SketchManager`, `StreamService`, and `TUI`.
- `offline_data_stream.cpp` creates `SketchManager`, `OfflineStreamService`,
  and `TUI`.
