#include "data/ParquetReader.h"
#include <iostream>
#include <arrow/api.h>
#include <arrow/io/api.h>
#include <parquet/arrow/reader.h>
#include <arrow/array.h>

namespace quant {

bool ParquetReader::loadData(const std::string& file_path, std::vector<Bar>& out_bars) {
    auto maybe_file = arrow::io::ReadableFile::Open(file_path);
    if (!maybe_file.ok()) {
        std::cerr << "[Data] 无法打开文件: " << file_path << std::endl;
        return false;
    }
    std::shared_ptr<arrow::io::ReadableFile> infile = maybe_file.ValueOrDie();

    auto reader_result = parquet::arrow::OpenFile(infile, arrow::default_memory_pool());
    if (!reader_result.ok()) {
        std::cerr << "[Data] 初始化读取器失败" << std::endl;
        return false;
    }
    std::unique_ptr<parquet::arrow::FileReader> reader = std::move(reader_result).ValueOrDie();

    std::shared_ptr<arrow::Table> table;
    arrow::Status st = reader->ReadTable(&table);
    if (!st.ok()) return false;

    extractColumnData(table, out_bars);
    return true;
}

void ParquetReader::extractColumnData(const std::shared_ptr<arrow::Table>& table, std::vector<Bar>& out_bars) {
    int64_t num_rows = table->num_rows();
    if (num_rows == 0) return;
    out_bars.reserve(num_rows);

    // 务必确保列名与 Parquet 文件一致
    auto datetime_col = std::static_pointer_cast<arrow::Int64Array>(table->GetColumnByName("datetime")->chunk(0));
    auto open_col = std::static_pointer_cast<arrow::DoubleArray>(table->GetColumnByName("open")->chunk(0));
    auto high_col = std::static_pointer_cast<arrow::DoubleArray>(table->GetColumnByName("high")->chunk(0));
    auto low_col = std::static_pointer_cast<arrow::DoubleArray>(table->GetColumnByName("low")->chunk(0));
    auto close_col = std::static_pointer_cast<arrow::DoubleArray>(table->GetColumnByName("close")->chunk(0));
    auto vol_col = std::static_pointer_cast<arrow::DoubleArray>(table->GetColumnByName("volume")->chunk(0));

    for (int64_t i = 0; i < num_rows; ++i) {
        Bar bar;
        bar.datetime = datetime_col->Value(i);
        bar.open = open_col->Value(i);
        bar.high = high_col->Value(i);
        bar.low = low_col->Value(i);
        bar.close = close_col->Value(i);
        bar.volume = vol_col->Value(i);
        out_bars.push_back(bar);
    }
}

} // namespace quant