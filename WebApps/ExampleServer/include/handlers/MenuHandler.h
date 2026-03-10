#ifndef MENU_HANDLER_H
#define MENU_HANDLER_H

#include "../../../HttpServer/include/router/RouterHandler.h"

class ExampleServer;

class MenuHandler : public http::router::RouterHandler {
public:
    MenuHandler(ExampleServer* server);
    ~MenuHandler() = default;

    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;

private:
    ExampleServer* server_;
};

#endif // MENU_HANDLER_H