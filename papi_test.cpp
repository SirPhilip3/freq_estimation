#include <iostream>
#include <vector>
#include <cstdlib>
#include <papi.h>

// Helper function to handle PAPI errors
void handle_error(int retval) {
    std::cerr << "PAPI error " << retval << ": " << PAPI_strerror(retval) << std::endl;
    std::exit(1);
}

// Workload function: A stride-based array access to intentionally trigger cache misses
void run_workload(int size, int stride) {
    std::vector<int> data(size, 1);
    volatile long long sum = 0;
    
    // Large stride causes non-sequential memory accesses, driving up L1 cache misses
    for (int loop = 0; loop < 50; ++loop) {
        for (int i = 0; i < size; i += stride) {
            sum += data[i];
        }
    }
}

int main() {
    int retval;

    // 1. Initialize the PAPI Library
    retval = PAPI_library_init(PAPI_VER_CURRENT);
    if (retval != PAPI_VER_CURRENT) {
        std::cerr << "PAPI initialization failed!" << std::endl;
        return 1;
    }

    // 2. Create an EventSet
    int EventSet = PAPI_NULL;
    retval = PAPI_create_eventset(&EventSet);
    if (retval != PAPI_OK) handle_error(retval);

    // 3. Add the L1 Data Cache Miss event (PAPI_L1_DCM)
    retval = PAPI_add_event(EventSet, PAPI_L1_DCM);
    if (retval != PAPI_OK) {
        std::cerr << "PAPI_L1_DCM event is not available on this system/environment." << std::endl;
        handle_error(retval);
    }

    // 4. Start counting
    retval = PAPI_start(EventSet);
    if (retval != PAPI_OK) handle_error(retval);

    // Run the benchmark workload
    std::cout << "Running workload..." << std::endl;
    run_workload(10000000, 64);

    // 5. Stop counting and collect results
    long_long values[1];
    retval = PAPI_stop(EventSet, values);
    if (retval != PAPI_OK) handle_error(retval);

    // 6. Output the results
    std::cout << "---------------------------------------" << std::endl;
    std::cout << "L1 Data Cache Misses (PAPI_L1_DCM): " << values[0] << std::endl;
    std::cout << "---------------------------------------" << std::endl;

    // 7. Cleanup EventSet
    PAPI_cleanup_eventset(EventSet);
    PAPI_destroy_eventset(&EventSet);

    return 0;
}