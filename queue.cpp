#include "queue.h"

void QueueLayer::divider() const {
    cout << "  ------------------------------------------------------------\n";
}

SimpleQueue::SimpleQueue(int lbl)
    : front(0), rear(0), count(0), label(lbl) {}

bool SimpleQueue::enqueue(const Task& t) {
    if (isFull()) {
        cout << "  [Q" << label << "] Queue full. Cannot enqueue task " << t.taskID << "\n";
        return false;
    }
    data[rear] = t;
    rear = (rear + 1) % MAX_QUEUE_SIZE;
    count++;
    return true;
}

bool SimpleQueue::dequeue(Task& out) {
    if (isEmpty()) return false;
    out = data[front];
    front = (front + 1) % MAX_QUEUE_SIZE;
    count--;
    return true;
}

bool SimpleQueue::peek(Task& out) const {
    if (isEmpty()) return false;
    out = data[front];
    return true;
}

bool SimpleQueue::isEmpty() const { return count == 0; }
bool SimpleQueue::isFull()  const { return count == MAX_QUEUE_SIZE; }
int  SimpleQueue::getCount() const { return count; }
int  SimpleQueue::getLabel() const { return label; }

void SimpleQueue::display() const {
    if (isEmpty()) {
        cout << "  [Q" << label << "] Empty.\n";
        return;
    }
    cout << "  [Q" << label << "] Tasks (" << count << "):\n";
    for (int i = 0; i < count; i++) {
        int idx = (front + i) % MAX_QUEUE_SIZE;
        cout << "  -> TaskID=" << data[idx].taskID
             << " Zone="     << data[idx].zoneID
             << " Priority=" << data[idx].priority
             << " Val="      << data[idx].sensorValue
             << (data[idx].isPaused ? " [PAUSED]" : "") << "\n";
    }
}

void SimpleQueue::clear() {
    front = 0;
    rear  = 0;
    count = 0;
}

PriorityQueue::PriorityQueue(int lbl) : count(0), label(lbl) {}

void PriorityQueue::bubbleUp(int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (data[parent].priority < data[idx].priority) {
            Task tmp      = data[parent];
            data[parent]  = data[idx];
            data[idx]     = tmp;
            idx = parent;
        } else break;
    }
}

void PriorityQueue::bubbleDown(int idx) {
    while (true) {
        int left    = 2 * idx + 1;
        int right   = 2 * idx + 2;
        int largest = idx;

        if (left  < count && data[left].priority  > data[largest].priority) largest = left;
        if (right < count && data[right].priority > data[largest].priority) largest = right;

        if (largest != idx) {
            Task tmp       = data[largest];
            data[largest]  = data[idx];
            data[idx]      = tmp;
            idx = largest;
        } else break;
    }
}

bool PriorityQueue::enqueue(const Task& t) {
    if (isFull()) {
        cout << "  [Q" << label << "] Priority queue full.\n";
        return false;
    }
    data[count] = t;
    bubbleUp(count);
    count++;
    return true;
}

bool PriorityQueue::dequeue(Task& out) {
    if (isEmpty()) return false;
    out        = data[0];
    data[0]    = data[count - 1];
    count--;
    if (count > 0) bubbleDown(0);
    return true;
}

bool PriorityQueue::peek(Task& out) const {
    if (isEmpty()) return false;
    out = data[0];
    return true;
}

bool PriorityQueue::isEmpty() const { return count == 0; }
bool PriorityQueue::isFull()  const { return count == MAX_QUEUE_SIZE; }
int  PriorityQueue::getCount() const { return count; }

void PriorityQueue::display() const {
    if (isEmpty()) {
        cout << "  [Q" << label << "] Empty.\n";
        return;
    }
    cout << "  [Q" << label << "] Priority Queue (" << count << " tasks, highest first):\n";
    for (int i = 0; i < count; i++) {
        cout << "  -> TaskID=" << data[i].taskID
             << " Zone="     << data[i].zoneID
             << " Priority=" << data[i].priority
             << " Val="      << data[i].sensorValue << "\n";
    }
}

void PriorityQueue::clear() { count = 0; }

QueueLayer::QueueLayer() : taskCounter(0), systemPaused(false) {
    Q1 = new SimpleQueue(1);
    Q2 = new SimpleQueue(2);
    Q3 = new PriorityQueue(3);
    Q4 = new SimpleQueue(4);
}

QueueLayer::~QueueLayer() {
    delete Q1;
    delete Q2;
    delete Q3;
    delete Q4;
}

void QueueLayer::init() {
    int zones[]      = {1, 2, 3, 4, 5};
    float vals[]     = {25.0f, 26.0f, 24.0f, 27.0f, 25.0f};

    for (int i = 0; i < 5; i++) {
        Task t(taskCounter++, zones[i], 1, vals[i]);
        Q1->enqueue(t);
    }

    cout << "  [INIT] Queue layer initialised with 5 routine tasks.\n";
}

void QueueLayer::addRoutineTask(int zoneID) {
    Task t(taskCounter++, zoneID, 1, 0.0f);
    if (Q1->enqueue(t))
        cout << "  [Q1] Routine task added: TaskID=" << t.taskID << " Zone=" << zoneID << "\n";
}

void QueueLayer::addSurveillanceTask(int zoneID) {
    Task t(taskCounter++, zoneID, 2, 0.0f);
    if (Q2->enqueue(t))
        cout << "  [Q2] Surveillance task added: TaskID=" << t.taskID << " Zone=" << zoneID << "\n";
}

void QueueLayer::addEmergencyTask(int zoneID) {
    Task t(taskCounter++, zoneID, 10, 0.0f);
    if (Q3->enqueue(t))
        cout << "  [Q3] Emergency task added: TaskID=" << t.taskID << " Zone=" << zoneID << " Priority=10\n";
}

void QueueLayer::addMultiFactorTask(int zoneID, float temp, float smoke) {
    float combined = (temp + smoke) / 2.0f;
    int   pri      = (combined > 50.0f) ? 8 : 4;
    Task  t(taskCounter++, zoneID, pri, combined);
    if (Q4->enqueue(t))
        cout << "  [Q4] Multi-factor task added: Zone=" << zoneID
             << " CombinedVal=" << combined << " Priority=" << pri << "\n";
}

void QueueLayer::triggerEmergency(int zoneID) {
    cout << "\n  [EMERGENCY] Triggering emergency for Zone " << zoneID << "\n";
    divider();
    Task t(taskCounter++, zoneID, 10, 99.0f);
    Q3->enqueue(t);
    cout << "  [Q3] Emergency task enqueued with Priority=10\n";

    Task routine;
    if (Q1->peek(routine)) {
        cout << "  [Q1] Routine processing paused. Emergency takes priority.\n";
    }
}

void QueueLayer::priorityFireResponse() {
    cout << "\n  [FIRE RESPONSE] Processing emergency queue first...\n";
    divider();

    if (Q3->isEmpty()) {
        cout << "  [Q3] No emergency tasks pending.\n";
        return;
    }

    Task t;
    int processed = 0;
    while (Q3->dequeue(t)) {
        cout << "  [PROCESSED] TaskID=" << t.taskID
             << " Zone=" << t.zoneID
             << " Priority=" << t.priority << "\n";
        processed++;
    }
    cout << "  [DONE] " << processed << " emergency tasks processed.\n";
}

void QueueLayer::processTasks() {
    if (systemPaused) {
        cout << "  [PAUSED] System is paused. Resume before processing.\n";
        return;
    }

    cout << "\n  [PROCESS] Processing all queues (Emergency first)...\n";
    divider();

    Task t;
    int total = 0;

    cout << "  -- Q3 Emergency --\n";
    while (Q3->dequeue(t)) {
        cout << "  [Q3] TaskID=" << t.taskID << " Zone=" << t.zoneID << " Priority=" << t.priority << "\n";
        total++;
    }

    cout << "  -- Q2 Surveillance --\n";
    while (Q2->dequeue(t)) {
        cout << "  [Q2] TaskID=" << t.taskID << " Zone=" << t.zoneID << "\n";
        total++;
    }

    cout << "  -- Q4 Multi-Factor --\n";
    while (Q4->dequeue(t)) {
        cout << "  [Q4] TaskID=" << t.taskID << " Zone=" << t.zoneID << " Val=" << t.sensorValue << "\n";
        total++;
    }

    cout << "  -- Q1 Routine --\n";
    while (Q1->dequeue(t)) {
        cout << "  [Q1] TaskID=" << t.taskID << " Zone=" << t.zoneID << "\n";
        total++;
    }

    cout << "  [DONE] " << total << " tasks processed.\n";
}

void QueueLayer::pauseResumeTasks() {
    systemPaused = !systemPaused;
    if (systemPaused) {
        cout << "  [PAUSED] Task processing paused. Emergency queue still active.\n";

        Task t;
        if (Q1->peek(t)) {
            cout << "  [Q1] Next routine task on hold: TaskID=" << t.taskID << " Zone=" << t.zoneID << "\n";
        }
    } else {
        cout << "  [RESUMED] Task processing resumed.\n";
        divider();
        Q1->display();
        Q2->display();
        Q3->display();
        Q4->display();
    }
}

int QueueLayer::getTotalPending() const {
    return Q1->getCount() + Q2->getCount() + Q3->getCount() + Q4->getCount();
}

int QueueLayer::getEmergencyCount() const {
    return Q3->getCount();
}

SimpleQueue*   QueueLayer::getRoutineQueue()   const { return Q1; }
PriorityQueue* QueueLayer::getEmergencyQueue() const { return Q3; }