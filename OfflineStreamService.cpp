#include "OfflineStreamService.hpp"

#include <sstream>

std::uint32_t ipv4_to_uint32(const std::string& ip) {
    std::stringstream ss(ip);
    std::string part;
    std::uint32_t out = 0;
    int shift = 24;

    while (std::getline(ss, part, '.')) {
        unsigned int octet = std::stoul(part);
        out |= (static_cast<std::uint32_t>(octet) << shift);
        shift -= 8;
    }

    return out;
}

void OfflineStreamService::run(std::istream& in) {
    std::string line;
    std::getline(in, line); // header
    std::size_t line_number = 0;
    while (std::getline(in, line)) {
        ++line_number;
        std::stringstream ss(line);
        std::string field;

        std::getline(ss, field, ','); // Row num
        std::getline(ss, field, ','); // flow id
        std::getline(ss, field, ','); // src ip

        // printf("Src IP: %s\n", field.c_str());
        std::uint32_t key = ipv4_to_uint32(field);
        sketchManager.insert(key);
        // printf("Inserted key: %u\n", key);
        if (line_number % 10000 == 0) {
            printf("Processed line: %zu\n", line_number);
        }

        // if (line_number > 10000) {
        //     break; //! Limit to 1 million lines for testing
        // }
        // printf("Processed line: %zu\n", line_number);
    }
    printf("integer conversion for test ip : 172.31.69.25 %u\n", ipv4_to_uint32("172.31.69.25"));
}