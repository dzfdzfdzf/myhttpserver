#include "../../include/handlers/AiGameMoveHandler.h"
#include "../../include/ExampleServer.h"
#include <string>

AiGameMoveHandler::AiGameMoveHandler(ExampleServer* server)
    : server_(server)
{}

// 简单的AI移动逻辑
void AiGameMoveHandler::handle(const http::HttpRequest& req, http::HttpResponse* resp)
{
    try {
        // 解析请求体
        auto requestBody = req.getBody();
        
        // 简单的解析方法，寻找x和y的值
        int playerX = 7;
        int playerY = 7;
        
        // 尝试从请求体中提取x和y
        size_t xStart = requestBody.find("x");
        size_t yStart = requestBody.find("y");
        
        if (xStart != std::string::npos) {
            size_t colonPos = requestBody.find(":", xStart);
            if (colonPos != std::string::npos) {
                size_t commaPos = requestBody.find(",", colonPos);
                if (commaPos == std::string::npos) {
                    commaPos = requestBody.find("}", colonPos);
                }
                if (commaPos != std::string::npos) {
                    playerX = std::stoi(requestBody.substr(colonPos + 1, commaPos - colonPos - 1));
                }
            }
        }
        
        if (yStart != std::string::npos) {
            size_t colonPos = requestBody.find(":", yStart);
            if (colonPos != std::string::npos) {
                size_t endPos = requestBody.find("}", colonPos);
                if (endPos != std::string::npos) {
                    playerY = std::stoi(requestBody.substr(colonPos + 1, endPos - colonPos - 1));
                }
            }
        }
        
        // 简单的AI逻辑：在玩家附近找一个空位
        int aiX = playerX;
        int aiY = playerY;
        
        // 尝试在玩家周围寻找空位
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (dx == 0 && dy == 0) continue;
                
                int nx = playerX + dx;
                int ny = playerY + dy;
                
                // 检查坐标是否在棋盘范围内
                if (nx >= 0 && nx < 15 && ny >= 0 && ny < 15) {
                    aiX = nx;
                    aiY = ny;
                    break;
                }
            }
        }
        
        // 如果玩家周围没有空位，随机选择一个位置
        if (aiX == playerX && aiY == playerY) {
            aiX = rand() % 15;
            aiY = rand() % 15;
        }
        
        // 构建响应
        std::string body = R"({"x":)" + std::to_string(aiX) + R"(,"y":)" + std::to_string(aiY) + R"(})";
        
        resp->setStatusCode(http::HttpResponse::k200Ok);
        resp->setStatusMessage("OK");
        resp->setContentType("application/json");
        resp->setContentLength(body.size());
        resp->setBody(body);
    } catch (const std::exception& e) {
        // 处理异常
        resp->setStatusCode(http::HttpResponse::k500InternalServerError);
        resp->setStatusMessage("Internal Server Error");
        resp->setContentType("application/json");
        std::string body = R"({"error":"Internal server error"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
    }
}
