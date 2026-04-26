#pragma once
#include <cstdint>
#include <string>

namespace quant {

// 1. 基础行情单元
struct Bar {
    int64_t datetime;  // Unix 时间戳 (纳秒/毫秒)
    double open;
    double high;
    double low;
    double close;
    double volume;
    double amount;     // 成交额
};

// 2. 交易方向枚举
enum class Side {
    BUY,
    SELL
};

// 3. 订单状态枚举
enum class OrderStatus {
    CREATED,
    SUBMITTED,
    FILLED,        // 全部成交
    PARTIALLY_FILLED,
    CANCELLED,
    REJECTED
};

enum class OrderSide { BUY, SELL };

struct Order {
    std::string symbol;
    double price;
    double volume;
    OrderSide side;
    OrderStatus status;
    long long timestamp;
};

struct Position {
    std::string symbol;
    double volume = 0;
    double avg_price = 0;
};

} // namespace quant

