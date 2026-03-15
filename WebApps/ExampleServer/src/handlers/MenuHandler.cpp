#include "../../include/handlers/MenuHandler.h"
#include "../../include/ExampleServer.h"
#include <fstream>

MenuHandler::MenuHandler(ExampleServer* server)
    : server_(server)
{}

void MenuHandler::handle(const http::HttpRequest& req, http::HttpResponse* resp)
{
    // 读取menu.html文件并返回
    std::string filePath = "../WebApps/ExampleServer/resource/menu.html";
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