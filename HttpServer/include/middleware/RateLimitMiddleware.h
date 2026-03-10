#ifndef RATE_LIMIT_MIDDLEWARE_H
#define RATE_LIMIT_MIDDLEWARE_H

#include "Middleware.h"
#include "http/HttpResponse.h"
#include <unordered_map>
#include <chrono>
#include <mutex>

namespace http {
namespace middleware {

/**
 * 限流中间件
 * 限制客户端的请求速率
 */
class RateLimitMiddleware : public Middleware {
private:
    // 每个客户端的请求信息
    struct ClientInfo {
        int requestCount;
        std::chrono::steady_clock::time_point lastReset;
    };

    // 客户端请求记录
    std::unordered_map<std::string, ClientInfo> clientRequests;
    
    // 互斥锁
    std::mutex mutex_;

    // 配置参数
    int maxRequestsPerMinute;
    int windowSizeSeconds;

    // 清理过期记录
    void cleanupExpired();

public:
    /**
     * 构造函数
     * @param maxRequests 每分钟最大请求数
     * @param windowSize 时间窗口大小（秒）
     */
    RateLimitMiddleware(int maxRequests = 60, int windowSize = 60);
    ~RateLimitMiddleware() override = default;

    // 请求前处理
    void before(HttpRequest& request) override;
    
    // 响应后处理
    void after(HttpResponse& response) override;
};

} // namespace middleware
} // namespace http

#endif // RATE_LIMIT_MIDDLEWARE_H