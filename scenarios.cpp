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

    cout<<"\n  inject fire data zone 3"<<endl;
    sub();
    arr.injectReading(3, 28.0, 10.0, 15.0);
    arr.injectReading(3, 38.0, 40.0, 20.0);
    arr.injectReading(3, 52.0, 80.0, 25.0); //crosses threshold
    arr.compareWithBaseline();

    cout<<"\n  store events in linked list"<<endl;
    sub();
    ll.storeEvent(3, 28.0);
    ll.storeEvent(3, 38.0);
    ll.storeEvent(3, 52.0); //anomaly triggers l3 and l9
    ll.traverseForward();

    cout<<"\n  fire spread to zone 4 and 6"<<endl;
    sub();
    arr.injectReading(4, 48.0, 65.0, 18.0);
    arr.injectReading(6, 46.0, 72.0, 22.0);
    ll.storeEvent(4, 48.0);
    ll.storeEvent(6, 46.0);

    cout<<"\n  validate sensor stream"<<endl;
    sub();
    arr.validateAndFilter();

    cout<<"\n  queue emergency tasks"<<endl;
    sub();
    q.triggerEmergency(3);
    q.addEmergencyTask(4);
    q.addEmergencyTask(6);
    q.addMultiFactorTask(3, 52.0, 80.0);

    cout<<"\n  compute risk and zone decisions"<<endl;
    sub();
    tree.computeRiskScore(3, arr);
    tree.computeRiskScore(4, arr);
    tree.computeRiskScore(6, arr);
    tree.zoneLevelDecision(3);
    tree.zoneLevelDecision(4);
    tree.zoneLevelDecision(6);

    cout<<"\n  bfs fire spread from zone 3"<<endl;
    sub();
    graph.setFireLevel(3, 1.0);
    graph.bfsFireSpread(3);

    cout<<"\n  safe path zone 3 to zone 10"<<endl;
    sub();
    graph.computeSafePath(3, 10);

    cout<<"\n  index fire zones in hash"<<endl;
    sub();
    hash.insertData(3, 52.0, 80.0);
    hash.insertData(4, 48.0, 65.0);
    hash.insertData(6, 46.0, 72.0);
    hash.retrieveData(3);

    cout<<"\n  allocate resources process queue"<<endl;
    sub();
    tree.allocateResources();
    q.priorityFireResponse();

    cout<<"\n  regional and global decision"<<endl;
    sub();
    tree.regionalDecision();
    tree.globalEmergencyDecision();
    tree.executeFinalAction();

    divider();
    cout<<"  "<<endl;
    divider();
}

void runScenario2(ArrayLayer& arr, LinkedListLayer& ll, QueueLayer& q,
                  TreeLayer& tree, GraphLayer& graph, HashLayer& hash) {
    divider();
    cout<<"  scenario 2: sensor failure and reconstruction"<<endl;
    divider();

    cout<<"\n  inject corrupt data zone 2"<<endl;
    sub();
    arr.injectReading(2, 26.0,  5.0, 10.0); //good
    arr.injectReading(2, 150.0, 5.0, 10.0); //rejected
    arr.injectReading(2, -20.0, 5.0, 10.0); //rejected
    arr.injectReading(2, 999.0, 5.0, 10.0); //rejected

    cout<<"\n  validate and filter bad readings"<<endl;
    sub();
    arr.validateAndFilter();

    cout<<"\n  store last good event"<<endl;
    sub();
    ll.storeEvent(2, 26.0);
    ll.traverseForward();

    cout<<"\n  restore last stable state"<<endl;
    sub();
    ll.restoreLastStable();

    cout<<"\n  interpolate missing zone 2 value"<<endl;
    sub();
    arr.storeDynamic();
    arr.display2DMatrix();

    cout<<"\n  correct event chain"<<endl;
    sub();
    ll.correctEvent(1, 26.5);
    ll.traverseBackward();

    cout<<"\n  queue reconstruction task"<<endl;
    sub();
    q.addSurveillanceTask(2);
    q.addRoutineTask(2);
    q.processTasks();

    cout<<"\n  recompute risk zone 2"<<endl;
    sub();
    tree.computeRiskScore(2, arr);
    tree.zoneLevelDecision(2);

    cout<<"\n  update hash with reconstructed value"<<endl;
    sub();
    hash.insertData(2, 26.5, 5.0);
    hash.retrieveData(2);
    hash.updateCache(2);

    cout<<"\n  circular monitoring stability check"<<endl;
    sub();
    ll.circularMonitoring();

    divider();
    cout<<"  "<<endl;
    divider();
}

void runScenario3(ArrayLayer& arr, LinkedListLayer& ll, QueueLayer& q,
                  TreeLayer& tree, GraphLayer& graph, HashLayer& hash) {
    divider();
    cout<<"  scenario 3: multi factor anomaly escalation"<<endl;
    divider();

    cout<<"\n  inject anomaly readings multi zone"<<endl;
    sub();
    arr.injectReading(5, 50.0, 75.0, 30.0); //fire risk
    arr.injectReading(7, 35.0, 20.0, 60.0); //human activity
    arr.setHumidity(7, 15.0);                  //dry condition
    arr.injectReading(9, 47.0, 55.0, 25.0); //wildlife spike

    cout<<"\n  store anomaly events"<<endl;
    sub();
    ll.storeEvent(5, 50.0);
    ll.storeEvent(7, 35.0);
    ll.storeEvent(9, 47.0);
    ll.traverseForward();

    cout<<"\n  filter validate readings"<<endl;
    sub();
    arr.validateAndFilter();
    arr.displayZoneConditions();

    cout<<"\n  compute risk zones 5 7 9"<<endl;
    sub();
    tree.computeRiskScore(5, arr);
    tree.computeRiskScore(7, arr);
    tree.computeRiskScore(9, arr);

    cout<<"\n  multi factor queue tasks"<<endl;
    sub();
    q.addMultiFactorTask(5, 50.0, 75.0);
    q.addMultiFactorTask(7, 35.0, 20.0);
    q.addMultiFactorTask(9, 47.0, 55.0);

    cout<<"\n  zone decisions"<<endl;
    sub();
    tree.zoneLevelDecision(5);
    tree.zoneLevelDecision(7);
    tree.zoneLevelDecision(9);

    cout<<"\n  dfs from zone 5"<<endl;
    sub();
    graph.dfsTraversal(5);

    cout<<"\n  bfs from zone 7"<<endl;
    sub();
    graph.bfsTraversal(7);

    cout<<"\n  index anomaly zones in hash"<<endl;
    sub();
    hash.insertData(5, 50.0, 75.0);
    hash.insertData(7, 35.0, 20.0);
    hash.insertData(9, 47.0, 55.0);
    hash.viewIndexTable();

    cout<<"\n  regional escalation check"<<endl;
    sub();
    tree.regionalDecision();

    cout<<"\n  process all tasks"<<endl;
    sub();
    q.processTasks();

    cout<<"\n  circular monitoring all zones"<<endl;
    sub();
    ll.circularMonitoring();

    divider();
    cout<<"  "<<endl;
    divider();
}

void runScenario4(ArrayLayer& arr, LinkedListLayer& ll, QueueLayer& q,
                  TreeLayer& tree, GraphLayer& graph, HashLayer& hash) {
    divider();
    cout<<"  scenario 4: system overload and load redistribution"<<endl;
    divider();

    cout<<"\n  flood all queues simulate overload"<<endl;
    sub();
    for(int z=1; z<=10; z++) {
        arr.injectReading(z, 25.0+z, (float)(z*3), 10.0);
        q.addRoutineTask(z);
    }
    for(int z=1; z<=5; z++) {
        q.addSurveillanceTask(z);
        q.addMultiFactorTask(z, 30.0+z, (float)(z*5));
    }

    cout<<"\n  check queue load before fix"<<endl;
    sub();
    cout<<"  total pending : "<<q.getTotalPending()<<endl;
    cout<<"  emergency     : "<<q.getEmergencyCount()<<endl;

    cout<<"\n  critical readings during overload"<<endl;
    sub();
    arr.injectReading(3, 55.0, 85.0, 35.0);
    arr.injectReading(8, 49.0, 71.0, 28.0);
    q.triggerEmergency(3);
    q.triggerEmergency(8);

    cout<<"\n  save state snapshot"<<endl;
    sub();
    ll.storeEvent(3, 55.0);
    ll.storeEvent(8, 49.0);
    ll.restoreLastStable();

    cout<<"\n  pause routine tasks"<<endl;
    sub();
    q.pauseResumeTasks();

    cout<<"\n  drain emergency queue first"<<endl;
    sub();
    q.priorityFireResponse();

    cout<<"\n  resume and process remaining"<<endl;
    sub();
    q.pauseResumeTasks();
    q.processTasks();

    cout<<"\n  cache hot zones for fast access"<<endl;
    sub();
    hash.insertData(3, 55.0, 85.0);
    hash.insertData(8, 49.0, 71.0);
    hash.updateCache(3);
    hash.updateCache(8);
    hash.retrieveData(3);
    hash.retrieveData(8);

    cout<<"\n  risk assessment critical zones"<<endl;
    sub();
    tree.computeRiskScore(3, arr);
    tree.computeRiskScore(8, arr);
    tree.zoneLevelDecision(3);
    tree.zoneLevelDecision(8);

    cout<<"\n  block overloaded routes"<<endl;
    sub();
    graph.updateBlockedRoutes(3);
    graph.computeSafePath(1, 10);

    cout<<"\n  display grid under load"<<endl;
    sub();
    arr.display2DMatrix();

    cout<<"\n  global decision after redistribution"<<endl;
    sub();
    tree.regionalDecision();
    tree.globalEmergencyDecision();
    tree.executeFinalAction();

    cout<<"\n  reopen blocked routes"<<endl;
    sub();
    graph.updateBlockedRoutes(3);

    divider();
    cout<<"  "<<endl;
    divider();
}

void runScenario5(ArrayLayer& arr, LinkedListLayer& ll, QueueLayer& q,
                  TreeLayer& tree, GraphLayer& graph, HashLayer& hash) {
    divider();
    cout<<"  scenario 5: global multi zone emergency sync"<<endl;
    divider();

    cout<<"\n  inject emergency data all zones"<<endl;
    sub();
    float temps[] = {55.0,48.0,60.0,46.0,52.0,
                     50.0,47.0,53.0,49.0,58.0};
    float smokes[] = {80.0,65.0,90.0,60.0,75.0,
                      70.0,62.0,78.0,68.0,85.0};
    for(int z=1; z<=10; z++)
        arr.injectReading(z, temps[z-1], smokes[z-1], 20.0+z);

    cout<<"\n  validate all readings"<<endl;
    sub();
    arr.validateAndFilter();
    arr.compareWithBaseline();

    cout<<"\n  store all emergency events"<<endl;
    sub();
    for(int z=1; z<=10; z++)
        ll.storeEvent(z, temps[z-1]);
    ll.traverseForward();

    cout<<"\n  queue emergency all zones"<<endl;
    sub();
    for(int z=1; z<=10; z++)
        q.addEmergencyTask(z);
    cout<<"  emergency queued : "<<q.getEmergencyCount()<<endl;

    cout<<"\n  compute risk all 10 zones"<<endl;
    sub();
    for(int z=1; z<=10; z++)
        tree.computeRiskScore(z, arr);

    cout<<"\n  zone decisions all zones"<<endl;
    sub();
    for(int z=1; z<=10; z++)
        tree.zoneLevelDecision(z);

    cout<<"\n  bfs fire spread from zone 3"<<endl;
    sub();
    graph.setFireLevel(3, 1.0);
    graph.bfsFireSpread(3);

    cout<<"\n  dfs deep analysis zone 1"<<endl;
    sub();
    graph.dfsTraversal(1);

    cout<<"\n  block high fire zones"<<endl;
    sub();
    graph.updateBlockedRoutes(3);
    graph.updateBlockedRoutes(10);
    graph.computeSafePath(1, 9);

    cout<<"\n  index all zones in hash"<<endl;
    sub();
    for(int z=1; z<=10; z++)
        hash.insertData(z, temps[z-1], smokes[z-1]);
    hash.viewIndexTable();
    hash.handleCollisions();

    cout<<"\n  regional decision"<<endl;
    sub();
    tree.regionalDecision();

    cout<<"\n  global emergency decision"<<endl;
    sub();
    tree.globalEmergencyDecision();

    cout<<"\n  process all emergency tasks"<<endl;
    sub();
    q.priorityFireResponse();

    cout<<"\n  display full forest grid"<<endl;
    sub();
    arr.display2DMatrix();
    arr.displayZoneConditions();

    cout<<"\n  circular monitoring all zones"<<endl;
    sub();
    ll.circularMonitoring();

    cout<<"\n  execute final action"<<endl;
    sub();
    tree.executeFinalAction();

    cout<<"\n  restore blocked routes"<<endl;
    sub();
    graph.updateBlockedRoutes(3);
    graph.updateBlockedRoutes(10);

    divider();
    cout<<"  "<<endl;
    divider();
}