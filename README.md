# HTTPServer

## 项目简介

这是一个基于 C++ 开发的高性能 HTTP 服务框架，使用 Muduo 网络库构建，旨在提供简洁、高效的 Web 应用开发基础。

## 核心功能

- **高性能网络处理**：基于 Muduo 库的事件驱动架构，支持高并发连接
- **完整的 HTTP 协议支持**：支持 HTTP 1.1 标准，包括请求解析、响应生成
- **灵活的路由系统**：支持静态路由和动态路由，便于 RESTful API 开发
- **中间件机制**：支持自定义中间件，可用于日志记录、认证、CORS 等功能
- **会话管理**：内置会话管理功能，支持用户状态保持
- **数据库集成**：内置数据库连接池，支持 MySQL 数据库操作
- **HTTPS 支持**：集成 OpenSSL，支持安全的 HTTPS 通信

## 技术栈

- **语言**：C++17
- **网络库**：Muduo
- **数据库**：MySQL
- **安全**：OpenSSL
- **构建工具**：CMake

## 项目结构

```
HTTPServer/
├── HttpServer/         # 核心框架代码
│   ├── include/        # 头文件
│   ├── src/            # 源代码
│   └── examples/       # 示例代码
├── WebApps/            # Web 应用示例
│   └── GomokuServer/   # 五子棋游戏服务器
├── CMakeLists.txt      # CMake 配置文件
└── README.md           # 项目说明
```

## 快速开始

### 环境要求

- C++17 兼容编译器
- CMake 3.10+
- Muduo 库
- MySQL 客户端库
- OpenSSL 库

### 构建和运行

```bash
# 构建项目
mkdir -p build
cd build
cmake ..
make -j$(nproc)

# 运行服务器
./simple_server -p 8080
```

## 性能特性

- **高并发处理**：基于事件驱动模型，能够处理大量并发连接
- **低延迟**：优化的请求处理流程，响应速度快
- **内存高效**：合理的内存管理，减少内存占用
- **可扩展性**：模块化设计，易于扩展新功能

## 应用示例

框架包含一个五子棋游戏服务器示例，展示了如何使用框架构建完整的 Web 应用：

- 用户注册和登录
- 游戏房间管理
- AI 对战功能
- 游戏状态管理

## 开发指南

### 路由配置

```cpp
// 注册路由
httpServer_.Get("/", std::make_shared<EntryHandler>(this));
httpServer_.Post("/login", std::make_shared<LoginHandler>(this));
httpServer_.Post("/register", std::make_shared<RegisterHandler>(this));
```

### 中间件使用

```cpp
// 添加中间件
auto corsMiddleware = std::make_shared<http::middleware::CorsMiddleware>();
httpServer_.addMiddleware(corsMiddleware);
```

## 项目亮点

1. **模块化设计**：清晰的代码结构，便于维护和扩展
2. **性能优化**：针对网络 I/O 和请求处理进行了优化
3. **安全性**：内置安全特性，如 HTTPS 支持
4. **易用性**：简洁的 API 设计，易于使用
5. **可靠性**：完善的错误处理和日志记录

## 未来规划

- [ ] 支持 WebSocket 实时通信
- [ ] 添加模板渲染引擎
- [ ] 实现更多常用中间件
- [ ] 提供更丰富的数据库操作接口
- [ ] 支持负载均衡和集群部署

