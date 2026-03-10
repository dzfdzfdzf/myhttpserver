#include "middleware/LoggingMiddleware.h"
#include "http/HttpRequest.h"
#include "http/HttpResponse.h"
#include <muduo/base/Logging.h>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>

using namespace http;
using namespace http::middleware;

void LoggingMiddleware::log(LogLevel level, const std::string& message) {
    switch (level) {
        case INFO:
            LOG_INFO << message;
            break;
        case DEBUG:
            LOG_DEBUG << message;
            break;
        case WARNING:
            LOG_WARN << message;
            break;
        case ERROR:
            LOG_ERROR << message;
            break;
    }
}

void LoggingMiddleware::before(HttpRequest& request) {
    // 记录请求信息
    std::stringstream requestInfo;
    requestInfo << "[Request] " 
                << (request.method() == HttpRequest::kGet ? "GET" : 
                    request.method() == HttpRequest::kPost ? "POST" : 
                    request.method() == HttpRequest::kHead ? "HEAD" : 
                    request.method() == HttpRequest::kPut ? "PUT" : 
                    request.method() == HttpRequest::kDelete ? "DELETE" : "UNKNOWN") << " " 
                << request.path() << " " 
                << request.getVersion();
    log(INFO, requestInfo.str());

    // 调用下一个中间件的before方法
    if (nextMiddleware_) {
        nextMiddleware_->before(request);
    }
}

void LoggingMiddleware::after(HttpResponse& response) {
    // 记录响应信息
    std::stringstream responseInfo;
    responseInfo << "[Response] " 
                 << response.getStatusCode();
    log(INFO, responseInfo.str());

    // 调用下一个中间件的after方法
    if (nextMiddleware_) {
        nextMiddleware_->after(response);
    }
}