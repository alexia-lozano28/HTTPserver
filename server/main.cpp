#include "server.hpp"

int main() {
    HttpServer server(8080, 4);
    server.start();
    return 0;
}