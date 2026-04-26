#pragma once
#include "strategy/Strategy.h"
#include <iostream>

namespace quant {

class SimpleStrategy : public Strategy {
public:
    void onBar(const Bar& bar) override {
        // 暂时只打印时间戳，证明引擎在动
        // std::cout << "策略收到数据: " << bar.datetime << " 价格: " << bar.close << std::endl;
    }
};

}