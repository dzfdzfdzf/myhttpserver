#include "../include/ExampleServer.h"
#include <iostream>
#include <cstdlib>

int main(int argc, char* argv[]) {
    try {
        int port = 8080;
        // 解析命令行参数
        for (int i = 1; i < argc; ++i) {
            if (std::string(argv[i]) == "-p" && i + 1 < argc) {
                port = std::atoi(argv[i + 1]);
                break;
            }
        }
        
        ExampleServer server(port, "HttpServer");
        server.setThreadNum(4); // 设置4个线程
        std::cout << "Server starting on port " << port << "..." << std::endl;
        server.start();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}