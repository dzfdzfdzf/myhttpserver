#ifndef LOGOUT_HANDLER_H
#define LOGOUT_HANDLER_H

#include "../../../HttpServer/include/router/RouterHandler.h"

class ExampleServer;

class LogoutHandler : public http::router::RouterHandler {
public:
    LogoutHandler(ExampleServer* server);
    ~LogoutHandler() = default;

    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;

private:
    ExampleServer* server_;
};

#endif // LOGOUT_HANDLER_H