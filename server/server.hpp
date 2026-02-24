#pragma once
#include "thread_pool.hpp"
#include "metrics.hpp"


class HttpServer {
public:
    HttpServer(int port, size_t threads);
    void start();

private:
    void handleClient(int clientSocket);

    int port;
    int serverSocket;
    ThreadPool threadPool;
    Metrics metrics;
};