#ifndef AI_GAME_MOVE_HANDLER_H
#define AI_GAME_MOVE_HANDLER_H

#include "../../../HttpServer/include/router/RouterHandler.h"

class ExampleServer;

class AiGameMoveHandler : public http::router::RouterHandler {
public:
    AiGameMoveHandler(ExampleServer* server);
    ~AiGameMoveHandler() = default;

    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;

private:
    ExampleServer* server_;
};

#endif // AI_GAME_MOVE_HANDLER_H