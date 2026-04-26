#include "strategy/Strategy.h"
#include "core/Engine.h"

namespace quant {

void Strategy::buy(const std::string& symbol, double price, double volume) {
    if (m_engine) {
        Order order;
        order.symbol = symbol;
        order.price = price;
        order.volume = volume;
        order.side = OrderSide::BUY;
        order.status = OrderStatus::CREATED; 
        
        m_engine->sendOrder(order);
    }
}

void Strategy::sell(const std::string& symbol, double price, double volume) {
    if (m_engine) {
        Order order;
        order.symbol = symbol;
        order.price = price;
        order.volume = volume;
        order.side = OrderSide::SELL;
        order.status = OrderStatus::CREATED;
        
        m_engine->sendOrder(order);
    }
}

} // namespace quant