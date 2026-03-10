#include "../../include/handlers/LogoutHandler.h"
#include "../../include/ExampleServer.h"

LogoutHandler::LogoutHandler(ExampleServer* server)
    : server_(server)
{}

void LogoutHandler::handle(const http::HttpRequest& req, http::HttpResponse* resp)
{
    // 简单的登出逻辑
    resp->setStatusCode(http::HttpResponse::k200Ok);
    resp->setStatusMessage("OK");
    resp->setContentType("application/json");
    resp->setBody(R"({"message":"Logged out successfully","status":"success"})");
}