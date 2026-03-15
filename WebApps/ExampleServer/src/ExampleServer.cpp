#include "../include/ExampleServer.h"
#include "../../../HttpServer/include/http/HttpRequest.h"
#include "../../../HttpServer/include/http/HttpResponse.h"
#include "../../../HttpServer/include/http/HttpServer.h"
#include "../../../HttpServer/include/utils/MysqlUtil.h"

using namespace http;

ExampleServer::ExampleServer(int port, const std::string &name)
    : httpServer_(port, name), maxOnline_(0)
{
    initialize();
}

void ExampleServer::setThreadNum(int numThreads)
{
    httpServer_.setThreadNum(numThreads);
}

void ExampleServer::start()
{
    httpServer_.start();
}

void ExampleServer::initialize()
{
    // 初始化数据库连接池
    http::MysqlUtil::init("tcp://127.0.0.1:3306", "root", "root", "Gomoku", 10);
    // 初始化会话
    initializeSession();
    // 初始化中间件
    initializeMiddleware();
    // 初始化路由
    initializeRouter();
}

void ExampleServer::initializeSession()
{
    // 创建会话存储
    auto sessionStorage = std::make_unique<http::session::MemorySessionStorage>();
    // 创建会话管理器
    auto sessionManager = std::make_unique<http::session::SessionManager>(std::move(sessionStorage));
    // 设置会话管理器
    setSessionManager(std::move(sessionManager));
}

void ExampleServer::initializeMiddleware()
{
    // 创建中间件
    auto corsMiddleware = std::make_shared<http::middleware::CorsMiddleware>();
    // 添加中间件
    httpServer_.addMiddleware(corsMiddleware);
}

void ExampleServer::initializeRouter()
{
    // 注册url回调处理器
    // 登录注册入口页面
    httpServer_.Get("/", std::make_shared<EntryHandler>(this));
    httpServer_.Get("/entry", std::make_shared<EntryHandler>(this));
    // 登录
    httpServer_.Post("/login", std::make_shared<LoginHandler>(this));
    // 注册
    httpServer_.Post("/register", std::make_shared<RegisterHandler>(this));
    // 登出
    httpServer_.Get("/user/logout", std::make_shared<LogoutHandler>(this));
    // 菜单页面
    httpServer_.Get("/menu", std::make_shared<MenuHandler>(this));
    // 开始对战ai
    httpServer_.Get("/aiBot/start", std::make_shared<AiGameStartHandler>(this));
    // 下棋
    httpServer_.Post("/aiBot/move", std::make_shared<AiGameMoveHandler>(this));
    // 重新开始对战ai
    httpServer_.Get("/aiBot/restart", 
    [this](const http::HttpRequest& req, http::HttpResponse* resp) {
            // 实现重启逻辑
    });
    // 房间对战
    httpServer_.Get("/room", std::make_shared<RoomStartHandler>(this));

    // 后台界面
    httpServer_.Get("/backend", std::make_shared<GameBackendHandler>(this));
    // 后台数据获取
    httpServer_.Get("/backend_data", [this](const http::HttpRequest& req, http::HttpResponse* resp) {
        int curOnline = getCurOnline();
        int maxOnline = getMaxOnline();
        int userCount = getUserCount();
        
        // 构建JSON响应
        std::string body = R"({"currentOnline":)" + std::to_string(curOnline) + 
                          R"(,"maxOnline":)" + std::to_string(maxOnline) + 
                          R"(,"userCount":)" + std::to_string(userCount) + R"(})";
        
        resp->setStatusCode(http::HttpResponse::k200Ok);
        resp->setStatusMessage("OK");
        resp->setContentType("application/json");
        resp->setContentLength(body.size());
        resp->setBody(body);
    });
    
    // 房间相关路由
    auto roomHandler = std::make_shared<RoomHandler>(this);
    // 创建房间
    httpServer_.Post("/room/create", [roomHandler](const http::HttpRequest& req, http::HttpResponse* resp) {
        roomHandler->handleCreateRoom(req, resp);
    });
    // 获取可用房间列表
    httpServer_.Get("/room/list", [roomHandler](const http::HttpRequest& req, http::HttpResponse* resp) {
        roomHandler->handleListRooms(req, resp);
    });
    // 加入房间
    httpServer_.Post("/room/join", [roomHandler](const http::HttpRequest& req, http::HttpResponse* resp) {
        roomHandler->handleJoinRoom(req, resp);
    });
    // 离开房间
    httpServer_.Post("/room/leave", [roomHandler](const http::HttpRequest& req, http::HttpResponse* resp) {
        roomHandler->handleLeaveRoom(req, resp);
    });
    // 落子
    httpServer_.Post("/room/move", [roomHandler](const http::HttpRequest& req, http::HttpResponse* resp) {
        roomHandler->handleMove(req, resp);
    });
    // 获取房间状态
    httpServer_.Post("/room/status", [roomHandler](const http::HttpRequest& req, http::HttpResponse* resp) {
        roomHandler->handleGetRoomStatus(req, resp);
    });
}

void ExampleServer::setSessionManager(std::unique_ptr<http::session::SessionManager> sessionManager)
{
    sessionManager_ = std::move(sessionManager);
}

std::shared_ptr<http::session::SessionManager> ExampleServer::getSessionManager() const
{
    return sessionManager_;
}

int ExampleServer::getCurOnline()
{
    if (sessionManager_)
    {
        size_t currentCount = sessionManager_->getSessionCount();
        // 更新最大在线数
        if (currentCount > maxOnline_)
        {
            maxOnline_ = currentCount;
        }
        return currentCount;
    }
    return 0;
}

int ExampleServer::getMaxOnline() const
{
    return maxOnline_;
}

int ExampleServer::getUserCount()
{
    // 从数据库中获取用户总数
    try
    {
        auto conn = http::db::DbConnectionPool::getInstance().getConnection();
        auto result = conn->executeQuery("SELECT COUNT(*) FROM users");
        if (result && result->next())
        {
            return result->getInt(1);
        }
    }
    catch (const std::exception& e)
    {
        // 处理异常
    }
    return 0;
}