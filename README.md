# Pentagon Quant (PQ-Engine)

**Pentagon Quant** 是一款基于 C++20 开发的高性能、事件驱动型量化回测引擎。项目坚持“实事求是”的工程原则，拒绝过度封装，直面底层内存管理与数据流转，旨在为开发者提供一个透明、可控且极致高速的策略验证平台。



## 🌟 项目核心理念：五层模型 (The 5-Layer Architecture)

本项目严格遵循五层架构设计，确保系统各组件高度解耦，便于未来从回测无缝迁移至实盘：

1.  **数据接口层 (Data Interface - L1)**：基于 **Apache Arrow/Parquet** 的列式存储，实现 GB 级行情秒级加载。
2.  **核心总线层 (Core Bus - L2)**：自研事件驱动引擎，严格掌控时间轴，确保回测过程无“未来函数”。
3.  **策略逻辑层 (Strategy Logic - L3)**：插件化策略接口，支持多态扩展，让开发者专注于 alpha 逻辑。
4.  **撮合执行层 (Execution Simulator - L4)**：高仿真撮合逻辑，支持滑点模拟与成交状态机管理。
5.  **簿记层 (Portfolio/OMS - L5)**：严谨的资产负债表管理，精确记录每一分现金与持仓变动。

## 🚀 技术栈

* **语言标准**：C++20
* **构建系统**：CMake 3.20+
* **数据格式**：Apache Parquet (via Apache Arrow SDK)
* **包管理**：vcpkg
* **环境支持**：Windows (MSVC / UTF-8)

## 📦 快速开始

### 1. 环境准备
确保已安装 `vcpkg` 并集成到你的 IDE。安装必要依赖：
```bash
vcpkg install arrow[parquet]:x64-windows
```

### 2. 编译项目
```bash
mkdir build && cd build
cmake ..
cmake --build . --config Debug
```

### 3. 运行回测
将行情数据放入 `data/` 目录（Parquet 格式），运行生成的可执行文件即可在控制台查看回测报告。

## 📊 示例输出

```text
[Engine] 正在初始化數據層...
[Engine] 初始化完成，數據量: 241
[Match] 成交成功 | 價格: 280.00 | 數量: 1000
========================================
[Engine] 回測結束。
[Portfolio] 最終現金: 720000.00
[Portfolio] 最終權益: 1009770.00
========================================
```

## 🛠 开发路线图 (Roadmap)

- [x] 基于 Apache Arrow 的 Parquet 高速读取 (L1)
- [x] 事件驱动的核心引擎循环 (L2)
- [x] 基础策略回调接口 (L3)
- [x] 模拟撮合与订单状态管理 (L4)
- [x] 账户资金与持仓簿记 (L5)
- [ ] 增加手续费与印花税计算模块
- [ ] 引入技术指标库 (TA-Lib C++ 绑定)
- [ ] 多标的并行回测支持

## ⚖️ 许可

本项目采用 MIT 许可证。

---

**保持冷静，脚踏实地。**
*Developed with a focus on engineering integrity and performance.*