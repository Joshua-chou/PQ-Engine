#include "core/Engine.h"
#include <iostream>

namespace quant {

Engine::Engine() 
    : m_current_timestamp(0), 
      m_is_initialized(false),
      m_portfolio(1000000.0) { 
}

bool Engine::initialize(const std::string& data_path) {
    std::cout << "[Engine] 正在初始化數據層..." << std::endl;

    if (!m_reader.loadData(data_path, m_data_pool)) {
        std::cerr << "[Engine] 數據加載失敗: " << data_path << std::endl;
        return false;
    }

    if (m_data_pool.empty()) {
        return false;
    }

    m_is_initialized = true;
    std::cout << "[Engine] 初始化完成，數據量: " << m_data_pool.size() << std::endl;
    return true;
}

void Engine::setStrategy(std::shared_ptr<Strategy> strategy) {
    m_strategy = strategy;
    if (m_strategy) {
        m_strategy->setEngine(this);
        std::cout << "[Engine] 策略掛載成功。" << std::endl;
    }
}

void Engine::run() {
    if (!m_is_initialized) return;

    // 假设当前回测的标的代码，可以从文件名解析或手动指定
    std::string current_symbol = "300476"; 

    for (const auto& bar : m_data_pool) {
        m_current_timestamp = bar.datetime;

        // 1. L4 撮合逻辑
        if (!m_pending_orders.empty()) {
            matchOrders(bar);
        }

        // 2. L3 策略逻辑分发
        if (m_strategy) {
            m_strategy->onBar(bar);
        }
    }

    // 3. 回测总结
    double final_price = m_data_pool.back().close;
    std::cout << "========================================" << std::endl;
    std::cout << "[Engine] 回測結束。" << std::endl;
    std::cout << "[Portfolio] 最終現金: " << m_portfolio.getCash() << std::endl;
    // 传入 symbol 以便 Portfolio 计算持仓市值
    std::cout << "[Portfolio] 最終權益: " << m_portfolio.getTotalAsset(current_symbol, final_price) << std::endl;
    std::cout << "========================================" << std::endl;
}

void Engine::matchOrders(const Bar& current_bar) {
    for (auto& order : m_pending_orders) {
        // 既然 Bar 里没 symbol，我们默认成交当前处理的标的
        double fill_price = current_bar.close; 
        
        order.status = OrderStatus::FILLED;
        m_portfolio.updateOnTrade(order, fill_price);

        std::cout << "[Match] 成交成功 | 價格: " << fill_price 
                  << " | 數量: " << order.volume << std::endl;
    }
    m_pending_orders.clear();
}

} // namespace quant