#include "queue.h"

void QueueLayer::divider() const {
    cout<<"  ------------------------------------------------------------\n";
}

SimpleQueue::SimpleQueue(int lbl)
    : front(0), rear(0), count(0), label(lbl) {}

bool SimpleQueue::enqueue(const Task& t) {
    if (isFull()) {
        cout<< "  "<<t.taskID<<"\n";
        return false;
    }
    data[rear] = t;
    rear = (rear + 1) % maxQSize;
    count++;
    return true;
}

bool SimpleQueue::dequeue(Task& out) {
    if (isEmpty()) return false;
    out = data[front];
    front = (front + 1) % maxQSize;
    count--;
    return true;
}

bool SimpleQueue::peek(Task& out) const {
    if (isEmpty()) return false;
    out = data[front];
    return true;
}

bool SimpleQueue::isEmpty() const { return count == 0; }
bool SimpleQueue::isFull()  const { return count == maxQSize; }
int  SimpleQueue::getCount() const { return count; }
int  SimpleQueue::getLabel() const { return label; }

void SimpleQueue::display() const {
    if (isEmpty()) {
        cout<< "  ";
        return;
    }
    cout<< "  "<<count<<"):\n";
    for (int i = 0; i < count; i++) {
        int idx = (front + i) % maxQSize;
        cout<<"  -> TaskID="<<data[idx].taskID
            <<" Zone="    <<data[idx].zoneID
            <<" Priority="<<data[idx].priority
            <<" Val="     <<data[idx].sensorValue
            <<(data[idx].isPaused ? " " : "")<<"\n";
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
    }}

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
    }}

bool PriorityQueue::enqueue(const Task& t) {
    if (isFull()) {
        cout<< "  ";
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
bool PriorityQueue::isFull()  const { return count == maxQSize; }
int  PriorityQueue::getCount() const { return count; }

void PriorityQueue::display() const {
    if (isEmpty()) {
        cout<< "  ";
        return;
    }
    cout<< "  "<<count<<" tasks, highest first):\n";
    for (int i = 0; i < count; i++) {
        cout<<"  -> TaskID="<<data[i].taskID
            <<" Zone="    <<data[i].zoneID
            <<" Priority="<<data[i].priority
            <<" Val="     <<data[i].sensorValue<<"\n";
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
    float vals[]     = {25.0, 26.0, 24.0, 27.0, 25.0};

    for (int i = 0; i < 5; i++) {
        Task t(taskCounter++, zones[i], 1, vals[i]);
        Q1->enqueue(t);
    }

    cout<<"  Queue layer initialised with 5 routine tasks.\n";
}

void QueueLayer::addRoutineTask(int zoneID) {
    Task t(taskCounter++, zoneID, 1, 0.0);
    if (Q1->enqueue(t))
        cout<<"  Routine task added: TaskID="<<t.taskID<<" Zone="<<zoneID<<"\n";
}

void QueueLayer::addSurveillanceTask(int zoneID) {
    Task t(taskCounter++, zoneID, 2, 0.0);
    if (Q2->enqueue(t))
        cout<<"  Surveillance task added: TaskID="<<t.taskID<<" Zone="<<zoneID<<"\n";
}

void QueueLayer::addEmergencyTask(int zoneID) {
    Task t(taskCounter++, zoneID, 10, 0.0);
    if (Q3->enqueue(t))
        cout<<"  Emergency task added: TaskID="<<t.taskID<<" Zone="<<zoneID<<" Priority=10\n";
}

void QueueLayer::addMultiFactorTask(int zoneID, float temp, float smoke) {
    float combined = (temp + smoke) / 2.0;
    int   pri      = (combined > 50.0) ? 8 : 4;
    Task  t(taskCounter++, zoneID, pri, combined);
    if (Q4->enqueue(t))
        cout<<"  Multi-factor task added: Zone="<<zoneID
            <<" CombinedVal="<<combined<<" Priority="<<pri<<"\n";
}

void QueueLayer::triggerEmergency(int zoneID) {
    cout<<"\n  Triggering emergency for Zone "<<zoneID<<"\n";
    divider();
    Task t(taskCounter++, zoneID, 10, 99.0);
    Q3->enqueue(t);
    cout<<"  Emergency task enqueued with Priority=10\n";

    Task routine;
    if (Q1->peek(routine)) {
        cout<<"  Routine processing paused. Emergency takes priority.\n";
    }
}

void QueueLayer::priorityFireResponse() {
    cout<<"\n  Processing emergency queue first...\n";
    divider();

    if (Q3->isEmpty()) {
        cout<<"  No emergency tasks pending.\n";
        return;
    }

    Task t;
    int processed = 0;
    while (Q3->dequeue(t)) {
        cout<<"  TaskID="<<t.taskID
            <<" Zone="<<t.zoneID
            <<" Priority="<<t.priority<<"\n";
        processed++;
    }
    cout<<"  "<<processed<<" emergency tasks processed.\n";
}

void QueueLayer::processTasks() {
    if (systemPaused) {
        cout<<"  System is paused. Resume before processing.\n";
        return;
    }

    cout<<"\n  Processing all queues...\n";
    divider();

    Task t;
    int total = 0;

    cout<<"  -- Q3 Emergency --\n";
    while (Q3->dequeue(t)) {
        cout<<"  TaskID="<<t.taskID<<" Zone="<<t.zoneID<<" Priority="<<t.priority<<"\n";
        total++;
    }

    cout<<"  -- Q2 Surveillance --\n";
    while (Q2->dequeue(t)) {
        cout<<"  TaskID="<<t.taskID<<" Zone="<<t.zoneID<<"\n";
        total++;
    }

    cout<<"  -- Q4 Multi-Factor --\n";
    while (Q4->dequeue(t)) {
        cout<<"  TaskID="<<t.taskID<<" Zone="<<t.zoneID<<" Val="<<t.sensorValue<<"\n";
        total++;
    }

    cout<<"  -- Q1 Routine --\n";
    while (Q1->dequeue(t)) {
        cout<<"  TaskID="<<t.taskID<<" Zone="<<t.zoneID<<"\n";
        total++;
    }

    cout<<"  "<<total<<" tasks processed.\n";
}

void QueueLayer::pauseResumeTasks() {
    systemPaused = !systemPaused;
    if (systemPaused) {
        cout<<"  Task processing paused. Emergency queue still active.\n";

        Task t;
        if (Q1->peek(t)) {
            cout<<"  Next routine task on hold: TaskID="<<t.taskID<<" Zone="<<t.zoneID<<"\n";
        }
    } else {
        cout<<"  Task processing resumed.\n";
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