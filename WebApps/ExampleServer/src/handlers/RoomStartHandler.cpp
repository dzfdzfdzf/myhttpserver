#include "../../include/handlers/RoomStartHandler.h"
#include <fstream>

RoomStartHandler::RoomStartHandler(ExampleServer* server)
    : server_(server)
{
}

void RoomStartHandler::handle(const http::HttpRequest& req, http::HttpResponse* resp)
{
    // 读取Room.html文件并返回
    std::string filePath = "../WebApps/ExampleServer/resource/Room.html";
    std::ifstream file(filePath);
    if (file.is_open()) {
        std::string content((std::istreambuf_iterator<char>(file)),
                           std::istreambuf_iterator<char>());
        resp->setStatusCode(http::HttpResponse::k200Ok);
        resp->setStatusMessage("OK");
        resp->setContentType("text/html");
        resp->setContentLength(content.size());
        resp->setBody(content);
    } else {
        resp->setStatusCode(http::HttpResponse::k404NotFound);
        resp->setStatusMessage("Not Found");
        resp->setCloseConnection(true);
    }
}
