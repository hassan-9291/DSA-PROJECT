#pragma once
#include <iostream>
using namespace std;

struct EventNode {
    int   zoneID;
    float value;
    int   timestamp;
    bool  isVerified;
    bool  isAnomaly;
    EventNode* next;

    EventNode(int z, float v, int t)
        : zoneID(z), value(v), timestamp(t),
          isVerified(false), isAnomaly(false), next(nullptr) {}
};

struct DEventNode {
    int   zoneID;
    float value;
    int   timestamp;
    bool  isCorrected;
    DEventNode* prev;
    DEventNode* next;

    DEventNode(int z, float v, int t)
        : zoneID(z), value(v), timestamp(t),
          isCorrected(false), prev(nullptr), next(nullptr) {}
};

struct CEventNode {
    int   zoneID;
    float value;
    int   timestamp;
    CEventNode* next;

    CEventNode(int z, float v, int t)
        : zoneID(z), value(v), timestamp(t), next(nullptr) {}
};

class SinglyList {
private:
    EventNode* head;
    EventNode* tail;
    int        size;
    int        label;

public:
    SinglyList(int lbl);
    ~SinglyList();

    void insertTail(int zoneID, float value, int timestamp);
    void insertHead(int zoneID, float value, int timestamp);
    void traverseForward() const;
    void deleteNode(int timestamp);
    void markVerified(int timestamp);
    void markAnomaly(int timestamp);
    EventNode* getHead() const;
    EventNode* findByZone(int zoneID) const;
    EventNode* getTail() const;
    int  getSize() const;
    bool isEmpty() const;
    void clear();
};

class DoublyList {
private:
    DEventNode* head;
    DEventNode* tail;
    int         size;
    int         label;

public:
    DoublyList(int lbl);
    ~DoublyList();

    void insertTail(int zoneID, float value, int timestamp);
    void traverseForward() const;
    void traverseBackward() const;
    void correctNode(int timestamp, float newValue);
    void forwardCorrect(int timestamp, float delta);
    void backwardCorrect(int timestamp, float delta);
    DEventNode* getHead() const;
    DEventNode* getTail() const;
    int  getSize() const;
    bool isEmpty() const;
    void clear();
};

class CircularList {
private:
    CEventNode* head;
    CEventNode* current;
    int         size;
    int         label;

public:
    CircularList(int lbl);
    ~CircularList();

    void insertNode(int zoneID, float value, int timestamp);
    void advanceCurrent();
    void runOneCycle(int steps) const;
    CEventNode* getCurrent() const;
    CEventNode* getHead() const;
    int  getSize() const;
    bool isEmpty() const;
    void clear();
};

class LinkedListLayer {
private:
    SinglyList*   L1;
    SinglyList*   L2;
    SinglyList*   L3;
    DoublyList*   L4;
    DoublyList*   L5;
    DoublyList*   L6;
    CircularList* L7;
    CircularList* L8;
    CircularList* L9;
    CircularList* L10;

    int   globalTimestamp;
    float noiseThreshold;
    float anomalyThreshold;

    void divider() const;
    bool detectNoise(float newVal, float prevVal) const;
    bool detectAnomaly(float value, float baseline) const;

public:
    LinkedListLayer();
    ~LinkedListLayer();

    void init();
    void storeEvent(int zoneID, float value);
    void traverseForward() const;
    void traverseBackward() const;
    void circularMonitoring();
    void restoreLastStable();
    void correctEvent(int timestamp, float newValue);
    void syncAllChains();
    void triggerEmergencyLoop(int zoneID, float value);
    void runStabilityCheck();

    SinglyList*   getRawStream()      const;
    SinglyList*   getVerifiedStream() const;
    SinglyList*   getAnomalyStream()  const;
    CircularList* getEmergencyLoop()  const;
    int           getTimestamp()      const;
};