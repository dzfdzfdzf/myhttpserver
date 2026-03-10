#ifndef GAME_BACKEND_HANDLER_H
#define GAME_BACKEND_HANDLER_H

#include "../../../HttpServer/include/router/RouterHandler.h"

class ExampleServer;

class GameBackendHandler : public http::router::RouterHandler {
public:
    GameBackendHandler(ExampleServer* server);
    ~GameBackendHandler() = default;

    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;

private:
    ExampleServer* server_;
};

#endif // GAME_BACKEND_HANDLER_H