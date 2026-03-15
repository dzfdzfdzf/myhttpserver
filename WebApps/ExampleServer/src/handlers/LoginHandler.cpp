#include "../../include/handlers/LoginHandler.h"
#include "../../include/ExampleServer.h"
#include "../../../HttpServer/include/utils/MysqlUtil.h"
#include <openssl/sha.h>
#include <sstream>
#include <iomanip>
#include <string>

LoginHandler::LoginHandler(ExampleServer* server)
    : server_(server)
{}

// 简单的JSON解析函数
static std::string getJsonValue(const std::string& json, const std::string& key)
{
    size_t keyPos = json.find('"' + key + '"');
    if (keyPos == std::string::npos) {
        return "";
    }
    
    size_t colonPos = json.find(':', keyPos);
    if (colonPos == std::string::npos) {
        return "";
    }
    
    size_t startPos = json.find('"', colonPos + 1);
    if (startPos == std::string::npos) {
        return "";
    }
    
    size_t endPos = json.find('"', startPos + 1);
    if (endPos == std::string::npos) {
        return "";
    }
    
    return json.substr(startPos + 1, endPos - startPos - 1);
}

static std::string sha256(const std::string& str)
{
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, str.c_str(), str.length());
    SHA256_Final(hash, &sha256);
    
    std::stringstream ss;
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++)
    {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
    }
    return ss.str();
}

void LoginHandler::handle(const http::HttpRequest& req, http::HttpResponse* resp)
{
    try {
        // 解析请求体
        auto requestBody = req.getBody();
        
        std::string username = getJsonValue(requestBody, "username");
        std::string password = getJsonValue(requestBody, "password");
        
        // 验证输入
        if (username.empty() || password.empty()) {
            resp->setStatusCode(http::HttpResponse::k400BadRequest);
            resp->setStatusMessage("Bad Request");
            resp->setContentType("application/json");
            std::string body = R"({"message":"Username and password are required","status":"error"})";
            resp->setContentLength(body.size());
            resp->setBody(body);
            return;
        }
        
        // 哈希密码
        std::string hashedPassword = sha256(password);
        
        // 验证用户
        http::MysqlUtil mysqlUtil;
        auto result = mysqlUtil.executeQuery(
            "SELECT id FROM users WHERE username = ? AND password = ?",
            username, hashedPassword
        );
        
        if (result && result->next()) {
            // 登录成功
            int userId = result->getInt("id");
            delete result;
            
            // 创建会话
            if (server_->getSessionManager()) {
                auto session = server_->getSessionManager()->getSession(req, resp);
                session->setValue("username", username);
                session->setValue("user_id", std::to_string(userId));
                server_->getSessionManager()->updateSession(session);
            }
            
            resp->setStatusCode(http::HttpResponse::k200Ok);
            resp->setStatusMessage("OK");
            resp->setContentType("application/json");
            std::string body = R"({"message":"Login successful","status":"success"})";
            resp->setContentLength(body.size());
            resp->setBody(body);
        } else {
            // 登录失败
            if (result) {
                delete result;
            }
            resp->setStatusCode(http::HttpResponse::k401Unauthorized);
            resp->setStatusMessage("Unauthorized");
            resp->setContentType("application/json");
            std::string body = R"({"message":"Invalid username or password","status":"error"})";
            resp->setContentLength(body.size());
            resp->setBody(body);
        }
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
