#pragma once
#include <iostream>
using namespace std;

const int MAX_NODES   = 10;
const int INF_COST    = 99999;

struct AdjNode {
    int      zoneID;
    float    cost;
    bool     isBlocked;
    AdjNode* next;

    AdjNode(int z, float c)
        : zoneID(z), cost(c), isBlocked(false), next(nullptr) {}
};

class GraphLayer {
private:
    AdjNode* adjList[MAX_NODES];
    float    adjMatrix[MAX_NODES][MAX_NODES];
    float    fireLevel[MAX_NODES];
    bool     visited[MAX_NODES];
    bool     blocked[MAX_NODES];
    int      nodeCount;

    void divider() const;
    int  zoneToIdx(int zoneID)  const;
    int  idxToZone(int idx)     const;
    void resetVisited();
    void bfsHelper(int startIdx) const;
    void dfsHelper(int idx);

public:
    GraphLayer();

    void init();

    void loadAdjacencyList();
    void loadAdjacencyMatrix();

    void bfsTraversal(int startZone);
    void dfsTraversal(int startZone);
    void bfsFireSpread(int startZone);
    void computeSafePath(int srcZone, int dstZone);
    void updateBlockedRoutes(int zoneID);

    void  addEdge(int fromZone, int toZone, float cost);
    void  setFireLevel(int zoneID, float level);
    float getFireLevel(int zoneID) const;
    bool  isBlocked(int zoneID)    const;
    int   getNodeCount()           const;
};