#pragma once
#include "arrays.h"
#include <iostream>
using namespace std;

struct TreeNode {
    int    nodeID;
    int    zoneID;
    float  riskScore;
    char   label[32];
    bool   isActive;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int nid, int zid, float risk, const char* lbl)
        : nodeID(nid), zoneID(zid), riskScore(risk),
          isActive(true), left(nullptr), right(nullptr) {
        int i = 0;
        while (lbl[i] && i < 31) { label[i] = lbl[i]; i++; }
        label[i] = '\0';
    }
};

class DecisionTree {
private:
    TreeNode* root;
    int       label;

    void destroyTree(TreeNode* node);
    void printTree(TreeNode* node, int depth) const;
    TreeNode* findNode(TreeNode* node, int zoneID) const;

public:
    DecisionTree(int lbl);
    ~DecisionTree();

    void      insert(int nodeID, int zoneID, float risk, const char* lbl);
    void      display() const;
    float     getRisk(int zoneID) const;
    TreeNode* search(int zoneID) const;
    void      updateRisk(int zoneID, float newRisk);
    bool      isEmpty() const;
};

class TreeLayer {
private:
    DecisionTree* T1;
    DecisionTree* T2;
    DecisionTree* T3;
    DecisionTree* T4;
    DecisionTree* T5;
    DecisionTree* T6;
    DecisionTree* T7;
    DecisionTree* T8;
    DecisionTree* T9;
    DecisionTree* T10;
    DecisionTree* T11;
    DecisionTree* T12;

    float weights[3];

    void   divider() const;
    float  computeScore(float fire, float smoke, float temp) const;
    float  terrainRisk(float slope, float dryness, float density) const;

public:
    TreeLayer();
    ~TreeLayer();

    void init();

    void  detectFireRisk(int zoneID, ArrayLayer& arr);
    float computeRiskScore(int zoneID, ArrayLayer& arr);
    void  zoneLevelDecision(int zoneID);
    void  regionalDecision();
    void  globalEmergencyDecision();
    void  executeFinalAction();
    void  allocateResources();

    void  updateZoneRisk(int zoneID, float risk);
    float getZoneRisk(int zoneID) const;
};