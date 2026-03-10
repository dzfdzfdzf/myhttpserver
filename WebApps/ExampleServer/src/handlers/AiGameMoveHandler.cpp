#include "../../include/handlers/AiGameMoveHandler.h"
#include "../../include/ExampleServer.h"

AiGameMoveHandler::AiGameMoveHandler(ExampleServer* server)
    : server_(server)
{}

void AiGameMoveHandler::handle(const http::HttpRequest& req, http::HttpResponse* resp)
{
    // 简单的AI移动逻辑
    resp->setStatusCode(http::HttpResponse::k200Ok);
    resp->setStatusMessage("OK");
    resp->setContentType("application/json");
    resp->setBody(R"({"x":5,"y":5})");
}