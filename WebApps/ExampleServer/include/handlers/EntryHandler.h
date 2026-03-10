#ifndef ENTRY_HANDLER_H
#define ENTRY_HANDLER_H

#include "../../../HttpServer/include/router/RouterHandler.h"

class ExampleServer;

class EntryHandler : public http::router::RouterHandler {
public:
    EntryHandler(ExampleServer* server);
    ~EntryHandler() = default;

    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;

private:
    ExampleServer* server_;
};

#endif // ENTRY_HANDLER_H