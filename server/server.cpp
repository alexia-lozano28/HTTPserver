#include "server.hpp"
#include "http_parser.hpp"

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <iostream>

HttpServer::HttpServer(int port, size_t threads)
    : port(port), threadPool(threads) {}

void HttpServer::start()
{
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    bind(serverSocket, (sockaddr *)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 10);

    std::cout << "Server running on port " << port << "\n";

    while (true)
    {
        int clientSocket = accept(serverSocket, nullptr, nullptr);

        metrics.incrementConnections();

        threadPool.enqueue([this, clientSocket]()
                           { handleClient(clientSocket); });
    }
}

void HttpServer::handleClient(int clientSocket)
{
    char buffer[4096] = {0};
    read(clientSocket, buffer, sizeof(buffer));

    std::string request(buffer);
    auto parsed = HttpParser::parse(request);

    metrics.incrementRequests();
    std::string response;
    if (parsed.path == "/metrics")
    {
        std::string body =
            "{\n"
            "\"active_connections\": " +
            std::to_string(metrics.getActiveConnections()) + ",\n"
                                                             "\"total_requests\": " +
            std::to_string(metrics.getTotalRequests()) + ",\n"
                                                         "\"bytes_sent\": " +
            std::to_string(metrics.getBytesSent()) + "\n"
                                                     "}";
        response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Length: " +
            std::to_string(body.size()) + "\r\n"
                                          "Content-Type: application/json\r\n\r\n" +
            body;
    }
    else
    {
        std::string body = "Hello from C++ Server";
        response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Length: " +
            std::to_string(body.size()) + "\r\n"
                                          "Content-Type: text/plain\r\n\r\n" +
            body;
    }

    send(clientSocket, response.c_str(), response.size(), 0);
    metrics.addBytesSent(response.size());

    close(clientSocket);
    metrics.decrementConnections();
}