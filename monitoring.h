#pragma once
#include "queue.h"
#include "graph.h"
#include <iostream>
using namespace std;

const int MAX_METRICS = 10;

struct ModuleMetric {
    char  name[32];
    float latency;
    int   taskLoad;
    bool  isBottleneck;

    ModuleMetric() : latency(0), taskLoad(0), isBottleneck(false) {
        name[0] = '\0';
    }
};

class MonitorLayer {
private:
    ModuleMetric metrics[MAX_METRICS];
    int          metricCount;
    float        totalLatency;
    int          operationCount;
    bool         optimized;

    void divider() const;
    void setMetric(int idx, const char* name, float latency, int load);

public:
    MonitorLayer();

    void init();
    void monitorLoad(QueueLayer& queueLayer);
    void trackExecutionTime();
    void detectBottlenecks(QueueLayer& queueLayer, GraphLayer& graphLayer);
    void optimizePerformance();
    void viewSystemHealth();

    void   recordOperation(float latency);
    float  getAverageLatency() const;
    int    getOperationCount() const;
};