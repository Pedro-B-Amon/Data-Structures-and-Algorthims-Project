#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct UserCsvRecord {
    uint64_t id = 0;
    std::string raw_attributes;
    std::vector<std::string> attributes;
};

// Reads a CSV with header columns: id,attributes
// Splits pipe-separated attributes (e.g., "cpp|graphs|fpga")
std::vector<UserCsvRecord> load_users_csv(const std::string &csv_path);
