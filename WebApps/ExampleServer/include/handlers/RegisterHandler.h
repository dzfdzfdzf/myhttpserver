#ifndef REGISTER_HANDLER_H
#define REGISTER_HANDLER_H

#include "../../../HttpServer/include/router/RouterHandler.h"

class ExampleServer;

class RegisterHandler : public http::router::RouterHandler {
public:
    RegisterHandler(ExampleServer* server);
    ~RegisterHandler() = default;

    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;

private:
    ExampleServer* server_;
};

#endif // REGISTER_HANDLER_H