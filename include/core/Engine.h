#pragma once
#include <vector>
#include <memory>
#include <string>
#include "common/Types.h"
#include "data/ParquetReader.h"
#include "strategy/Strategy.h"
#include "Portfolio.h"

namespace quant {

class Engine {
public:
    Engine();
    ~Engine() = default;

    /**
     * @brief 初始化引擎，從 Parquet 載入行情數據
     */
    bool initialize(const std::string& data_path);

    /**
     * @brief 掛載用戶策略
     */
    void setStrategy(std::shared_ptr<Strategy> strategy);

    /**
     * @brief 啟動回測循環
     */
    void run();

    void sendOrder(const Order& order) {
        m_pending_orders.push_back(order);
    }

private:
    // 行情數據池
    std::vector<Bar> m_data_pool;
    
    // 用戶策略實例
    std::shared_ptr<Strategy> m_strategy;

    // 當前引擎狀態
    int64_t m_current_timestamp;
    bool m_is_initialized;

    // 內部組件：數據讀取器
    ParquetReader m_reader;


    // 内部撮合逻辑 (L4)
    void matchOrders(const Bar& current_bar);

    Portfolio m_portfolio;                // 簿记层 (L5)
    std::vector<Order> m_pending_orders;  // 待处理订单池
};

} // namespace quant