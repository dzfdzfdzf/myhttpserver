#ifndef AI_GAME_START_HANDLER_H
#define AI_GAME_START_HANDLER_H

#include "../../../HttpServer/include/router/RouterHandler.h"

class ExampleServer;

class AiGameStartHandler : public http::router::RouterHandler {
public:
    AiGameStartHandler(ExampleServer* server);
    ~AiGameStartHandler() = default;

    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;

private:
    ExampleServer* server_;
};

#endif // AI_GAME_START_HANDLER_H