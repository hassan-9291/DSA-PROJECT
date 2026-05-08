#include "monitoring.h"

void MonitorLayer::divider() const {
    cout << "  ------------------------------------------------------------\n";
}

void MonitorLayer::setMetric(int idx, const char* name, float latency, int load) {
    int i = 0;
    while (name[i] && i < 31) { metrics[idx].name[i] = name[i]; i++; }
    metrics[idx].name[i]      = '\0';
    metrics[idx].latency      = latency;
    metrics[idx].taskLoad     = load;
    metrics[idx].isBottleneck = false;
}

MonitorLayer::MonitorLayer()
    : metricCount(0), totalLatency(0.0f), operationCount(0), optimized(false) {}

void MonitorLayer::init() {
    // Initialise baseline metrics for each module
    setMetric(0, "Arrays",      0.5f,  2);
    setMetric(1, "LinkedList",  0.8f,  3);
    setMetric(2, "Queue",       0.6f,  5);
    setMetric(3, "Tree",        1.2f,  4);
    setMetric(4, "Graph",       2.1f,  3);
    setMetric(5, "HashTable",   0.3f,  2);
    setMetric(6, "Monitoring",  0.2f,  1);
    setMetric(7, "Scenarios",   3.5f,  6);
    setMetric(8, "Scheduling",  0.9f,  4);
    setMetric(9, "Routing",     1.8f,  3);
    metricCount = 10;

    cout << "  [INIT] Monitor layer initialised with " << metricCount << " module metrics.\n";
}

void MonitorLayer::monitorLoad(QueueLayer& queueLayer) {
    cout << "\n  [MONITOR] Current System Load\n";
    divider();

    int emergencyCount = queueLayer.getEmergencyCount();
    int totalPending   = queueLayer.getTotalPending();

    cout << "  Total pending tasks   : " << totalPending << "\n";
    cout << "  Emergency tasks       : " << emergencyCount << "\n";
    cout << "  Routine/other tasks   : " << (totalPending - emergencyCount) << "\n";
    divider();

    // Load per module - Latency x Load gives weighted load score
    cout << "  Module          | Load | Latency | Load Score\n";
    divider();

    for (int i = 0; i < metricCount; i++) {
        float loadScore = metrics[i].latency * metrics[i].taskLoad;
        cout << "  " << metrics[i].name;

        // Padding for alignment
        int len = 0;
        while (metrics[i].name[len]) len++;
        for (int s = len; s < 16; s++) cout << " ";

        cout << "| " << metrics[i].taskLoad
             << "    | " << metrics[i].latency << "ms"
             << "    | " << loadScore << "\n";
    }

    if (emergencyCount > 0)
        cout << "\n  [WARNING] " << emergencyCount << " emergency tasks in queue.\n";
    else
        cout << "\n  [OK] No emergency tasks pending.\n";
}

void MonitorLayer::trackExecutionTime() {
    cout << "\n  [TIMING] Module Execution Time Tracking\n";
    divider();

    // Simulate latency values based on operation complexity
    // O(1) for hash, O(log n) for trees, O(V+E) for graph
    cout << "  Module          | Latency | Complexity\n";
    divider();

    const char* complexities[] = {
        "O(1) - array access",
        "O(n) - traversal",
        "O(1) amortized - enqueue/dequeue",
        "O(log n) - tree insert/search",
        "O(V+E) - BFS/DFS",
        "O(1) avg - hash lookup",
        "O(1) - metric read",
        "O(n) - scenario execution",
        "O(n log n) - priority sort",
        "O(V^2) - Dijkstra safe path"
    };

    float totalTime = 0.0f;

    for (int i = 0; i < metricCount; i++) {
        totalTime += metrics[i].latency;

        cout << "  " << metrics[i].name;
        int len = 0;
        while (metrics[i].name[len]) len++;
        for (int s = len; s < 16; s++) cout << " ";

        cout << "| " << metrics[i].latency << "ms"
             << "   | " << complexities[i] << "\n";
    }

    divider();
    cout << "  Total system latency: " << totalTime << "ms\n";
    cout << "  Operations tracked  : " << operationCount << "\n";

    if (operationCount > 0)
        cout << "  Avg latency/op      : " << (totalLatency / operationCount) << "ms\n";
}

void MonitorLayer::detectBottlenecks(QueueLayer& queueLayer, GraphLayer& graphLayer) {
    cout << "\n  [BOTTLENECK] Scanning for system bottlenecks\n";
    divider();

    float maxLatency = 0.0f;
    int   bottleneckIdx = -1;

    for (int i = 0; i < metricCount; i++) {
        metrics[i].isBottleneck = false;
        if (metrics[i].latency > maxLatency) {
            maxLatency    = metrics[i].latency;
            bottleneckIdx = i;
        }
    }

    // Threshold: anything over 2ms or carrying > 5 tasks is a bottleneck
    for (int i = 0; i < metricCount; i++) {
        if (metrics[i].latency > 2.0f || metrics[i].taskLoad > 5)
            metrics[i].isBottleneck = true;
    }

    bool found = false;
    for (int i = 0; i < metricCount; i++) {
        if (metrics[i].isBottleneck) {
            cout << "  [BOTTLENECK] " << metrics[i].name
                 << " -> Latency=" << metrics[i].latency
                 << "ms Load=" << metrics[i].taskLoad << "\n";
            found = true;
        }
    }

    if (!found)
        cout << "  [OK] No bottlenecks detected.\n";

    divider();

    int emergencyCount = queueLayer.getEmergencyCount();
    if (emergencyCount > 3) {
        cout << "  [BOTTLENECK] Queue system overloaded: "
             << emergencyCount << " emergency tasks backed up.\n";
    }

    int nodeCount = graphLayer.getNodeCount();
    if (nodeCount >= 10) {
        cout << "  [INFO] Graph has " << nodeCount
             << " nodes. BFS/DFS cost is O(V+E). Monitor during fire spread.\n";
    }
}

void MonitorLayer::optimizePerformance() {
    cout << "\n  [OPTIMIZE] Running performance optimization\n";
    divider();

    int improved = 0;

    for (int i = 0; i < metricCount; i++) {
        if (metrics[i].isBottleneck) {
            float before = metrics[i].latency;
            metrics[i].latency   *= 0.75f;
            metrics[i].taskLoad   = (metrics[i].taskLoad > 1) ? metrics[i].taskLoad - 1 : 1;
            metrics[i].isBottleneck = false;

            cout << "  [TUNED] " << metrics[i].name
                 << " latency reduced from " << before
                 << "ms to " << metrics[i].latency << "ms\n";
            improved++;
        }
    }

    if (improved == 0)
        cout << "  [OK] System already optimized. No changes made.\n";
    else {
        optimized = true;
        cout << "  [DONE] " << improved << " modules tuned.\n";
    }
}

void MonitorLayer::viewSystemHealth() {
    cout << "\n  [HEALTH] System Health Dashboard\n";
    divider();

    float totalLatency = 0.0f;
    int   totalLoad    = 0;
    int   bottlenecks  = 0;

    for (int i = 0; i < metricCount; i++) {
        totalLatency += metrics[i].latency;
        totalLoad    += metrics[i].taskLoad;
        if (metrics[i].isBottleneck) bottlenecks++;
    }

    float avgLatency = totalLatency / metricCount;
    float loadRatio  = (float)totalLoad / (metricCount * 10);

    cout << "  Average latency    : " << avgLatency << "ms\n";
    cout << "  Total task load    : " << totalLoad << "\n";
    cout << "  Load ratio         : " << loadRatio * 100 << "%\n";
    cout << "  Active bottlenecks : " << bottlenecks << "\n";
    cout << "  Optimized          : " << (optimized ? "YES" : "NO") << "\n";
    divider();

    // Overall status
    if (avgLatency < 1.0f && bottlenecks == 0)
        cout << "  [STATUS] HEALTHY - System running within normal parameters.\n";
    else if (avgLatency < 2.0f && bottlenecks <= 2)
        cout << "  [STATUS] WARNING - Some modules showing elevated load.\n";
    else
        cout << "  [STATUS] CRITICAL - High latency or multiple bottlenecks detected.\n";
}

void MonitorLayer::recordOperation(float latency) {
    totalLatency += latency;
    operationCount++;
}

float MonitorLayer::getAverageLatency() const {
    return (operationCount > 0) ? totalLatency / operationCount : 0.0f;
}

int MonitorLayer::getOperationCount() const {
    return operationCount;
}