#include "monitoring.h"

void MonitorLayer::divider() const {
    cout<<"  ------------------------------------------------------------"<<endl;
}

void MonitorLayer::setMetric(int idx, const char* name, float latency, int load) {
    int i = 0;
    while(name[i] && i<31) { metrics[idx].name[i]=name[i]; i++; }
    metrics[idx].name[i]      = '\0';
    metrics[idx].latency      = latency;
    metrics[idx].taskLoad     = load;
    metrics[idx].isBottleneck = false;
}

MonitorLayer::MonitorLayer()
    : metricCount(0), totalLatency(0.0f), operationCount(0), optimized(false) {}

void MonitorLayer::init() {
    //set baseline for each module
    setMetric(0, "arrays",      0.5f, 2);
    setMetric(1, "linkedlist",  0.8f, 3);
    setMetric(2, "queue",       0.6f, 5);
    setMetric(3, "tree",        1.2f, 4);
    setMetric(4, "graph",       2.1f, 3);
    setMetric(5, "hashtable",   0.3f, 2);
    setMetric(6, "monitoring",  0.2f, 1);
    setMetric(7, "scenarios",   3.5f, 6);
    setMetric(8, "scheduling",  0.9f, 4);
    setMetric(9, "routing",     1.8f, 3);
    metricCount = 10;
    cout<<"  [INIT] monitor layer ready "<<metricCount<<" modules"<<endl;
}

void MonitorLayer::monitorLoad(QueueLayer& queueLayer) {
    cout<<"\n  [MONITOR] system load check"<<endl;
    divider();
    int emergencyCount = queueLayer.getEmergencyCount();
    int totalPending   = queueLayer.getTotalPending();
    cout<<"  total pending : "<<totalPending<<endl;
    cout<<"  emergency     : "<<emergencyCount<<endl;
    cout<<"  routine       : "<<(totalPending-emergencyCount)<<endl;
    divider();
    cout<<"  module          | load | latency | score"<<endl;
    divider();
    for(int i=0; i<metricCount; i++) {
        float score = metrics[i].latency * metrics[i].taskLoad;
        cout<<"  "<<metrics[i].name;
        int len=0;
        while(metrics[i].name[len]) len++;
        for(int s=len; s<16; s++) cout<<" ";
        cout<<"| "<<metrics[i].taskLoad
            <<"    | "<<metrics[i].latency<<"ms"
            <<"    | "<<score<<endl;
    }
    if(emergencyCount>0)
        cout<<"\n  [WARNING] "<<emergencyCount<<" emergency tasks in queue"<<endl;
    else
        cout<<"\n  [OK] no emergency tasks"<<endl;
}

void MonitorLayer::trackExecutionTime() {
    cout<<"\n  [TIMING] module execution time"<<endl;
    divider();
    //complexity per module
    const char* complexities[] = {
        "O(1) array access",
        "O(n) traversal",
        "O(1) enqueue dequeue",
        "O(log n) tree ops",
        "O(V+E) bfs dfs",
        "O(1) hash lookup",
        "O(1) metric read",
        "O(n) scenario run",
        "O(n log n) priority sort",
        "O(V^2) dijkstra"
    };
    float total = 0.0f;
    for(int i=0; i<metricCount; i++) {
        total += metrics[i].latency;
        cout<<"  "<<metrics[i].name;
        int len=0;
        while(metrics[i].name[len]) len++;
        for(int s=len; s<16; s++) cout<<" ";
        cout<<"| "<<metrics[i].latency<<"ms"
            <<"   | "<<complexities[i]<<endl;
    }
    divider();
    cout<<"  total latency : "<<total<<"ms"<<endl;
    cout<<"  ops tracked   : "<<operationCount<<endl;
    if(operationCount>0)
        cout<<"  avg per op    : "<<(totalLatency/operationCount)<<"ms"<<endl;
}

void MonitorLayer::detectBottlenecks(QueueLayer& queueLayer, GraphLayer& graphLayer) {
    cout<<"\n  [BOTTLENECK] scanning modules"<<endl;
    divider();
    for(int i=0; i<metricCount; i++)
        metrics[i].isBottleneck = false;
    //anything over 2ms or 5 tasks is bottleneck
    for(int i=0; i<metricCount; i++) {
        if(metrics[i].latency>2.0f || metrics[i].taskLoad>5)
            metrics[i].isBottleneck = true;
    }
    bool found = false;
    for(int i=0; i<metricCount; i++) {
        if(metrics[i].isBottleneck) {
            cout<<"  [BOTTLENECK] "<<metrics[i].name
                <<" latency="<<metrics[i].latency
                <<"ms load="<<metrics[i].taskLoad<<endl;
            found = true;
        }
    }
    if(!found)
        cout<<"  [OK] no bottleneck found"<<endl;
    divider();
    int emergencyCount = queueLayer.getEmergencyCount();
    if(emergencyCount>3)
        cout<<"  [BOTTLENECK] queue overload "<<emergencyCount<<" emergency tasks"<<endl;
    int nodeCount = graphLayer.getNodeCount();
    if(nodeCount>=10)
        cout<<"  [INFO] graph "<<nodeCount<<" nodes bfs dfs cost O(V+E) watch during fire"<<endl;
}

void MonitorLayer::optimizePerformance() {
    cout<<"\n  [OPTIMIZE] running optimization"<<endl;
    divider();
    int improved = 0;
    for(int i=0; i<metricCount; i++) {
        if(metrics[i].isBottleneck) {
            float before = metrics[i].latency;
            //reduce latency by 25 percent
            metrics[i].latency  *= 0.75f;
            metrics[i].taskLoad  = (metrics[i].taskLoad>1) ? metrics[i].taskLoad-1 : 1;
            metrics[i].isBottleneck = false;
            cout<<"  [TUNED] "<<metrics[i].name
                <<" "<<before<<"ms -> "<<metrics[i].latency<<"ms"<<endl;
            improved++;
        }
    }
    if(improved==0)
        cout<<"  [OK] already optimized nothing changed"<<endl;
    else {
        optimized = true;
        cout<<"  [DONE] "<<improved<<" modules tuned"<<endl;
    }
}

void MonitorLayer::viewSystemHealth() {
    cout<<"\n  [HEALTH] system health"<<endl;
    divider();
    float total  = 0.0f;
    int load     = 0;
    int bnecks   = 0;
    for(int i=0; i<metricCount; i++) {
        total  += metrics[i].latency;
        load   += metrics[i].taskLoad;
        if(metrics[i].isBottleneck) bnecks++;
    }
    float avg       = total/metricCount;
    float loadRatio = (float)load/(metricCount*10);
    cout<<"  avg latency  : "<<avg<<"ms"<<endl;
    cout<<"  total load   : "<<load<<endl;
    cout<<"  load ratio   : "<<loadRatio*100<<"%"<<endl;
    cout<<"  bottlenecks  : "<<bnecks<<endl;
    cout<<"  optimized    : "<<(optimized ? "yes" : "no")<<endl;
    divider();
    //status check
    if(avg<1.0f && bnecks==0)
        cout<<"  [STATUS] healthy all good"<<endl;
    else if(avg<2.0f && bnecks<=2)
        cout<<"  [STATUS] warning some modules high load"<<endl;
    else
        cout<<"  [STATUS] critical high latency or bottleneck"<<endl;
}

void MonitorLayer::recordOperation(float latency) {
    totalLatency += latency;
    operationCount++;
}

float MonitorLayer::getAverageLatency() const {
    return (operationCount>0) ? totalLatency/operationCount : 0.0f;
}

int MonitorLayer::getOperationCount() const {
    return operationCount;
}