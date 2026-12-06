#include "csv_loader.hpp"

#include "rapidcsv.h"
#include <sstream>
#include <utility>

std::vector<UserCsvRecord> load_users_csv(const std::string &csv_path) {
    rapidcsv::Document doc(csv_path, rapidcsv::LabelParams(0, -1),
                           rapidcsv::SeparatorParams(','),
                           rapidcsv::ConverterParams(),
                           rapidcsv::LineReaderParams(true, '#', true));

    const size_t row_count = doc.GetRowCount();
    std::vector<UserCsvRecord> records;
    records.reserve(row_count);

    for (size_t i = 0; i < row_count; ++i) {
        UserCsvRecord rec;
        rec.id = doc.GetCell<uint64_t>("id", i);

        try {
            rec.raw_attributes = doc.GetCell<std::string>("attributes", i);
        } catch (...) {
            rec.raw_attributes.clear();
        }

        if (!rec.raw_attributes.empty()) {
            std::stringstream ss(rec.raw_attributes);
            std::string token;
            while (std::getline(ss, token, '|')) {
                if (!token.empty()) {
                    rec.attributes.push_back(token);
                }
            }
        }

        records.push_back(std::move(rec));
    }

    return records;
}
