#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <memory>
#include <filesystem>
#include "core/Engine.h"
#include "strategy/Strategy.h"

namespace quant {
class TestStrategy : public Strategy {
public:
    void onBar(const Bar& bar) override {
        static bool bought = false;
        // 实事求是的简单逻辑：当价格跌破某个值且没买过时，全仓买入
        if (!bought && bar.close < 290.0) {
            Order order;
            order.symbol = "300476";
            order.side = OrderSide::BUY;
            order.volume = 1000; // 假设买1000股
            order.price = bar.close;
            
            // 通过引用的方式调用 engine 发单
            // (注意：你可能需要给 Strategy 增加一个设置 Engine 指针的函数)
            m_engine->sendOrder(order); 
            bought = true;
        }
    }
};

}



int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001); 
#endif
    std::cout << "当前程序运行的实际路径是: " << std::filesystem::current_path() << std::endl;
    std::cout << "--- QuantEngine Start ---" << std::endl;

    std::string data_path = "../../data/300476_1m.parquet";
    // 示例路径，请根据你电脑的实际位置修改
// std::string data_path = "D:/workspace/code/QuantEngine/data/300476_1m.parquet";
    
    auto engine = std::make_unique<quant::Engine>();
    if (!engine->initialize(data_path)) {
        std::cerr << "Engine Init Failed" << std::endl;
        return -1;
    }

    auto my_strategy = std::make_shared<quant::TestStrategy>();
    engine->setStrategy(my_strategy);
    engine->run();

    return 0;
}