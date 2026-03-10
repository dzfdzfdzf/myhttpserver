#include "../../include/handlers/LoginHandler.h"
#include "../../include/ExampleServer.h"
#include "../../../HttpServer/include/utils/MysqlUtil.h"

LoginHandler::LoginHandler(ExampleServer* server)
    : server_(server)
{}

void LoginHandler::handle(const http::HttpRequest& req, http::HttpResponse* resp)
{
    // 简单的登录逻辑
    resp->setStatusCode(http::HttpResponse::k200Ok);
    resp->setStatusMessage("OK");
    resp->setContentType("application/json");
    resp->setBody(R"({"message":"Invalid username or password","status":"error"})");
}