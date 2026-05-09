#include "tree.h"

void TreeLayer::divider() const {
    cout<<"  ------------------------------------------------------------\n";
}

float TreeLayer::computeScore(float fire, float smoke, float temp) const {
    return weights[0] * fire + weights[1] * smoke + weights[2] * temp;
}

float TreeLayer::terrainRisk(float slope, float dryness, float density) const {
    return (slope + dryness + density) / 3.0;
}

void DecisionTree::destroyTree(TreeNode* node) {
    if (!node) return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

void DecisionTree::printTree(TreeNode* node, int depth) const {
    if (!node) return;
    for (int i = 0; i < depth * 2; i++) cout<<" ";
    cout<<"[Z"<<node->zoneID<<"] "<<node->label
        <<" Risk="<<node->riskScore
        <<(node->isActive ? "" : " ")<<"\n";
    printTree(node->left,  depth + 1);
    printTree(node->right, depth + 1);
}

TreeNode* DecisionTree::findNode(TreeNode* node, int zoneID) const {
    if (!node) return nullptr;
    if (node->zoneID == zoneID) return node;
    TreeNode* found = findNode(node->left, zoneID);
    if (found) return found;
    return findNode(node->right, zoneID);
}

DecisionTree::DecisionTree(int lbl) : root(nullptr), label(lbl) {}

DecisionTree::~DecisionTree() {
    destroyTree(root);
}

void DecisionTree::insert(int nodeID, int zoneID, float risk, const string& lbl) {
    TreeNode* node = new TreeNode(nodeID, zoneID, risk, lbl);
    if (!root) { root = node; return; }

    TreeNode* cur    = root;
    TreeNode* parent = nullptr;
    while (cur) {
        parent = cur;
        if (risk < cur->riskScore) cur = cur->left;
        else                       cur = cur->right;
    }
    if (risk < parent->riskScore) parent->left  = node;
    else                          parent->right = node;
}

void DecisionTree::display() const {
    if (!root) {
        cout<< "  ";
        return;
    }
    cout<< "  ";
    printTree(root, 0);
}

float DecisionTree::getRisk(int zoneID) const {
    TreeNode* n = findNode(root, zoneID);
    return n ? n->riskScore : 0.0;
}

TreeNode* DecisionTree::search(int zoneID) const {
    return findNode(root, zoneID);
}

void DecisionTree::updateRisk(int zoneID, float newRisk) {
    TreeNode* n = findNode(root, zoneID);
    if (n) n->riskScore = newRisk;
}

bool DecisionTree::isEmpty() const { return root == nullptr; }

TreeLayer::TreeLayer() {
    weights[0] = 0.4;
    weights[1] = 0.3;
    weights[2] = 0.3;

    T1  = new DecisionTree(1);
    T2  = new DecisionTree(2);
    T3  = new DecisionTree(3);
    T4  = new DecisionTree(4);
    T5  = new DecisionTree(5);
    T6  = new DecisionTree(6);
    T7  = new DecisionTree(7);
    T8  = new DecisionTree(8);
    T9  = new DecisionTree(9);
    T10 = new DecisionTree(10);
    T11 = new DecisionTree(11);
    T12 = new DecisionTree(12);
}

TreeLayer::~TreeLayer() {
    delete T1;  delete T2;  delete T3;
    delete T4;  delete T5;  delete T6;
    delete T7;  delete T8;  delete T9;
    delete T10; delete T11; delete T12;
}

void TreeLayer::init() {
    int zones[]       = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    float risks[]     = {0.1, 0.2, 0.15, 0.1, 0.3,
                         0.2, 0.1, 0.25, 0.15, 0.2};
    string lbls[] = {"ForestA","ForestB","ForestC","ForestD","ForestE",
                           "ForestF","ForestG","ForestH","ForestI","ForestJ"};

    for (int i = 0; i < 10; i++) {
        T1->insert(i+1,  zones[i], risks[i], lbls[i]);
        T7->insert(i+1,  zones[i], risks[i], lbls[i]);
        T10->insert(i+1, zones[i], risks[i], lbls[i]);
    }

    T3->insert(1, 1, 0.3, "HighSlope");
    T3->insert(2, 2, 0.6, "DryZone");
    T3->insert(3, 3, 0.4, "DenseForest");

    T4->insert(1, 1, 0.8, "WaterSource1");
    T4->insert(2, 2, 0.5, "WaterSource2");

    T11->insert(1, 1, 0.2, "Region1");
    T11->insert(2, 5, 0.5, "Region2");

    T12->insert(1, 0, 0.0, "GlobalRoot");

    cout<<"  Tree layer initialised with 12 decision trees.\n";
}

void TreeLayer::detectFireRisk(int zoneID, ArrayLayer& arr) {
    float temp  = arr.getTemperature(zoneID);
    float smoke = arr.getSmokeLevel(zoneID);
    float hum   = arr.getHumidity(zoneID);

    cout<<"\n  Fire Risk Detection for Zone "<<zoneID<<"\n";
    divider();
    cout<<"  Temp="<<temp<<"C  Smoke="<<smoke<<"  Humidity="<<hum<<"%\n";

    float fireNorm  = (temp  > 45.0) ? 1.0 : temp  / 45.0;
    float smokeNorm = (smoke > 70.0) ? 1.0 : smoke / 70.0;
    float tempNorm  = temp / 100.0;

    float score = computeScore(fireNorm, smokeNorm, tempNorm);
    cout<<"  Fire Score = "<<score<<"\n";

    if (score > 0.6) {
        cout<<"  HIGH fire risk in Zone "<<zoneID<<"\n";
        T7->updateRisk(zoneID, score);
    } else if (score > 0.3) {
        cout<<"  Moderate fire risk in Zone "<<zoneID<<"\n";
        T7->updateRisk(zoneID, score);
    } else {
        cout<<"  Low fire risk in Zone "<<zoneID<<"\n";
    }

    T7->display();
}

float TreeLayer::computeRiskScore(int zoneID, ArrayLayer& arr) {
    float temp  = arr.getTemperature(zoneID);
    float smoke = arr.getSmokeLevel(zoneID);
    float hum   = arr.getHumidity(zoneID);

    cout<<"\n  Computing risk score for Zone "<<zoneID<<"\n";
    divider();

    float fireNorm  = (temp  > 45.0) ? 1.0 : temp  / 45.0;
    float smokeNorm = (smoke > 70.0) ? 1.0 : smoke / 70.0;
    float humRisk   = (hum   < 20.0) ? 1.0 : 1.0 - (hum / 100.0);

    float score = computeScore(fireNorm, smokeNorm, humRisk);

    cout<<"  FireNorm=" <<fireNorm
        <<"  SmokeNorm="<<smokeNorm
        <<"  HumRisk="  <<humRisk<<"\n";
    cout<<"  Risk Score = w1("<<weights[0]<<") x "<<fireNorm
        <<" + w2("<<weights[1]<<") x "<<smokeNorm
        <<" + w3("<<weights[2]<<") x "<<humRisk
        <<" = "<<score<<"\n";

    T10->updateRisk(zoneID, score);
    return score;
}

void TreeLayer::zoneLevelDecision(int zoneID) {
    float risk = T10->getRisk(zoneID);

    cout<<"\n  Zone-Level Decision for Zone "<<zoneID<<"\n";
    divider();
    cout<<"  Current Risk Score = "<<risk<<"\n";

    if (risk > 0.6) {
        cout<<"  ACTIVATE local emergency response in Zone "<<zoneID<<"\n";
        T10->updateRisk(zoneID, risk);
        T11->updateRisk(zoneID, risk * 0.8);
    } else if (risk > 0.3) {
        cout<<"  Increase surveillance in Zone "<<zoneID<<"\n";
    } else {
        cout<<"  Maintain normal monitoring in Zone "<<zoneID<<"\n";
    }

    T10->display();
}

void TreeLayer::regionalDecision() {
    cout<<"\n  Regional Decision Processing\n";
    divider();

    float totalRisk = 0.0;
    int   count     = 0;

    for (int z = 1; z <= 10; z++) {
        float r = T10->getRisk(z);
        if (r > 0.0) { totalRisk += r; count++; }
    }

    float avgRisk = (count > 0) ? totalRisk / count : 0.0;
    cout<<"  Average Zone Risk = "<<avgRisk<<"\n";

    float spreadRate = avgRisk * 1.2;
    cout<<"  Estimated Fire Spread Rate = "<<spreadRate<<"\n";

    if (spreadRate > 0.5) {
        cout<<"  Spread rate > 0.5. Escalating to regional alert.\n";
        T11->updateRisk(1, spreadRate);
        T12->updateRisk(0, spreadRate);
    } else {
        cout<<"  Spread rate within limits. No escalation needed.\n";
    }

    T11->display();
}

void TreeLayer::globalEmergencyDecision() {
    cout<<"\n  Global Emergency Decision\n";
    divider();

    float totalRisk = 0.0;
    for (int z = 1; z <= 10; z++)
        totalRisk += T10->getRisk(z);

    cout<<"  Total Risk Across All Zones = "<<totalRisk<<"\n";

    if (totalRisk > 3.0) {
        cout<<"  Total risk > 3.0. Activating global emergency.\n";
        T12->updateRisk(0, totalRisk);
    } else {
        cout<<"  Global risk within threshold.\n";
    }

    T12->display();
}

void TreeLayer::executeFinalAction() {
    float globalRisk = T12->getRisk(0);

    cout<<"\n  Executing system-wide response\n";
    divider();
    cout<<"  Global Risk = "<<globalRisk<<"\n";

    if (globalRisk > 3.0) {
        cout<<"  Full evacuation protocol activated.\n";
        cout<<"  All firefighting resources deployed.\n";
        cout<<"  Emergency services notified.\n";
    } else if (globalRisk > 1.5) {
        cout<<"  Targeted zone response activated.\n";
        cout<<"  Surveillance drones deployed.\n";
    } else {
        cout<<"  Standard monitoring maintained.\n";
    }
}

void TreeLayer::allocateResources() {
    cout<<"\n  Resource Allocation by Zone Priority\n";
    divider();
    cout<<"  Zone | Risk  | Priority = Risk x Impact | Allocation\n";
    divider();

    float impact[] = {0.8, 0.7, 0.9, 0.6, 0.85,
                      0.75, 0.65, 0.9, 0.7, 0.8};

    for (int z = 1; z <= 10; z++) {
        float risk     = T10->getRisk(z);
        float priority = risk * impact[z - 1];
        cout<<"  Z" <<z
            <<"    | "<<risk
            <<" | "<<priority
            <<"            | "<<(priority > 0.4 ? "DEPLOY" : "STANDBY")<<"\n";
        T6->updateRisk(z, priority);
    }
}

void TreeLayer::updateZoneRisk(int zoneID, float risk) {
    T10->updateRisk(zoneID, risk);
    T7->updateRisk(zoneID, risk);
}

float TreeLayer::getZoneRisk(int zoneID) const {
    return T10->getRisk(zoneID);
}