#ifndef LOGIN_HANDLER_H
#define LOGIN_HANDLER_H

#include "../../../HttpServer/include/router/RouterHandler.h"

class ExampleServer;

class LoginHandler : public http::router::RouterHandler {
public:
    LoginHandler(ExampleServer* server);
    ~LoginHandler() = default;

    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;

private:
    ExampleServer* server_;
};

#endif // LOGIN_HANDLER_H