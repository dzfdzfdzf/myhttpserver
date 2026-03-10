#include "../../include/handlers/RegisterHandler.h"
#include "../../include/ExampleServer.h"

RegisterHandler::RegisterHandler(ExampleServer* server)
    : server_(server)
{}

void RegisterHandler::handle(const http::HttpRequest& req, http::HttpResponse* resp)
{
    // 简单的注册逻辑
    resp->setStatusCode(http::HttpResponse::k200Ok);
    resp->setStatusMessage("OK");
    resp->setContentType("application/json");
    resp->setBody(R"({"message":"Registration not implemented","status":"error"})");
}