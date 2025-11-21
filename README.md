# BoostAsioServer - 高性能异步TCP服务器

## 项目简介

BoostAsioServer 是一个基于 Boost.Asio 构建的高性能异步TCP服务器项目。该项目采用现代C++设计模式，实现了多线程I/O服务池、会话管理、消息处理等核心功能，适用于需要处理大量并发连接的网络应用场景。

## 核心特性

- 🚀 **高性能异步I/O** - 基于Boost.Asio的事件驱动网络编程模型
- 🔄 **多线程并发处理** - I/O服务池支持多核CPU充分利用
- 📡 **会话管理系统** - 完善的客户端连接管理和追踪
- 📨 **消息处理框架** - 基于回调函数的消息分发机制
- 🔒 **线程安全设计** - 完善的锁机制和线程同步
- 🛡️ **优雅退出机制** - 支持信号处理和资源清理

## 技术栈

### 核心依赖库

| 库名称 | 版本 | 用途 |
|--------|------|------|
| **Boost.Asio** | - | 异步I/O网络编程，提供TCP服务器功能 |
| **Boost.UUID** | - | 生成唯一会话标识符，用于会话管理 |
| **JsonCpp** | - | JSON消息解析和处理 |

### 开发环境
- **语言**: C++11/14/17
- **编译器**: Visual Studio (支持MSVC)
- **平台**: Windows

## 项目架构

### 核心组件

#### 1. I/O服务池 (`AsioIOServicePool`)
```cpp
// 多线程I/O服务池，支持负载均衡
class AsioIOServicePool : public Singleton<AsioIOServicePool>
```
- 实现多线程I/O服务池
- 使用round-robin算法分配I/O服务
- 充分利用多核CPU性能

#### 2. 服务器核心 (`Server`)
```cpp
// TCP服务器主类
class Server
```
- 管理TCP连接的接受和分发
- 维护活跃会话映射
- 处理连接的建立和清理

#### 3. 会话管理 (`Session`)
```cpp
// 客户端会话管理
class Session : public std::enable_shared_from_this<Session>
```
- 每个客户端连接对应一个Session对象
- 支持异步读写操作
- 实现消息队列和缓冲机制
- 使用UUID进行会话标识

#### 4. 逻辑处理系统 (`LogicSystem`)
```cpp
// 业务逻辑处理中心
class LogicSystem : public Singleton<LogicSystem>
```
- 独立的逻辑处理线程
- 基于回调函数的消息分发
- 支持多种消息类型处理
- 线程安全的消息队列

#### 5. 消息节点 (`MsgNode`)
```cpp
// 消息数据结构定义
class MsgNode, RecvNode, SendNode
```
- 定义消息的数据结构
- 支持消息头和消息体分离
- 实现发送和接收消息封装

#### 6. 单例模式 (`Singleton`)
```cpp
// 线程安全的单例模式模板
template <typename T> class Singleton
```
- 线程安全的单例实现
- 使用std::once_flag确保线程安全
- 用于全局资源管理

## 消息协议

### 消息格式
```
+------------------+------------------+------------------------+
|   消息总长度     |     消息ID      |       消息数据         |
|   (2 bytes)      |   (2 bytes)     |    (变长)              |
+------------------+------------------+------------------------+
```

### 协议常量
```cpp
#define MAX_LENGTH     2048    // 最大消息长度
#define HEAD_TOTAL_LEN 4       // 消息头总长度
#define HEAD_ID_LEN    2       // 消息ID长度
#define HEAD_DATA_LEN  2       // 数据长度字段长度
```

### 消息类型
```cpp
enum MSG_IDS {
    MSG_HELLO_WORD = 1001    // 示例消息类型
};
```

## 快速开始

### 编译要求
- Visual Studio 2017 或更高版本
- Boost库 (推荐1.70+)
- JsonCpp库

### 编译步骤
1. 确保已安装Boost和JsonCpp库
2. 打开 `boosttest.vcxproj` 项目文件
3. 配置库路径和包含目录
4. 编译项目

### 运行服务器
```cpp
// 服务器将在端口3333上启动
int main() {
    auto pool = AsioIOServicePool::GetInstance();
    asio::io_context ios;
    
    // 优雅退出信号处理
    boost::asio::signal_set signals(ios, SIGINT, SIGTERM);
    signals.async_wait([&ios, pool](auto, auto) {
        ios.stop();
        pool->Stop();
    });
    
    Server server(ios, 3333);
    std::cout << "Server started on port 3333..." << std::endl;
    ios.run();
    
    return 0;
}
```

## 性能特点

### 并发模型
- **异步I/O**: 基于事件驱动，避免线程阻塞
- **多线程池**: 充分利用多核CPU资源
- **无锁设计**: 关键路径采用无锁或细粒度锁

### 内存管理
- **智能指针**: 广泛使用shared_ptr管理对象生命周期
- **内存池**: 消息节点复用，减少内存分配开销
- **RAII**: 资源获取即初始化，确保资源正确释放

## 扩展指南

### 添加新消息类型
1. 在 `MSG_IDS` 枚举中定义新的消息ID
2. 在 `LogicSystem::RegisterCallBacks()` 中注册回调函数
3. 实现对应的消息处理函数

### 自定义业务逻辑
```cpp
// 在LogicSystem中添加新的回调函数
void CustomMessageCallback(std::shared_ptr<Session> session, 
                          short msg_id, 
                          string msg_data) {
    // 处理自定义消息逻辑
}
```

## 项目结构
```
asio编程/
├── main.cpp                 # 程序入口
├── Server.h/cpp            # TCP服务器实现
├── Session.h/cpp           # 会话管理
├── AsioIOServicePool.h/cpp # I/O服务池
├── LogicSystem.h/cpp       # 逻辑处理系统
├── MsgNode.h/cpp          # 消息节点定义
├── singleton.h            # 单例模式模板
├── boosttest.vcxproj      # Visual Studio项目文件
└── README.md              # 项目文档
```

## 许可证

本项目采用开源许可证，具体许可证信息请查看项目根目录下的LICENSE文件。

## 贡献指南

欢迎提交Issue和Pull Request来改进项目。在提交代码前，请确保：
- 代码符合项目的编码规范
- 添加必要的注释和文档
- 通过所有测试用例

## 联系方式

如有问题或建议，请通过以下方式联系：
- 提交GitHub Issue
- 发送邮件至项目维护者

---

**注意**: 这是一个学习和研究项目，在生产环境使用前请进行充分的测试和安全评估。