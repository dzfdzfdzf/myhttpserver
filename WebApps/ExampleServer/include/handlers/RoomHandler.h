#ifndef ROOM_HANDLER_H
#define ROOM_HANDLER_H

#include "../include/ExampleServer.h"
#include "../include/game/RoomManager.h"

class RoomHandler {
public:
    RoomHandler(ExampleServer* server);
    
    // 创建房间
    void handleCreateRoom(const http::HttpRequest& req, http::HttpResponse* resp);
    
    // 获取可用房间列表
    void handleListRooms(const http::HttpRequest& req, http::HttpResponse* resp);
    
    // 加入房间
    void handleJoinRoom(const http::HttpRequest& req, http::HttpResponse* resp);
    
    // 离开房间
    void handleLeaveRoom(const http::HttpRequest& req, http::HttpResponse* resp);
    
    // 落子
    void handleMove(const http::HttpRequest& req, http::HttpResponse* resp);
    
    // 获取房间状态
    void handleGetRoomStatus(const http::HttpRequest& req, http::HttpResponse* resp);
    
private:
    ExampleServer* server_;
    game::RoomManager& roomManager_;
    
    // 从请求中获取会话ID
    std::string getSessionId(const http::HttpRequest& req);
};

#endif // ROOM_HANDLER_H
