#include "metrics.hpp"

void Metrics::incrementConnections() {
    activeConnections++;
}

void Metrics::decrementConnections() {
    activeConnections--;
}

void Metrics::incrementRequests() {
    totalRequests++;
}

void Metrics::addBytesSent(size_t bytes) {
    bytesSent += bytes;
}

int Metrics::getActiveConnections() const {
    return activeConnections.load();
}

long Metrics::getTotalRequests() const {
    return totalRequests.load();
}

long Metrics::getBytesSent() const {
    return bytesSent.load();
}