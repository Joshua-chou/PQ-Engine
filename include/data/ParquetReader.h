#pragma once

#include <string>
#include <vector>
#include <memory>
#include "common/Types.h"

// 别用前置声明了，直接包含，确保编译器知道 arrow::Table 是什么
#include <arrow/api.h>

namespace quant {

class ParquetReader {
public:
    ParquetReader() = default;
    ~ParquetReader() = default;

    bool loadData(const std::string& file_path, std::vector<Bar>& out_bars);

private:
    // 现在 arrow::Table 是完全可见的
    void extractColumnData(const std::shared_ptr<arrow::Table>& table, std::vector<Bar>& out_bars);
};

} // namespace quant