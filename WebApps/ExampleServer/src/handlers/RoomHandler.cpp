#include "../../include/handlers/RoomHandler.h"

RoomHandler::RoomHandler(ExampleServer* server)
    : server_(server), roomManager_(game::RoomManager::getInstance())
{
}

std::string RoomHandler::getSessionId(const http::HttpRequest& req)
{
    return req.getCookie("sessionId");
}

void RoomHandler::handleCreateRoom(const http::HttpRequest& req, http::HttpResponse* resp)
{
    std::string sessionId = getSessionId(req);
    if (sessionId.empty()) {
        resp->setStatusCode(http::HttpResponse::k401Unauthorized);
        resp->setStatusMessage("Unauthorized");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Please login first"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    std::string roomId = roomManager_.createRoom(sessionId);
    
    resp->setStatusCode(http::HttpResponse::k200Ok);
    resp->setStatusMessage("OK");
    resp->setContentType("application/json");
    std::string body = R"({"roomId":")" + roomId + R"("})";
    resp->setContentLength(body.size());
    resp->setBody(body);
}

void RoomHandler::handleListRooms(const http::HttpRequest& req, http::HttpResponse* resp)
{
    std::string sessionId = getSessionId(req);
    if (sessionId.empty()) {
        resp->setStatusCode(http::HttpResponse::k401Unauthorized);
        resp->setStatusMessage("Unauthorized");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Please login first"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    std::vector<std::string> rooms = roomManager_.getAvailableRooms();
    
    // 构建JSON响应
    std::string body = R"({"rooms":[)";
    for (size_t i = 0; i < rooms.size(); i++) {
        body += "\"" + rooms[i] + "\"";
        if (i < rooms.size() - 1) {
            body += ",";
        }
    }
    body += R"(]})";
    
    resp->setStatusCode(http::HttpResponse::k200Ok);
    resp->setStatusMessage("OK");
    resp->setContentType("application/json");
    resp->setContentLength(body.size());
    resp->setBody(body);
}

void RoomHandler::handleJoinRoom(const http::HttpRequest& req, http::HttpResponse* resp)
{
    std::string sessionId = getSessionId(req);
    if (sessionId.empty()) {
        resp->setStatusCode(http::HttpResponse::k401Unauthorized);
        resp->setStatusMessage("Unauthorized");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Please login first"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    // 解析请求体
    auto requestBody = req.getBody();
    size_t roomIdPos = requestBody.find("roomId");
    if (roomIdPos == std::string::npos) {
        resp->setStatusCode(http::HttpResponse::k400BadRequest);
        resp->setStatusMessage("Bad Request");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Missing roomId"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    size_t colonPos = requestBody.find(":", roomIdPos);
    size_t commaPos = requestBody.find(",", colonPos);
    if (commaPos == std::string::npos) {
        commaPos = requestBody.find("}", colonPos);
    }
    std::string roomId = requestBody.substr(colonPos + 1, commaPos - colonPos - 1);
    // 移除引号
    roomId = roomId.substr(1, roomId.size() - 2);
    
    bool success = roomManager_.joinRoom(roomId, sessionId);
    if (!success) {
        resp->setStatusCode(http::HttpResponse::k400BadRequest);
        resp->setStatusMessage("Bad Request");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Failed to join room"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    resp->setStatusCode(http::HttpResponse::k200Ok);
    resp->setStatusMessage("OK");
    resp->setContentType("application/json");
    std::string body = R"({"status":"success"})";
    resp->setContentLength(body.size());
    resp->setBody(body);
}

void RoomHandler::handleLeaveRoom(const http::HttpRequest& req, http::HttpResponse* resp)
{
    std::string sessionId = getSessionId(req);
    if (sessionId.empty()) {
        resp->setStatusCode(http::HttpResponse::k401Unauthorized);
        resp->setStatusMessage("Unauthorized");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Please login first"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    // 解析请求体
    auto requestBody = req.getBody();
    size_t roomIdPos = requestBody.find("roomId");
    if (roomIdPos == std::string::npos) {
        resp->setStatusCode(http::HttpResponse::k400BadRequest);
        resp->setStatusMessage("Bad Request");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Missing roomId"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    size_t colonPos = requestBody.find(":", roomIdPos);
    size_t commaPos = requestBody.find(",", colonPos);
    if (commaPos == std::string::npos) {
        commaPos = requestBody.find("}", colonPos);
    }
    std::string roomId = requestBody.substr(colonPos + 1, commaPos - colonPos - 1);
    // 移除引号
    roomId = roomId.substr(1, roomId.size() - 2);
    
    bool success = roomManager_.leaveRoom(roomId, sessionId);
    if (!success) {
        resp->setStatusCode(http::HttpResponse::k400BadRequest);
        resp->setStatusMessage("Bad Request");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Failed to leave room"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    resp->setStatusCode(http::HttpResponse::k200Ok);
    resp->setStatusMessage("OK");
    resp->setContentType("application/json");
    std::string body = R"({"status":"success"})";
    resp->setContentLength(body.size());
    resp->setBody(body);
}

void RoomHandler::handleMove(const http::HttpRequest& req, http::HttpResponse* resp)
{
    std::string sessionId = getSessionId(req);
    if (sessionId.empty()) {
        resp->setStatusCode(http::HttpResponse::k401Unauthorized);
        resp->setStatusMessage("Unauthorized");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Please login first"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    // 解析请求体
    auto requestBody = req.getBody();
    size_t roomIdPos = requestBody.find("roomId");
    size_t xPos = requestBody.find("x");
    size_t yPos = requestBody.find("y");
    
    if (roomIdPos == std::string::npos || xPos == std::string::npos || yPos == std::string::npos) {
        resp->setStatusCode(http::HttpResponse::k400BadRequest);
        resp->setStatusMessage("Bad Request");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Missing roomId, x, or y"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    // 提取roomId
    size_t roomIdColonPos = requestBody.find(":", roomIdPos);
    size_t roomIdCommaPos = requestBody.find(",", roomIdColonPos);
    std::string roomId = requestBody.substr(roomIdColonPos + 1, roomIdCommaPos - roomIdColonPos - 1);
    // 移除引号
    roomId = roomId.substr(1, roomId.size() - 2);
    
    // 提取x和y
    int x = std::stoi(requestBody.substr(requestBody.find(":", xPos) + 1, requestBody.find(",", requestBody.find(":", xPos)) - requestBody.find(":", xPos) - 1));
    int y = std::stoi(requestBody.substr(requestBody.find(":", yPos) + 1, requestBody.find("}", requestBody.find(":", yPos)) - requestBody.find(":", yPos) - 1));
    
    auto room = roomManager_.getRoom(roomId);
    if (!room) {
        resp->setStatusCode(http::HttpResponse::k404NotFound);
        resp->setStatusMessage("Not Found");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Room not found"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    if (!room->hasPlayer(sessionId)) {
        resp->setStatusCode(http::HttpResponse::k403Forbidden);
        resp->setStatusMessage("Forbidden");
        resp->setContentType("application/json");
        std::string body = R"({"error":"You are not in this room"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    // 检查是否是当前玩家的回合
    int currentPlayer = room->getCurrentPlayer();
    int playerId = room->isHost(sessionId) ? 1 : 2;
    if (currentPlayer != playerId) {
        resp->setStatusCode(http::HttpResponse::k400BadRequest);
        resp->setStatusMessage("Bad Request");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Not your turn"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    // 检查位置是否有效
    auto board = room->getBoard();
    if (x < 0 || x >= 15 || y < 0 || y >= 15 || board[y][x] != 0) {
        resp->setStatusCode(http::HttpResponse::k400BadRequest);
        resp->setStatusMessage("Bad Request");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Invalid move"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    // 落子
    board[y][x] = playerId;
    room->setBoard(board);
    
    // 检查胜负
    bool win = false;
    // 检查水平方向
    int count = 0;
    for (int i = std::max(0, x - 4); i <= std::min(14, x + 4); i++) {
        if (board[y][i] == playerId) {
            count++;
            if (count == 5) {
                win = true;
                break;
            }
        } else {
            count = 0;
        }
    }
    
    // 检查垂直方向
    if (!win) {
        count = 0;
        for (int i = std::max(0, y - 4); i <= std::min(14, y + 4); i++) {
            if (board[i][x] == playerId) {
                count++;
                if (count == 5) {
                    win = true;
                    break;
                }
            } else {
                count = 0;
            }
        }
    }
    
    // 检查左上到右下方向
    if (!win) {
        count = 0;
        for (int i = -4; i <= 4; i++) {
            int nx = x + i;
            int ny = y + i;
            if (nx >= 0 && nx < 15 && ny >= 0 && ny < 15) {
                if (board[ny][nx] == playerId) {
                    count++;
                    if (count == 5) {
                        win = true;
                        break;
                    }
                } else {
                    count = 0;
                }
            }
        }
    }
    
    // 检查右上到左下方向
    if (!win) {
        count = 0;
        for (int i = -4; i <= 4; i++) {
            int nx = x + i;
            int ny = y - i;
            if (nx >= 0 && nx < 15 && ny >= 0 && ny < 15) {
                if (board[ny][nx] == playerId) {
                    count++;
                    if (count == 5) {
                        win = true;
                        break;
                    }
                } else {
                    count = 0;
                }
            }
        }
    }
    
    // 切换玩家
    if (!win) {
        room->setCurrentPlayer(currentPlayer == 1 ? 2 : 1);
    } else {
        // 游戏结束，将当前玩家设置为0
        room->setCurrentPlayer(0);
    }
    
    // 构建响应
    std::string body = R"({"x":)" + std::to_string(x) + R"(,"y":)" + std::to_string(y) + R"(,"win":)" + (win ? "true" : "false") + R"(})";
    
    resp->setStatusCode(http::HttpResponse::k200Ok);
    resp->setStatusMessage("OK");
    resp->setContentType("application/json");
    resp->setContentLength(body.size());
    resp->setBody(body);
}

void RoomHandler::handleGetRoomStatus(const http::HttpRequest& req, http::HttpResponse* resp)
{
    std::string sessionId = getSessionId(req);
    if (sessionId.empty()) {
        resp->setStatusCode(http::HttpResponse::k401Unauthorized);
        resp->setStatusMessage("Unauthorized");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Please login first"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    // 解析请求体
    auto requestBody = req.getBody();
    size_t roomIdPos = requestBody.find("roomId");
    if (roomIdPos == std::string::npos) {
        resp->setStatusCode(http::HttpResponse::k400BadRequest);
        resp->setStatusMessage("Bad Request");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Missing roomId"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    size_t colonPos = requestBody.find(":", roomIdPos);
    size_t commaPos = requestBody.find(",", colonPos);
    if (commaPos == std::string::npos) {
        commaPos = requestBody.find("}", colonPos);
    }
    std::string roomId = requestBody.substr(colonPos + 1, commaPos - colonPos - 1);
    // 移除引号
    roomId = roomId.substr(1, roomId.size() - 2);
    
    auto room = roomManager_.getRoom(roomId);
    if (!room) {
        resp->setStatusCode(http::HttpResponse::k404NotFound);
        resp->setStatusMessage("Not Found");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Room not found"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    if (!room->hasPlayer(sessionId)) {
        resp->setStatusCode(http::HttpResponse::k403Forbidden);
        resp->setStatusMessage("Forbidden");
        resp->setContentType("application/json");
        std::string body = R"({"error":"You are not in this room"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
        return;
    }
    
    // 检查游戏是否结束（当前玩家为0表示游戏结束）
    bool gameEnded = (room->getCurrentPlayer() == 0);
    
    // 构建响应
    std::string body = R"({"currentPlayer":)" + std::to_string(room->getCurrentPlayer()) + R"(,"isFull":)" + (room->isFull() ? "true" : "false") + R"(,"gameEnded":)" + (gameEnded ? "true" : "false") + R"(,"board":[)";
    
    // 添加棋盘状态
    auto board = room->getBoard();
    for (size_t y = 0; y < board.size(); y++) {
        body += "[";
        for (size_t x = 0; x < board[y].size(); x++) {
            body += std::to_string(board[y][x]);
            if (x < board[y].size() - 1) {
                body += ",";
            }
        }
        body += "]";
        if (y < board.size() - 1) {
            body += ",";
        }
    }
    body += "]}";
    
    resp->setStatusCode(http::HttpResponse::k200Ok);
    resp->setStatusMessage("OK");
    resp->setContentType("application/json");
    resp->setContentLength(body.size());
    resp->setBody(body);
}
