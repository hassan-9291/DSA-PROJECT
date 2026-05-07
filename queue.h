#pragma once
#include <iostream>
using namespace std;

const int MAX_QUEUE_SIZE = 50;

struct Task {
    int   taskID;
    int   zoneID;
    int   priority;
    float sensorValue;
    bool  isProcessed;
    bool  isPaused;

    Task() : taskID(0), zoneID(0), priority(0),
             sensorValue(0), isProcessed(false), isPaused(false) {}

    Task(int tid, int zid, int pri, float val)
        : taskID(tid), zoneID(zid), priority(pri),
          sensorValue(val), isProcessed(false), isPaused(false) {}
};

class SimpleQueue {
private:
    Task data[MAX_QUEUE_SIZE];
    int  front;
    int  rear;
    int  count;
    int  label;

public:
    SimpleQueue(int lbl);

    bool enqueue(const Task& t);
    bool dequeue(Task& out);
    bool peek(Task& out) const;
    bool isEmpty() const;
    bool isFull()  const;
    int  getCount() const;
    int  getLabel() const;
    void display() const;
    void clear();
};

class PriorityQueue {
private:
    Task data[MAX_QUEUE_SIZE];
    int  count;
    int  label;

    void bubbleUp(int idx);
    void bubbleDown(int idx);

public:
    PriorityQueue(int lbl);

    bool enqueue(const Task& t);
    bool dequeue(Task& out);
    bool peek(Task& out) const;
    bool isEmpty() const;
    bool isFull()  const;
    int  getCount() const;
    void display() const;
    void clear();
};

class QueueLayer {
private:
    SimpleQueue*   Q1;
    SimpleQueue*   Q2;
    PriorityQueue* Q3;
    SimpleQueue*   Q4;

    int  taskCounter;
    bool systemPaused;

    void divider() const;

public:
    QueueLayer();
    ~QueueLayer();

    void init();

    void addRoutineTask(int zoneID);
    void addSurveillanceTask(int zoneID);
    void addEmergencyTask(int zoneID);
    void addMultiFactorTask(int zoneID, float temp, float smoke);

    void triggerEmergency(int zoneID);
    void priorityFireResponse();
    void processTasks();
    void pauseResumeTasks();

    int  getTotalPending() const;
    int  getEmergencyCount() const;

    SimpleQueue*   getRoutineQueue()     const;
    PriorityQueue* getEmergencyQueue()   const;
};