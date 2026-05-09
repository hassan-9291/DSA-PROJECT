#include "scenarios.h"
#include <iostream>
using namespace std;

static void divider() {
    cout<<"  =========="<<endl;
}

static void sub() {
    cout<<"  ------------------------------------------------------------"<<endl;
}

void runScenario1(ArrayLayer& arr, LinkedListLayer& ll, QueueLayer& q,
                  TreeLayer& tree, GraphLayer& graph, HashLayer& hash) {
    divider();
    cout<<"  scenario 1: cascading fire and resource conflict"<<endl;
    divider();

    cout<<"\n  [step 1] inject fire data zone 3"<<endl;
    sub();
    arr.injectReading(3, 28.0f, 10.0f, 15.0f);
    arr.injectReading(3, 38.0f, 40.0f, 20.0f);
    arr.injectReading(3, 52.0f, 80.0f, 25.0f); //crosses threshold
    arr.compareWithBaseline();

    cout<<"\n  [step 2] store events in linked list"<<endl;
    sub();
    ll.storeEvent(3, 28.0f);
    ll.storeEvent(3, 38.0f);
    ll.storeEvent(3, 52.0f); //anomaly triggers l3 and l9
    ll.traverseForward();

    cout<<"\n  [step 3] fire spread to zone 4 and 6"<<endl;
    sub();
    arr.injectReading(4, 48.0f, 65.0f, 18.0f);
    arr.injectReading(6, 46.0f, 72.0f, 22.0f);
    ll.storeEvent(4, 48.0f);
    ll.storeEvent(6, 46.0f);

    cout<<"\n  [step 4] validate sensor stream"<<endl;
    sub();
    arr.validateAndFilter();

    cout<<"\n  [step 5] queue emergency tasks"<<endl;
    sub();
    q.triggerEmergency(3);
    q.addEmergencyTask(4);
    q.addEmergencyTask(6);
    q.addMultiFactorTask(3, 52.0f, 80.0f);

    cout<<"\n  [step 6] compute risk and zone decisions"<<endl;
    sub();
    tree.computeRiskScore(3, arr);
    tree.computeRiskScore(4, arr);
    tree.computeRiskScore(6, arr);
    tree.zoneLevelDecision(3);
    tree.zoneLevelDecision(4);
    tree.zoneLevelDecision(6);

    cout<<"\n  [step 7] bfs fire spread from zone 3"<<endl;
    sub();
    graph.setFireLevel(3, 1.0f);
    graph.bfsFireSpread(3);

    cout<<"\n  [step 8] safe path zone 3 to zone 10"<<endl;
    sub();
    graph.computeSafePath(3, 10);

    cout<<"\n  [step 9] index fire zones in hash"<<endl;
    sub();
    hash.insertData(3, 52.0f, 80.0f);
    hash.insertData(4, 48.0f, 65.0f);
    hash.insertData(6, 46.0f, 72.0f);
    hash.retrieveData(3);

    cout<<"\n  [step 10] allocate resources process queue"<<endl;
    sub();
    tree.allocateResources();
    q.priorityFireResponse();

    cout<<"\n  [step 11] regional and global decision"<<endl;
    sub();
    tree.regionalDecision();
    tree.globalEmergencyDecision();
    tree.executeFinalAction();

    divider();
    cout<<"  [scenario 1 complete]"<<endl;
    divider();
}

void runScenario2(ArrayLayer& arr, LinkedListLayer& ll, QueueLayer& q,
                  TreeLayer& tree, GraphLayer& graph, HashLayer& hash) {
    divider();
    cout<<"  scenario 2: sensor failure and reconstruction"<<endl;
    divider();

    cout<<"\n  [step 1] inject corrupt data zone 2"<<endl;
    sub();
    arr.injectReading(2, 26.0f,  5.0f, 10.0f); //good
    arr.injectReading(2, 150.0f, 5.0f, 10.0f); //rejected
    arr.injectReading(2, -20.0f, 5.0f, 10.0f); //rejected
    arr.injectReading(2, 999.0f, 5.0f, 10.0f); //rejected

    cout<<"\n  [step 2] validate and filter bad readings"<<endl;
    sub();
    arr.validateAndFilter();

    cout<<"\n  [step 3] store last good event"<<endl;
    sub();
    ll.storeEvent(2, 26.0f);
    ll.traverseForward();

    cout<<"\n  [step 4] restore last stable state"<<endl;
    sub();
    ll.restoreLastStable();

    cout<<"\n  [step 5] interpolate missing zone 2 value"<<endl;
    sub();
    arr.storeDynamic();
    arr.display2DMatrix();

    cout<<"\n  [step 6] correct event chain"<<endl;
    sub();
    ll.correctEvent(1, 26.5f);
    ll.traverseBackward();

    cout<<"\n  [step 7] queue reconstruction task"<<endl;
    sub();
    q.addSurveillanceTask(2);
    q.addRoutineTask(2);
    q.processTasks();

    cout<<"\n  [step 8] recompute risk zone 2"<<endl;
    sub();
    tree.computeRiskScore(2, arr);
    tree.zoneLevelDecision(2);

    cout<<"\n  [step 9] update hash with reconstructed value"<<endl;
    sub();
    hash.insertData(2, 26.5f, 5.0f);
    hash.retrieveData(2);
    hash.updateCache(2);

    cout<<"\n  [step 10] circular monitoring stability check"<<endl;
    sub();
    ll.circularMonitoring();

    divider();
    cout<<"  [scenario 2 complete]"<<endl;
    divider();
}

void runScenario3(ArrayLayer& arr, LinkedListLayer& ll, QueueLayer& q,
                  TreeLayer& tree, GraphLayer& graph, HashLayer& hash) {
    divider();
    cout<<"  scenario 3: multi factor anomaly escalation"<<endl;
    divider();

    cout<<"\n  [step 1] inject anomaly readings multi zone"<<endl;
    sub();
    arr.injectReading(5, 50.0f, 75.0f, 30.0f); //fire risk
    arr.injectReading(7, 35.0f, 20.0f, 60.0f); //human activity
    arr.setHumidity(7, 15.0f);                  //dry condition
    arr.injectReading(9, 47.0f, 55.0f, 25.0f); //wildlife spike

    cout<<"\n  [step 2] store anomaly events"<<endl;
    sub();
    ll.storeEvent(5, 50.0f);
    ll.storeEvent(7, 35.0f);
    ll.storeEvent(9, 47.0f);
    ll.traverseForward();

    cout<<"\n  [step 3] filter validate readings"<<endl;
    sub();
    arr.validateAndFilter();
    arr.displayZoneConditions();

    cout<<"\n  [step 4] compute risk zones 5 7 9"<<endl;
    sub();
    tree.computeRiskScore(5, arr);
    tree.computeRiskScore(7, arr);
    tree.computeRiskScore(9, arr);

    cout<<"\n  [step 5] multi factor queue tasks"<<endl;
    sub();
    q.addMultiFactorTask(5, 50.0f, 75.0f);
    q.addMultiFactorTask(7, 35.0f, 20.0f);
    q.addMultiFactorTask(9, 47.0f, 55.0f);

    cout<<"\n  [step 6] zone decisions"<<endl;
    sub();
    tree.zoneLevelDecision(5);
    tree.zoneLevelDecision(7);
    tree.zoneLevelDecision(9);

    cout<<"\n  [step 7] dfs from zone 5"<<endl;
    sub();
    graph.dfsTraversal(5);

    cout<<"\n  [step 8] bfs from zone 7"<<endl;
    sub();
    graph.bfsTraversal(7);

    cout<<"\n  [step 9] index anomaly zones in hash"<<endl;
    sub();
    hash.insertData(5, 50.0f, 75.0f);
    hash.insertData(7, 35.0f, 20.0f);
    hash.insertData(9, 47.0f, 55.0f);
    hash.viewIndexTable();

    cout<<"\n  [step 10] regional escalation check"<<endl;
    sub();
    tree.regionalDecision();

    cout<<"\n  [step 11] process all tasks"<<endl;
    sub();
    q.processTasks();

    cout<<"\n  [step 12] circular monitoring all zones"<<endl;
    sub();
    ll.circularMonitoring();

    divider();
    cout<<"  [scenario 3 complete]"<<endl;
    divider();
}

void runScenario4(ArrayLayer& arr, LinkedListLayer& ll, QueueLayer& q,
                  TreeLayer& tree, GraphLayer& graph, HashLayer& hash) {
    divider();
    cout<<"  scenario 4: system overload and load redistribution"<<endl;
    divider();

    cout<<"\n  [step 1] flood all queues simulate overload"<<endl;
    sub();
    for(int z=1; z<=10; z++) {
        arr.injectReading(z, 25.0f+z, (float)(z*3), 10.0f);
        q.addRoutineTask(z);
    }
    for(int z=1; z<=5; z++) {
        q.addSurveillanceTask(z);
        q.addMultiFactorTask(z, 30.0f+z, (float)(z*5));
    }

    cout<<"\n  [step 2] check queue load before fix"<<endl;
    sub();
    cout<<"  total pending : "<<q.getTotalPending()<<endl;
    cout<<"  emergency     : "<<q.getEmergencyCount()<<endl;

    cout<<"\n  [step 3] critical readings during overload"<<endl;
    sub();
    arr.injectReading(3, 55.0f, 85.0f, 35.0f);
    arr.injectReading(8, 49.0f, 71.0f, 28.0f);
    q.triggerEmergency(3);
    q.triggerEmergency(8);

    cout<<"\n  [step 4] save state snapshot"<<endl;
    sub();
    ll.storeEvent(3, 55.0f);
    ll.storeEvent(8, 49.0f);
    ll.restoreLastStable();

    cout<<"\n  [step 5] pause routine tasks"<<endl;
    sub();
    q.pauseResumeTasks();

    cout<<"\n  [step 6] drain emergency queue first"<<endl;
    sub();
    q.priorityFireResponse();

    cout<<"\n  [step 7] resume and process remaining"<<endl;
    sub();
    q.pauseResumeTasks();
    q.processTasks();

    cout<<"\n  [step 8] cache hot zones for fast access"<<endl;
    sub();
    hash.insertData(3, 55.0f, 85.0f);
    hash.insertData(8, 49.0f, 71.0f);
    hash.updateCache(3);
    hash.updateCache(8);
    hash.retrieveData(3);
    hash.retrieveData(8);

    cout<<"\n  [step 9] risk assessment critical zones"<<endl;
    sub();
    tree.computeRiskScore(3, arr);
    tree.computeRiskScore(8, arr);
    tree.zoneLevelDecision(3);
    tree.zoneLevelDecision(8);

    cout<<"\n  [step 10] block overloaded routes"<<endl;
    sub();
    graph.updateBlockedRoutes(3);
    graph.computeSafePath(1, 10);

    cout<<"\n  [step 11] display grid under load"<<endl;
    sub();
    arr.display2DMatrix();

    cout<<"\n  [step 12] global decision after redistribution"<<endl;
    sub();
    tree.regionalDecision();
    tree.globalEmergencyDecision();
    tree.executeFinalAction();

    cout<<"\n  [step 13] reopen blocked routes"<<endl;
    sub();
    graph.updateBlockedRoutes(3);

    divider();
    cout<<"  [scenario 4 complete]"<<endl;
    divider();
}

void runScenario5(ArrayLayer& arr, LinkedListLayer& ll, QueueLayer& q,
                  TreeLayer& tree, GraphLayer& graph, HashLayer& hash) {
    divider();
    cout<<"  scenario 5: global multi zone emergency sync"<<endl;
    divider();

    cout<<"\n  [step 1] inject emergency data all zones"<<endl;
    sub();
    float temps[] = {55.0f,48.0f,60.0f,46.0f,52.0f,
                     50.0f,47.0f,53.0f,49.0f,58.0f};
    float smokes[] = {80.0f,65.0f,90.0f,60.0f,75.0f,
                      70.0f,62.0f,78.0f,68.0f,85.0f};
    for(int z=1; z<=10; z++)
        arr.injectReading(z, temps[z-1], smokes[z-1], 20.0f+z);

    cout<<"\n  [step 2] validate all readings"<<endl;
    sub();
    arr.validateAndFilter();
    arr.compareWithBaseline();

    cout<<"\n  [step 3] store all emergency events"<<endl;
    sub();
    for(int z=1; z<=10; z++)
        ll.storeEvent(z, temps[z-1]);
    ll.traverseForward();

    cout<<"\n  [step 4] queue emergency all zones"<<endl;
    sub();
    for(int z=1; z<=10; z++)
        q.addEmergencyTask(z);
    cout<<"  emergency queued : "<<q.getEmergencyCount()<<endl;

    cout<<"\n  [step 5] compute risk all 10 zones"<<endl;
    sub();
    for(int z=1; z<=10; z++)
        tree.computeRiskScore(z, arr);

    cout<<"\n  [step 6] zone decisions all zones"<<endl;
    sub();
    for(int z=1; z<=10; z++)
        tree.zoneLevelDecision(z);

    cout<<"\n  [step 7] bfs fire spread from zone 3"<<endl;
    sub();
    graph.setFireLevel(3, 1.0f);
    graph.bfsFireSpread(3);

    cout<<"\n  [step 8] dfs deep analysis zone 1"<<endl;
    sub();
    graph.dfsTraversal(1);

    cout<<"\n  [step 9] block high fire zones"<<endl;
    sub();
    graph.updateBlockedRoutes(3);
    graph.updateBlockedRoutes(10);
    graph.computeSafePath(1, 9);

    cout<<"\n  [step 10] index all zones in hash"<<endl;
    sub();
    for(int z=1; z<=10; z++)
        hash.insertData(z, temps[z-1], smokes[z-1]);
    hash.viewIndexTable();
    hash.handleCollisions();

    cout<<"\n  [step 11] regional decision"<<endl;
    sub();
    tree.regionalDecision();

    cout<<"\n  [step 12] global emergency decision"<<endl;
    sub();
    tree.globalEmergencyDecision();

    cout<<"\n  [step 13] process all emergency tasks"<<endl;
    sub();
    q.priorityFireResponse();

    cout<<"\n  [step 14] display full forest grid"<<endl;
    sub();
    arr.display2DMatrix();
    arr.displayZoneConditions();

    cout<<"\n  [step 15] circular monitoring all zones"<<endl;
    sub();
    ll.circularMonitoring();

    cout<<"\n  [step 16] execute final action"<<endl;
    sub();
    tree.executeFinalAction();

    cout<<"\n  [step 17] restore blocked routes"<<endl;
    sub();
    graph.updateBlockedRoutes(3);
    graph.updateBlockedRoutes(10);

    divider();
    cout<<"  [scenario 5 complete]"<<endl;
    divider();
}