#pragma once
#include <iostream>
using namespace std;

const int totalNodes   = 10;
const int infinity    = 99999;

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
    AdjNode* adjList[totalNodes];
    float    adjMatrix[totalNodes][totalNodes];
    float    fireLevel[totalNodes];
    bool     visited[totalNodes];
    bool     blocked[totalNodes];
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