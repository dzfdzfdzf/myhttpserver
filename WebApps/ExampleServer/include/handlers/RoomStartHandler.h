#ifndef ROOM_START_HANDLER_H
#define ROOM_START_HANDLER_H

#include "../include/ExampleServer.h"
#include "../../../HttpServer/include/router/RouterHandler.h"

class RoomStartHandler : public http::router::RouterHandler {
public:
    RoomStartHandler(ExampleServer* server);
    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;
private:
    ExampleServer* server_;
};

#endif // ROOM_START_HANDLER_H
