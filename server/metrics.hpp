#pragma once
#include <atomic>

class Metrics{
    public:
        void incrementConnections();
        void decrementConnections();
        void incrementRequests();
        void addBytesSent(size_t bytes);

        int getActiveConnections() const;
        long getTotalRequests() const;
        long getBytesSent() const;
    private:
        std::atomic<int> activeConnections{0};
        std::atomic<long> totalRequests{0};
        std::atomic<long> bytesSent{0};
};