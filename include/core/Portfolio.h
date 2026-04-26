#pragma once
#include <map>
#include <string>
#include <iostream>
#include "common/Types.h"

namespace quant {

class Portfolio {
public:
    Portfolio(double initial_cash = 1000000.0) 
        : m_cash(initial_cash), m_initial_equity(initial_cash) {}

    // 处理成交逻辑：更新现金和持仓
    void updateOnTrade(const Order& order, double fill_price) {
        double cost = fill_price * order.volume;
        
        if (order.side == OrderSide::BUY) {
            m_cash -= cost;
            auto& pos = m_positions[order.symbol];
            // 计算持仓成本
            double total_vol = pos.volume + order.volume;
            pos.avg_price = (pos.avg_price * pos.volume + cost) / total_vol;
            pos.volume = total_vol;
            pos.symbol = order.symbol;
        } else {
            m_cash += cost;
            m_positions[order.symbol].volume -= order.volume;
        }
    }

    double getCash() const { return m_cash; }

    // 计算当前总资产 (现金 + 持仓市值)
    double getTotalAsset(const std::string& symbol, double last_price) {
        return m_cash + m_positions[symbol].volume * last_price;
    }

private:
    double m_cash;
    double m_initial_equity;
    std::map<std::string, Position> m_positions; // 标的 -> 持仓
};

} // namespace quant