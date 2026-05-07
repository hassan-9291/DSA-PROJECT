#include "linked_list.h"

void LinkedListLayer::divider() const {
    cout << "  ------------------------------------------------------------\n";
}

bool LinkedListLayer::detectNoise(float newVal, float prevVal) const {
    float diff = newVal - prevVal;
    if (diff < 0) diff = -diff;
    return diff >= noiseThreshold;
}

bool LinkedListLayer::detectAnomaly(float value, float baseline) const {
    float diff = value - baseline;
    if (diff < 0) diff = -diff;
    return diff > anomalyThreshold;
}

SinglyList::SinglyList(int lbl) : head(nullptr), tail(nullptr), size(0), label(lbl) {}

SinglyList::~SinglyList() {
    clear();
}

void SinglyList::clear() {
    EventNode* cur = head;
    while (cur) {
        EventNode* tmp = cur->next;
        delete cur;
        cur = tmp;
    }
    head = nullptr;
    tail = nullptr;
    size = 0;
}

void SinglyList::insertTail(int zoneID, float value, int timestamp) {
    EventNode* node = new EventNode(zoneID, value, timestamp);
    if (!head) {
        head = node;
        tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    size++;
}

void SinglyList::insertHead(int zoneID, float value, int timestamp) {
    EventNode* node = new EventNode(zoneID, value, timestamp);
    if (!head) {
        head = node;
        tail = node;
    } else {
        node->next = head;
        head = node;
    }
    size++;
}

void SinglyList::traverseForward() const {
    if (!head) {
        cout << "  [L" << label << "] List is empty.\n";
        return;
    }
    cout << "  [L" << label << "] Forward Traversal (" << size << " nodes):\n";
    EventNode* cur = head;
    int idx = 0;
    while (cur) {
        cout << "  [" << idx++ << "] T=" << cur->timestamp
             << " Zone=" << cur->zoneID
             << " Val=" << cur->value
             << (cur->isVerified ? " VERIFIED" : "")
             << (cur->isAnomaly  ? " ANOMALY"  : "") << "\n";
        cur = cur->next;
    }
}

void SinglyList::deleteNode(int timestamp) {
    if (!head) return;
    if (head->timestamp == timestamp) {
        EventNode* tmp = head;
        head = head->next;
        if (!head) tail = nullptr;
        delete tmp;
        size--;
        return;
    }
    EventNode* cur = head;
    while (cur->next && cur->next->timestamp != timestamp)
        cur = cur->next;
    if (cur->next) {
        EventNode* tmp = cur->next;
        cur->next = tmp->next;
        if (!cur->next) tail = cur;
        delete tmp;
        size--;
    }
}

void SinglyList::markVerified(int timestamp) {
    EventNode* cur = head;
    while (cur) {
        if (cur->timestamp == timestamp) { cur->isVerified = true; return; }
        cur = cur->next;
    }
}

void SinglyList::markAnomaly(int timestamp) {
    EventNode* cur = head;
    while (cur) {
        if (cur->timestamp == timestamp) { cur->isAnomaly = true; return; }
        cur = cur->next;
    }
}

EventNode* SinglyList::getHead() const { return head; }
EventNode* SinglyList::getTail() const { return tail; }

EventNode* SinglyList::findByZone(int zoneID) const {
    EventNode* cur = head;
    EventNode* found = nullptr;
    while (cur) {
        if (cur->zoneID == zoneID) found = cur;
        cur = cur->next;
    }
    return found;
}

int  SinglyList::getSize()  const { return size; }
bool SinglyList::isEmpty()  const { return size == 0; }

DoublyList::DoublyList(int lbl) : head(nullptr), tail(nullptr), size(0), label(lbl) {}

DoublyList::~DoublyList() {
    clear();
}

void DoublyList::clear() {
    DEventNode* cur = head;
    while (cur) {
        DEventNode* tmp = cur->next;
        delete cur;
        cur = tmp;
    }
    head = nullptr;
    tail = nullptr;
    size = 0;
}

void DoublyList::insertTail(int zoneID, float value, int timestamp) {
    DEventNode* node = new DEventNode(zoneID, value, timestamp);
    if (!head) {
        head = node;
        tail = node;
    } else {
        node->prev = tail;
        tail->next = node;
        tail = node;
    }
    size++;
}

void DoublyList::traverseForward() const {
    if (!head) {
        cout << "  [L" << label << "] List is empty.\n";
        return;
    }
    cout << "  [L" << label << "] Forward Traversal (" << size << " nodes):\n";
    DEventNode* cur = head;
    int idx = 0;
    while (cur) {
        cout << "  [" << idx++ << "] T=" << cur->timestamp
             << " Zone=" << cur->zoneID
             << " Val=" << cur->value
             << (cur->isCorrected ? " CORRECTED" : "") << "\n";
        cur = cur->next;
    }
}

void DoublyList::traverseBackward() const {
    if (!tail) {
        cout << "  [L" << label << "] List is empty.\n";
        return;
    }
    cout << "  [L" << label << "] Backward Traversal (" << size << " nodes):\n";
    DEventNode* cur = tail;
    int idx = size - 1;
    while (cur) {
        cout << "  [" << idx-- << "] T=" << cur->timestamp
             << " Zone=" << cur->zoneID
             << " Val=" << cur->value
             << (cur->isCorrected ? " CORRECTED" : "") << "\n";
        cur = cur->prev;
    }
}

void DoublyList::correctNode(int timestamp, float newValue) {
    DEventNode* cur = head;
    while (cur) {
        if (cur->timestamp == timestamp) {
            cur->value       = newValue;
            cur->isCorrected = true;
            cout << "  [L" << label << "] Node T=" << timestamp << " corrected to " << newValue << "\n";
            return;
        }
        cur = cur->next;
    }
    cout << "  [L" << label << "] Timestamp " << timestamp << " not found.\n";
}

void DoublyList::forwardCorrect(int timestamp, float delta) {
    DEventNode* cur = head;
    while (cur && cur->timestamp != timestamp)
        cur = cur->next;
    if (!cur) return;
    cur = cur->next;
    while (cur) {
        cur->value      += delta;
        cur->isCorrected = true;
        cur = cur->next;
    }
    cout << "  [L" << label << "] Forward correction applied from T=" << timestamp << "\n";
}

void DoublyList::backwardCorrect(int timestamp, float delta) {
    DEventNode* cur = tail;
    while (cur && cur->timestamp != timestamp)
        cur = cur->prev;
    if (!cur) return;
    cur = cur->prev;
    while (cur) {
        cur->value      += delta;
        cur->isCorrected = true;
        cur = cur->prev;
    }
    cout << "  [L" << label << "] Backward correction applied from T=" << timestamp << "\n";
}

DEventNode* DoublyList::getHead() const { return head; }
DEventNode* DoublyList::getTail() const { return tail; }
int  DoublyList::getSize()  const { return size; }
bool DoublyList::isEmpty()  const { return size == 0; }

CircularList::CircularList(int lbl) : head(nullptr), current(nullptr), size(0), label(lbl) {}

CircularList::~CircularList() {
    clear();
}

void CircularList::clear() {
    if (!head) return;
    CEventNode* cur = head->next;
    while (cur != head) {
        CEventNode* tmp = cur->next;
        delete cur;
        cur = tmp;
    }
    delete head;
    head    = nullptr;
    current = nullptr;
    size    = 0;
}

void CircularList::insertNode(int zoneID, float value, int timestamp) {
    CEventNode* node = new CEventNode(zoneID, value, timestamp);
    if (!head) {
        head         = node;
        node->next   = head;
        current      = head;
    } else {
        CEventNode* tail = head;
        while (tail->next != head)
            tail = tail->next;
        tail->next = node;
        node->next = head;
    }
    size++;
}

void CircularList::advanceCurrent() {
    if (current) current = current->next;
}

void CircularList::runOneCycle(int steps) const {
    if (!head) {
        cout << "  [L" << label << "] Loop is empty.\n";
        return;
    }
    cout << "  [L" << label << "] Running " << steps << " steps of circular loop:\n";
    CEventNode* cur = head;
    for (int i = 0; i < steps; i++) {
        cout << "  Step " << i << " -> Zone=" << cur->zoneID
             << " Val=" << cur->value
             << " T=" << cur->timestamp << "\n";
        cur = cur->next;
    }
}

CEventNode* CircularList::getCurrent() const { return current; }
CEventNode* CircularList::getHead()    const { return head; }
int  CircularList::getSize()  const { return size; }
bool CircularList::isEmpty()  const { return size == 0; }

LinkedListLayer::LinkedListLayer()
    : globalTimestamp(0), noiseThreshold(15.0f), anomalyThreshold(20.0f) {
    L1  = new SinglyList(1);
    L2  = new SinglyList(2);
    L3  = new SinglyList(3);
    L4  = new DoublyList(4);
    L5  = new DoublyList(5);
    L6  = new DoublyList(6);
    L7  = new CircularList(7);
    L8  = new CircularList(8);
    L9  = new CircularList(9);
    L10 = new CircularList(10);
}

LinkedListLayer::~LinkedListLayer() {
    delete L1;  delete L2;  delete L3;
    delete L4;  delete L5;  delete L6;
    delete L7;  delete L8;  delete L9;
    delete L10;
}

void LinkedListLayer::init() {
    int zones[]  = {1, 2, 3, 4, 5};
    float vals[] = {25.0f, 26.0f, 24.0f, 27.0f, 25.0f};

    for (int i = 0; i < 5; i++) {
        L1->insertTail(zones[i], vals[i], globalTimestamp);
        L1->markVerified(globalTimestamp);
        L2->insertTail(zones[i], vals[i], globalTimestamp);
        L4->insertTail(zones[i], vals[i], globalTimestamp);
        L5->insertTail(zones[i], vals[i], globalTimestamp);
        L6->insertTail(zones[i], vals[i], globalTimestamp);
        L7->insertNode(zones[i], vals[i], globalTimestamp);
        L8->insertNode(zones[i], vals[i], globalTimestamp);
        L10->insertNode(zones[i], vals[i], globalTimestamp);
        globalTimestamp++;
    }

    cout << "  [INIT] Linked list layer initialised with 5 baseline events.\n";
}

void LinkedListLayer::storeEvent(int zoneID, float value) {
    int ts = globalTimestamp++;

    L1->insertTail(zoneID, value, ts);
    cout << "  [L1] Raw event stored: Zone=" << zoneID << " Val=" << value << " T=" << ts << "\n";

    bool noisy = false;
    EventNode* prev = L2->getTail();
    if (prev) noisy = detectNoise(value, prev->value);

    if (!noisy) {
        L1->markVerified(ts);
        L2->insertTail(zoneID, value, ts);
        L4->insertTail(zoneID, value, ts);
        L5->insertTail(zoneID, value, ts);
        L6->insertTail(zoneID, value, ts);
        cout << "  [L2] Verified and stored.\n";
    } else {
        cout << "  [NOISE] Event T=" << ts << " flagged as noise, not added to L2.\n";
    }

    float baseline = 25.0f;
    if (detectAnomaly(value, baseline)) {
        L3->insertTail(zoneID, value, ts);
        L3->markAnomaly(ts);
        cout << "  [L3] Anomaly detected and stored: Zone=" << zoneID << " Val=" << value << "\n";
        triggerEmergencyLoop(zoneID, value);
    }

    L8->insertNode(zoneID, value, ts);
}

void LinkedListLayer::traverseForward() const {
    cout << "\n  [FORWARD] L1 Raw Stream:\n";
    divider();
    L1->traverseForward();
    cout << "\n  [FORWARD] L2 Verified Stream:\n";
    divider();
    L2->traverseForward();
    cout << "\n  [FORWARD] L4 Correction Chain:\n";
    divider();
    L4->traverseForward();
}

void LinkedListLayer::traverseBackward() const {
    cout << "\n  [BACKWARD] L5 Backward Correction Chain:\n";
    divider();
    L5->traverseBackward();
    cout << "\n  [BACKWARD] L6 Sync Chain:\n";
    divider();
    L6->traverseBackward();
}

void LinkedListLayer::circularMonitoring() {
    cout << "\n  [CIRCULAR] L7 Local Monitoring Loop:\n";
    divider();
    L7->runOneCycle(L7->getSize());

    cout << "\n  [CIRCULAR] L8 System-wide Monitoring Loop:\n";
    divider();
    L8->runOneCycle(L8->getSize() < 5 ? L8->getSize() : 5);

    cout << "\n  [CIRCULAR] L10 Stability Loop:\n";
    divider();
    L10->runOneCycle(L10->getSize());
}

void LinkedListLayer::restoreLastStable() {
    cout << "\n  [RESTORE] Scanning L5 backward for last stable state...\n";
    divider();

    DEventNode* cur = L5->getTail();
    while (cur) {
        if (!cur->isCorrected) {
            cout << "  [STABLE] Found: Zone=" << cur->zoneID
                 << " Val=" << cur->value
                 << " T=" << cur->timestamp << "\n";
            cout << "  [RESTORE] System restored to T=" << cur->timestamp << "\n";
            return;
        }
        cur = cur->prev;
    }
    cout << "  [RESTORE] No stable state found. Using baseline (25.0C).\n";
}

void LinkedListLayer::correctEvent(int timestamp, float newValue) {
    L4->correctNode(timestamp, newValue);
    float delta = 0.5f;
    L4->forwardCorrect(timestamp, delta);
    L5->backwardCorrect(timestamp, -delta);
    syncAllChains();
}

void LinkedListLayer::syncAllChains() {
    cout << "  [SYNC] Synchronising L4, L5, L6 chains...\n";
    DEventNode* cur4 = L4->getHead();
    DEventNode* cur6 = L6->getHead();
    while (cur4 && cur6) {
        cur6->value = cur4->value;
        cur4 = cur4->next;
        cur6 = cur6->next;
    }
    cout << "  [SYNC] All chains synchronised.\n";
}

void LinkedListLayer::triggerEmergencyLoop(int zoneID, float value) {
    int ts = globalTimestamp++;
    L9->insertNode(zoneID, value, ts);
    cout << "  [L9] Emergency loop triggered for Zone=" << zoneID << "\n";
    L9->runOneCycle(L9->getSize() < 3 ? L9->getSize() : 3);
}

void LinkedListLayer::runStabilityCheck() {
    cout << "\n  [L10] Stability check across all monitored zones:\n";
    divider();
    L10->runOneCycle(L10->getSize());
}

SinglyList*   LinkedListLayer::getRawStream()      const { return L1; }
SinglyList*   LinkedListLayer::getVerifiedStream() const { return L2; }
SinglyList*   LinkedListLayer::getAnomalyStream()  const { return L3; }
CircularList* LinkedListLayer::getEmergencyLoop()  const { return L9; }
int           LinkedListLayer::getTimestamp()      const { return globalTimestamp; }