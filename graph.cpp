#include "graph.h"

void GraphLayer::divider() const {
    cout << "  ------------------------------------------------------------\n";
}

int GraphLayer::zoneToIdx(int zoneID) const {
    return (zoneID >= 1 && zoneID <= MAX_NODES) ? zoneID - 1 : -1;
}

int GraphLayer::idxToZone(int idx) const {
    return idx + 1;
}

void GraphLayer::resetVisited() {
    for (int i = 0; i < MAX_NODES; i++)
        visited[i] = false;
}

GraphLayer::GraphLayer() : nodeCount(MAX_NODES) {
    for (int i = 0; i < MAX_NODES; i++) {
        adjList[i]  = nullptr;
        fireLevel[i] = 0.0f;
        visited[i]   = false;
        blocked[i]   = false;
        for (int j = 0; j < MAX_NODES; j++)
            adjMatrix[i][j] = (i == j) ? 0.0f : (float)INF_COST;
    }
}

void GraphLayer::init() {
    int edges[][2] = {
        {1,2},{1,3},{2,4},{2,5},{3,5},
        {3,6},{4,7},{5,7},{5,8},{6,8},
        {6,9},{7,10},{8,10},{9,10}
    };
    float costs[] = {
        2,3,4,2,3,
        5,2,3,4,2,
        3,4,2,3
    };
    int edgeCount = 14;

    for (int i = 0; i < edgeCount; i++)
        addEdge(edges[i][0], edges[i][1], costs[i]);

    cout << "  [INIT] Graph layer initialised with " << edgeCount << " edges.\n";
}

void GraphLayer::addEdge(int fromZone, int toZone, float cost) {
    int fi = zoneToIdx(fromZone);
    int ti = zoneToIdx(toZone);
    if (fi < 0 || ti < 0) return;

    AdjNode* node = new AdjNode(toZone, cost);
    node->next    = adjList[fi];
    adjList[fi]   = node;

    AdjNode* back = new AdjNode(fromZone, cost);
    back->next    = adjList[ti];
    adjList[ti]   = back;

    adjMatrix[fi][ti] = cost;
    adjMatrix[ti][fi] = cost;
}

void GraphLayer::loadAdjacencyList() {
    cout << "\n  [G1] Adjacency List Representation:\n";
    divider();
    for (int i = 0; i < MAX_NODES; i++) {
        cout << "  Zone " << idxToZone(i) << " -> ";
        AdjNode* cur = adjList[i];
        if (!cur) { cout << "NULL\n"; continue; }
        while (cur) {
            cout << "Z" << cur->zoneID << "(cost=" << cur->cost << ")";
            if (cur->next) cout << " -> ";
            cur = cur->next;
        }
        cout << "\n";
    }
}

void GraphLayer::loadAdjacencyMatrix() {
    cout << "\n  [G2] Adjacency Matrix Representation:\n";
    divider();
    cout << "      ";
    for (int i = 0; i < MAX_NODES; i++)
        cout << " Z" << idxToZone(i);
    cout << "\n";

    for (int i = 0; i < MAX_NODES; i++) {
        cout << "  Z" << idxToZone(i) << " |";
        for (int j = 0; j < MAX_NODES; j++) {
            if (adjMatrix[i][j] == (float)INF_COST)
                cout << "  . ";
            else
                cout << "  " << (int)adjMatrix[i][j];
        }
        cout << "\n";
    }
}

void GraphLayer::bfsHelper(int startIdx) const {
    bool localVisited[MAX_NODES] = {};
    int  queue[MAX_NODES];
    int  front = 0, rear = 0;

    localVisited[startIdx] = true;
    queue[rear++]          = startIdx;

    cout << "  BFS: ";
    while (front < rear) {
        int cur = queue[front++];
        cout << "Z" << idxToZone(cur) << " ";

        AdjNode* adj = adjList[cur];
        while (adj) {
            int ni = zoneToIdx(adj->zoneID);
            if (ni >= 0 && !localVisited[ni] && !adj->isBlocked) {
                localVisited[ni]  = true;
                queue[rear++]     = ni;
            }
            adj = adj->next;
        }
    }
    cout << "\n";
}

void GraphLayer::dfsHelper(int idx) {
    visited[idx] = true;
    cout << "Z" << idxToZone(idx) << " ";

    AdjNode* adj = adjList[idx];
    while (adj) {
        int ni = zoneToIdx(adj->zoneID);
        if (ni >= 0 && !visited[ni] && !adj->isBlocked)
            dfsHelper(ni);
        adj = adj->next;
    }
}

void GraphLayer::bfsTraversal(int startZone) {
    int si = zoneToIdx(startZone);
    if (si < 0) {
        cout << "  [ERROR] Invalid zone.\n";
        return;
    }
    cout << "\n  [G1] BFS Traversal from Zone " << startZone << "\n";
    divider();
    bfsHelper(si);
}

void GraphLayer::dfsTraversal(int startZone) {
    int si = zoneToIdx(startZone);
    if (si < 0) {
        cout << "  [ERROR] Invalid zone.\n";
        return;
    }
    cout << "\n  [G1] DFS Traversal from Zone " << startZone << "\n";
    divider();
    resetVisited();
    cout << "  DFS: ";
    dfsHelper(si);
    cout << "\n";
}

void GraphLayer::bfsFireSpread(int startZone) {
    int si = zoneToIdx(startZone);
    if (si < 0) {
        cout << "  [ERROR] Invalid zone.\n";
        return;
    }

    cout << "\n  [FIRE SPREAD] BFS Fire Spread Simulation from Zone " << startZone << "\n";
    divider();

    bool localVisited[MAX_NODES] = {};
    int  queue[MAX_NODES];
    int  front = 0, rear = 0;
    int  level = 0;

    localVisited[si] = true;
    queue[rear++]    = si;

    setFireLevel(startZone, 1.0f);
    cout << "  Level 0 (Origin): Z" << startZone << " [FireLevel=1.0]\n";

    while (front < rear) {
        int levelSize = rear - front;
        level++;
        cout << "  Level " << level << " (Spread): ";

        for (int l = 0; l < levelSize; l++) {
            int cur   = queue[front++];
            float cfl = fireLevel[cur];

            AdjNode* adj = adjList[cur];
            while (adj) {
                int ni = zoneToIdx(adj->zoneID);
                if (ni >= 0 && !localVisited[ni] && !blocked[ni]) {
                    localVisited[ni] = true;
                    queue[rear++]    = ni;

                    float spreadFire = cfl * 0.7f;
                    fireLevel[ni]    = spreadFire;

                    float updatedCost = adj->cost * (1.0f + spreadFire);
                    cout << "Z" << adj->zoneID
                         << "(fire=" << spreadFire
                         << ",pathCost=" << updatedCost << ") ";
                }
                adj = adj->next;
            }
        }
        cout << "\n";
        if (front >= rear) break;
    }
}

void GraphLayer::computeSafePath(int srcZone, int dstZone) {
    int si = zoneToIdx(srcZone);
    int di = zoneToIdx(dstZone);

    if (si < 0 || di < 0) {
        cout << "  [ERROR] Invalid zone IDs.\n";
        return;
    }

    cout << "\n  [PATH] Computing safe path from Z" << srcZone << " to Z" << dstZone << "\n";
    divider();

    float dist[MAX_NODES];
    int   prev[MAX_NODES];
    bool  inSet[MAX_NODES];

    for (int i = 0; i < MAX_NODES; i++) {
        dist[i] = (float)INF_COST;
        prev[i] = -1;
        inSet[i] = false;
    }
    dist[si] = 0.0f;

    for (int iter = 0; iter < MAX_NODES; iter++) {
        int u = -1;
        for (int i = 0; i < MAX_NODES; i++) {
            if (!inSet[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        }
        if (u == -1 || dist[u] == (float)INF_COST) break;
        inSet[u] = true;

        AdjNode* adj = adjList[u];
        while (adj) {
            int v = zoneToIdx(adj->zoneID);
            if (v >= 0 && !blocked[v] && !adj->isBlocked) {
                float edgeCost = adj->cost * (1.0f + fireLevel[v]);
                if (dist[u] + edgeCost < dist[v]) {
                    dist[v] = dist[u] + edgeCost;
                    prev[v] = u;
                }
            }
            adj = adj->next;
        }
    }

    if (dist[di] == (float)INF_COST) {
        cout << "  [NO PATH] No safe route from Z" << srcZone << " to Z" << dstZone << "\n";
        return;
    }

    int path[MAX_NODES];
    int pathLen = 0;
    int cur     = di;
    while (cur != -1) {
        path[pathLen++] = cur;
        cur = prev[cur];
    }

    cout << "  Safe Path: ";
    for (int i = pathLen - 1; i >= 0; i--) {
        cout << "Z" << idxToZone(path[i]);
        if (i > 0) cout << " -> ";
    }
    cout << "\n  Total Cost = " << dist[di] << "\n";
}

void GraphLayer::updateBlockedRoutes(int zoneID) {
    int idx = zoneToIdx(zoneID);
    if (idx < 0) {
        cout << "  [ERROR] Invalid zone.\n";
        return;
    }

    blocked[idx] = !blocked[idx];
    cout << "\n  [ROUTE] Zone " << zoneID
         << (blocked[idx] ? " BLOCKED" : " UNBLOCKED") << "\n";

    AdjNode* adj = adjList[idx];
    while (adj) {
        adj->isBlocked = blocked[idx];
        adj = adj->next;
    }

    for (int i = 0; i < MAX_NODES; i++) {
        AdjNode* cur = adjList[i];
        while (cur) {
            if (cur->zoneID == zoneID)
                cur->isBlocked = blocked[idx];
            cur = cur->next;
        }
    }
    cout << "  [ROUTE] All edges through Zone " << zoneID
         << (blocked[idx] ? " marked blocked.\n" : " re-opened.\n");
}

void GraphLayer::setFireLevel(int zoneID, float level) {
    int idx = zoneToIdx(zoneID);
    if (idx >= 0) fireLevel[idx] = level;
}

float GraphLayer::getFireLevel(int zoneID) const {
    int idx = zoneToIdx(zoneID);
    return (idx >= 0) ? fireLevel[idx] : 0.0f;
}

bool GraphLayer::isBlocked(int zoneID) const {
    int idx = zoneToIdx(zoneID);
    return (idx >= 0) ? blocked[idx] : false;
}

int GraphLayer::getNodeCount() const {
    return nodeCount;
}