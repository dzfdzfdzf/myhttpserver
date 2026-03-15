#include "../../include/handlers/LogoutHandler.h"
#include "../../include/ExampleServer.h"

LogoutHandler::LogoutHandler(ExampleServer* server)
    : server_(server)
{}

void LogoutHandler::handle(const http::HttpRequest& req, http::HttpResponse* resp)
{
    try {
        // 获取会话ID
        std::string sessionId = req.getCookie("session_id");
        
        // 销毁会话
        if (!sessionId.empty() && server_->getSessionManager()) {
            server_->getSessionManager()->destroySession(sessionId);
        }
        
        // 删除会话Cookie
        resp->addHeader("Set-Cookie", "session_id=; Path=/; HttpOnly; Expires=Thu, 01 Jan 1970 00:00:00 GMT");
        
        resp->setStatusCode(http::HttpResponse::k200Ok);
        resp->setStatusMessage("OK");
        resp->setContentType("application/json");
        std::string body = R"({"message":"Logged out successfully","status":"success"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
    } catch (const std::exception& e) {
        // 处理异常
        resp->setStatusCode(http::HttpResponse::k500InternalServerError);
        resp->setStatusMessage("Internal Server Error");
        resp->setContentType("application/json");
        std::string body = R"({"message":"Internal server error","status":"error"})";
        resp->setContentLength(body.size());
        resp->setBody(body);
    }
}