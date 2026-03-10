#include "middleware/RateLimitMiddleware.h"
#include "http/HttpRequest.h"
#include "http/HttpResponse.h"
#include <muduo/base/Logging.h>
#include <string>
#include <chrono>

using namespace http;
using namespace http::middleware;

RateLimitMiddleware::RateLimitMiddleware(int maxRequests, int windowSize)
    : maxRequestsPerMinute(maxRequests), windowSizeSeconds(windowSize) {
}

void RateLimitMiddleware::cleanupExpired() {
    auto now = std::chrono::steady_clock::now();
    for (auto it = clientRequests.begin(); it != clientRequests.end();) {
        auto& clientInfo = it->second;
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
            now - clientInfo.lastReset).count();
        
        if (elapsed > windowSizeSeconds) {
            it = clientRequests.erase(it);
        } else {
            ++it;
        }
    }
}

void RateLimitMiddleware::before(HttpRequest& request) {
    std::lock_guard<std::mutex> lock(mutex_);

    // 清理过期记录
    cleanupExpired();

    // 使用请求路径作为客户端标识（简化实现）
    std::string clientAddr = request.path();

    // 检查客户端请求次数
    auto now = std::chrono::steady_clock::now();
    auto it = clientRequests.find(clientAddr);

    if (it == clientRequests.end()) {
        // 新客户端
        clientRequests[clientAddr] = {1, now};
    } else {
        // 现有客户端
        auto& clientInfo = it->second;
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
            now - clientInfo.lastReset).count();

        if (elapsed > windowSizeSeconds) {
            // 时间窗口已过，重置计数
            clientInfo.requestCount = 1;
            clientInfo.lastReset = now;
        } else {
            // 增加计数
            clientInfo.requestCount++;
            if (clientInfo.requestCount > maxRequestsPerMinute) {
                // 超出限制
                LOG_WARN << "Rate limit exceeded for path: " << clientAddr;
                // 注意：这里需要通过某种机制设置响应
                // 由于当前中间件架构限制，暂时只记录日志
            }
        }
    }

    // 调用下一个中间件的before方法
    if (nextMiddleware_) {
        nextMiddleware_->before(request);
    }
}

void RateLimitMiddleware::after(HttpResponse& response) {
    // 调用下一个中间件的after方法
    if (nextMiddleware_) {
        nextMiddleware_->after(response);
    }
}