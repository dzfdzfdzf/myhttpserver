#ifndef LOGGING_MIDDLEWARE_H
#define LOGGING_MIDDLEWARE_H

#include "Middleware.h"

namespace http {
namespace middleware {

/**
 * 日志中间件
 * 记录请求和响应信息
 */
class LoggingMiddleware : public Middleware {
private:
    // 日志级别
    enum LogLevel {
        INFO,
        DEBUG,
        WARNING,
        ERROR
    };

    // 记录日志
    void log(LogLevel level, const std::string& message);

public:
    LoggingMiddleware() = default;
    ~LoggingMiddleware() override = default;

    // 请求前处理
    void before(HttpRequest& request) override;
    
    // 响应后处理
    void after(HttpResponse& response) override;
};

} // namespace middleware
} // namespace http

#endif // LOGGING_MIDDLEWARE_H