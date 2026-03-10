#ifndef EXAMPLE_SERVER_H
#define EXAMPLE_SERVER_H

#include "../../../HttpServer/include/http/HttpServer.h"
#include "../../../HttpServer/include/session/SessionManager.h"
#include "handlers/EntryHandler.h"
#include "handlers/LoginHandler.h"
#include "handlers/RegisterHandler.h"
#include "handlers/MenuHandler.h"
#include "handlers/AiGameStartHandler.h"
#include "handlers/LogoutHandler.h"
#include "handlers/AiGameMoveHandler.h"
#include "handlers/GameBackendHandler.h"

class ExampleServer {
public:
    ExampleServer(int port = 80, const std::string &name = "HttpServer");
    ~ExampleServer() = default;

    void setThreadNum(int numThreads);
    void start();
    int getCurOnline() const;
    int getMaxOnline() const;
    int getUserCount() const;

private:
    void initialize();
    void initializeSession();
    void initializeMiddleware();
    void initializeRouter();
    void setSessionManager(std::unique_ptr<http::session::SessionManager> sessionManager);
    std::shared_ptr<http::session::SessionManager> getSessionManager() const;

    http::HttpServer httpServer_;
    std::shared_ptr<http::session::SessionManager> sessionManager_;
    int maxOnline_;
};

#endif // EXAMPLE_SERVER_H