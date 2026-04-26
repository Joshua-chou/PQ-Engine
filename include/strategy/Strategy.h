#pragma once
#include "common/Types.h"
#include <memory>

namespace quant {

// 前向声明 Engine，避免循环包含
class Engine;

class Strategy {
public:
    Strategy() : m_engine(nullptr) {}
    virtual ~Strategy() = default;

    // 核心回调：每当新 Bar 产生时被调用
    virtual void onBar(const Bar& bar) = 0;

    // 绑定引擎，使策略具备下单能力
    void setEngine(Engine* engine) {
        m_engine = engine;
    }

protected:
    // 封装下单接口，方便派生类调用
    void buy(const std::string& symbol, double price, double volume);
    void sell(const std::string& symbol, double price, double volume);

    Engine* m_engine; // 指向总线的指针
};

} // namespace quant