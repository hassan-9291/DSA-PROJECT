#include "scenarios.h"
#include <iostream>
using namespace std;

static void divider() {
    cout << "  ============================================================\n";
}

static void subDivider() {
    cout << "  ------------------------------------------------------------\n";
}

// ============================================================
// SCENARIO 1: Cascading Fire and Resource Conflict Resolution
// ============================================================
void runScenario1(ArrayLayer& arr, LinkedListLayer& ll, QueueLayer& q,
                  TreeLayer& tree, GraphLayer& graph, HashLayer& hash) {
    divider();
    cout << "  SCENARIO 1: Cascading Fire & Resource Conflict Resolution\n";
    divider();

    // Step 1: Inject rising sensor readings into Zone 3 simulating a fire starting
    cout << "\n  [STEP 1] Injecting fire sensor data into Zone 3\n";
    subDivider();
    arr.injectReading(3, 28.0f, 10.0f, 15.0f);
    arr.injectReading(3, 38.0f, 40.0f, 20.0f);
    arr.injectReading(3, 52.0f, 80.0f, 25.0f);  // crosses fire threshold
    arr.compareWithBaseline();

    // Step 2: Store fire events in linked list L1 raw stream
    cout << "\n  [STEP 2] Storing fire events in event memory (L1, L2, L3)\n";
    subDivider();
    ll.storeEvent(3, 28.0f);
    ll.storeEvent(3, 38.0f);
    ll.storeEvent(3, 52.0f);   // this triggers anomaly -> L3 and L9 emergency loop
    ll.traverseForward();

    // Step 3: Fire spreads to Zone 4 and Zone 6 - inject readings
    cout << "\n  [STEP 3] Fire spreading to Zone 4 and Zone 6\n";
    subDivider();
    arr.injectReading(4, 48.0f, 65.0f, 18.0f);
    arr.injectReading(6, 46.0f, 72.0f, 22.0f);
    ll.storeEvent(4, 48.0f);
    ll.storeEvent(6, 46.0f);

    // Step 4: Validate sensor stream and filter noise
    cout << "\n  [STEP 4] Validating sensor stream\n";
    subDivider();
    arr.validateAndFilter();

    // Step 5: Queue emergency tasks for Zone 3, 4, 6
    cout << "\n  [STEP 5] Queuing emergency tasks\n";
    subDivider();
    q.triggerEmergency(3);
    q.addEmergencyTask(4);
    q.addEmergencyTask(6);
    q.addMultiFactorTask(3, 52.0f, 80.0f);

    // Step 6: Tree computes risk scores and makes zone decisions
    cout << "\n  [STEP 6] Computing risk scores and zone decisions\n";
    subDivider();
    tree.computeRiskScore(3, arr);
    tree.computeRiskScore(4, arr);
    tree.computeRiskScore(6, arr);
    tree.zoneLevelDecision(3);
    tree.zoneLevelDecision(4);
    tree.zoneLevelDecision(6);

    // Step 7: BFS fire spread simulation from Zone 3
    cout << "\n  [STEP 7] Simulating fire spread via BFS from Zone 3\n";
    subDivider();
    graph.setFireLevel(3, 1.0f);
    graph.bfsFireSpread(3);

    // Step 8: Compute safe evacuation path away from fire
    cout << "\n  [STEP 8] Computing safe path from Zone 3 to Zone 10\n";
    subDivider();
    graph.computeSafePath(3, 10);

    // Step 9: Store fire data in hash table for fast retrieval
    cout << "\n  [STEP 9] Indexing fire zone data in hash table\n";
    subDivider();
    hash.insertData(3, 52.0f, 80.0f);
    hash.insertData(4, 48.0f, 65.0f);
    hash.insertData(6, 46.0f, 72.0f);
    hash.retrieveData(3);

    // Step 10: Allocate resources and process emergency queue
    cout << "\n  [STEP 10] Allocating resources and processing emergency queue\n";
    subDivider();
    tree.allocateResources();
    q.priorityFireResponse();

    // Step 11: Regional and global decision
    cout << "\n  [STEP 11] Regional and global decision\n";
    subDivider();
    tree.regionalDecision();
    tree.globalEmergencyDecision();
    tree.executeFinalAction();

    divider();
    cout << "  [SCENARIO 1 COMPLETE]\n";
    divider();
}

// ============================================================
// SCENARIO 2: Sensor Failure and System Reconstruction
// ============================================================
void runScenario2(ArrayLayer& arr, LinkedListLayer& ll, QueueLayer& q,
                  TreeLayer& tree, GraphLayer& graph, HashLayer& hash) {
    divider();
    cout << "  SCENARIO 2: Sensor Failure & System Reconstruction\n";
    divider();

    // Step 1: Inject corrupt and out-of-range readings from Zone 2
    cout << "\n  [STEP 1] Injecting corrupt sensor data from Zone 2\n";
    subDivider();
    arr.injectReading(2, 26.0f,  5.0f, 10.0f);   // valid baseline
    arr.injectReading(2, 150.0f, 5.0f, 10.0f);   // out of range - rejected
    arr.injectReading(2, -20.0f, 5.0f, 10.0f);   // out of range - rejected
    arr.injectReading(2, 999.0f, 5.0f, 10.0f);   // out of range - rejected

    // Step 2: Validate stream - show rejections
    cout << "\n  [STEP 2] Validating and filtering corrupt readings\n";
    subDivider();
    arr.validateAndFilter();

    // Step 3: Store last known good reading in linked list
    cout << "\n  [STEP 3] Storing last good event in event memory\n";
    subDivider();
    ll.storeEvent(2, 26.0f);
    ll.traverseForward();

    // Step 4: Restore last stable state from doubly linked list L5
    cout << "\n  [STEP 4] Restoring last stable state from L5\n";
    subDivider();
    ll.restoreLastStable();

    // Step 5: Use spatial interpolation to estimate missing Zone 2 values
    cout << "\n  [STEP 5] Estimating missing Zone 2 values via spatial interpolation\n";
    subDivider();
    arr.storeDynamic();
    arr.display2DMatrix();

    // Step 6: Correct the event in doubly linked list and propagate
    cout << "\n  [STEP 6] Correcting event chain with reconstructed value\n";
    subDivider();
    ll.correctEvent(1, 26.5f);   // correct timestamp 1 with estimated value
    ll.traverseBackward();

    // Step 7: Add reconstruction task to queue
    cout << "\n  [STEP 7] Queuing reconstruction surveillance task\n";
    subDivider();
    q.addSurveillanceTask(2);
    q.addRoutineTask(2);
    q.processTasks();

    // Step 8: Recompute risk for Zone 2 with reconstructed data
    cout << "\n  [STEP 8] Recomputing risk score for Zone 2\n";
    subDivider();
    tree.computeRiskScore(2, arr);
    tree.zoneLevelDecision(2);

    // Step 9: Update hash table with reconstructed value
    cout << "\n  [STEP 9] Updating hash table with reconstructed Zone 2 data\n";
    subDivider();
    hash.insertData(2, 26.5f, 5.0f);
    hash.retrieveData(2);
    hash.updateCache(2);

    // Step 10: Run circular monitoring to confirm stability
    cout << "\n  [STEP 10] Running circular stability monitoring\n";
    subDivider();
    ll.circularMonitoring();

    divider();
    cout << "  [SCENARIO 2 COMPLETE]\n";
    divider();
}

// ============================================================
// SCENARIO 3: Multi-Factor Anomaly Escalation
// ============================================================
void runScenario3(ArrayLayer& arr, LinkedListLayer& ll, QueueLayer& q,
                  TreeLayer& tree, GraphLayer& graph, HashLayer& hash) {
    divider();
    cout << "  SCENARIO 3: Multi-Factor Anomaly Escalation\n";
    divider();

    // Step 1: Inject simultaneous anomalies across different zones
    cout << "\n  [STEP 1] Injecting multi-zone anomaly readings\n";
    subDivider();
    // Zone 5: fire risk
    arr.injectReading(5, 50.0f, 75.0f, 30.0f);
    // Zone 7: human activity (dry + high wind)
    arr.injectReading(7, 35.0f, 20.0f, 60.0f);
    arr.setHumidity(7, 15.0f);   // dry condition
    // Zone 9: wildlife movement pattern (temperature spike)
    arr.injectReading(9, 47.0f, 55.0f, 25.0f);

    // Step 2: Store all anomaly events in linked lists
    cout << "\n  [STEP 2] Storing anomaly events in event memory\n";
    subDivider();
    ll.storeEvent(5, 50.0f);   // triggers L3 anomaly and L9 emergency
    ll.storeEvent(7, 35.0f);
    ll.storeEvent(9, 47.0f);
    ll.traverseForward();

    // Step 3: Validate stream to separate noise from real anomalies
    cout << "\n  [STEP 3] Filtering and validating all anomaly readings\n";
    subDivider();
    arr.validateAndFilter();
    arr.displayZoneConditions();

    // Step 4: Compute risk scores for all affected zones
    cout << "\n  [STEP 4] Computing risk scores for zones 5, 7, 9\n";
    subDivider();
    tree.computeRiskScore(5, arr);
    tree.computeRiskScore(7, arr);
    tree.computeRiskScore(9, arr);

    // Step 5: Multi-factor queue tasks combining readings from each zone
    cout << "\n  [STEP 5] Adding multi-factor decision tasks\n";
    subDivider();
    q.addMultiFactorTask(5, 50.0f, 75.0f);
    q.addMultiFactorTask(7, 35.0f, 20.0f);
    q.addMultiFactorTask(9, 47.0f, 55.0f);

    // Step 6: Zone-level decisions for each anomaly zone
    cout << "\n  [STEP 6] Zone-level decisions\n";
    subDivider();
    tree.zoneLevelDecision(5);
    tree.zoneLevelDecision(7);
    tree.zoneLevelDecision(9);

    // Step 7: DFS to trace potential spread paths from Zone 5
    cout << "\n  [STEP 7] DFS traversal to trace spread paths from Zone 5\n";
    subDivider();
    graph.dfsTraversal(5);

    // Step 8: BFS to check neighbouring zones of Zone 7
    cout << "\n  [STEP 8] BFS traversal from Zone 7\n";
    subDivider();
    graph.bfsTraversal(7);

    // Step 9: Store all anomaly zone data in hash for fast access
    cout << "\n  [STEP 9] Indexing anomaly zones in hash table\n";
    subDivider();
    hash.insertData(5, 50.0f, 75.0f);
    hash.insertData(7, 35.0f, 20.0f);
    hash.insertData(9, 47.0f, 55.0f);
    hash.viewIndexTable();

    // Step 10: Regional decision - check if escalation needed
    cout << "\n  [STEP 10] Regional escalation check\n";
    subDivider();
    tree.regionalDecision();

    // Step 11: Process all queued tasks
    cout << "\n  [STEP 11] Processing all multi-factor tasks\n";
    subDivider();
    q.processTasks();

    // Step 12: Circular monitoring across all zones
    cout << "\n  [STEP 12] Running circular system-wide monitoring\n";
    subDivider();
    ll.circularMonitoring();

    divider();
    cout << "  [SCENARIO 3 COMPLETE]\n";
    divider();
}

// ============================================================
// SCENARIO 4: System Overload and Load Redistribution
// ============================================================
void runScenario4(ArrayLayer& arr, LinkedListLayer& ll, QueueLayer& q,
                  TreeLayer& tree, GraphLayer& graph, HashLayer& hash) {
    divider();
    cout << "  SCENARIO 4: System Overload & Load Redistribution\n";
    divider();

    // Step 1: Flood all queues with tasks to simulate overload
    cout << "\n  [STEP 1] Flooding system with simultaneous sensor updates\n";
    subDivider();
    for (int z = 1; z <= 10; z++) {
        arr.injectReading(z, 25.0f + z, (float)(z * 3), 10.0f);
        q.addRoutineTask(z);
    }
    for (int z = 1; z <= 5; z++) {
        q.addSurveillanceTask(z);
        q.addMultiFactorTask(z, 30.0f + z, (float)(z * 5));
    }

    // Step 2: Show queue load before redistribution
    cout << "\n  [STEP 2] Checking queue load before redistribution\n";
    subDivider();
    cout << "  Total pending tasks: " << q.getTotalPending() << "\n";
    cout << "  Emergency tasks   : " << q.getEmergencyCount() << "\n";

    // Step 3: Inject some critical readings to add emergency tasks
    cout << "\n  [STEP 3] Critical readings arriving during overload\n";
    subDivider();
    arr.injectReading(3, 55.0f, 85.0f, 35.0f);
    arr.injectReading(8, 49.0f, 71.0f, 28.0f);
    q.triggerEmergency(3);
    q.triggerEmergency(8);

    // Step 4: Store overload state snapshot in linked list
    cout << "\n  [STEP 4] Saving system state snapshot in event memory\n";
    subDivider();
    ll.storeEvent(3, 55.0f);
    ll.storeEvent(8, 49.0f);
    ll.restoreLastStable();

    // Step 5: Pause routine tasks - emergency takes over
    cout << "\n  [STEP 5] Pausing routine tasks during overload\n";
    subDivider();
    q.pauseResumeTasks();

    // Step 6: Process emergency tasks first
    cout << "\n  [STEP 6] Processing emergency queue first\n";
    subDivider();
    q.priorityFireResponse();

    // Step 7: Resume and process remaining tasks
    cout << "\n  [STEP 7] Resuming and processing remaining tasks\n";
    subDivider();
    q.pauseResumeTasks();
    q.processTasks();

    // Step 8: Hash table - cache frequently needed data for fast access
    cout << "\n  [STEP 8] Caching high-priority zone data for fast retrieval\n";
    subDivider();
    hash.insertData(3, 55.0f, 85.0f);
    hash.insertData(8, 49.0f, 71.0f);
    hash.updateCache(3);
    hash.updateCache(8);
    hash.retrieveData(3);
    hash.retrieveData(8);

    // Step 9: Tree risk scoring for overloaded zones
    cout << "\n  [STEP 9] Risk assessment for critical zones\n";
    subDivider();
    tree.computeRiskScore(3, arr);
    tree.computeRiskScore(8, arr);
    tree.zoneLevelDecision(3);
    tree.zoneLevelDecision(8);

    // Step 10: Block overloaded graph routes
    cout << "\n  [STEP 10] Blocking overloaded routing paths\n";
    subDivider();
    graph.updateBlockedRoutes(3);
    graph.computeSafePath(1, 10);

    // Step 11: Display 2D grid showing load state
    cout << "\n  [STEP 11] Displaying forest grid under load\n";
    subDivider();
    arr.display2DMatrix();

    // Step 12: Global decision after redistribution
    cout << "\n  [STEP 12] Global decision after load redistribution\n";
    subDivider();
    tree.regionalDecision();
    tree.globalEmergencyDecision();
    tree.executeFinalAction();

    // Step 13: Unblock routes once load is reduced
    cout << "\n  [STEP 13] Re-opening blocked routes\n";
    subDivider();
    graph.updateBlockedRoutes(3);

    divider();
    cout << "  [SCENARIO 4 COMPLETE]\n";
    divider();
}

// ============================================================
// SCENARIO 5: Global Multi-Zone Emergency Synchronization
// ============================================================
void runScenario5(ArrayLayer& arr, LinkedListLayer& ll, QueueLayer& q,
                  TreeLayer& tree, GraphLayer& graph, HashLayer& hash) {
    divider();
    cout << "  SCENARIO 5: Global Multi-Zone Emergency Synchronization\n";
    divider();

    // Step 1: Inject simultaneous emergency readings across all zones
    cout << "\n  [STEP 1] Injecting simultaneous emergency data across all zones\n";
    subDivider();
    float temps[] = {55.0f, 48.0f, 60.0f, 46.0f, 52.0f,
                     50.0f, 47.0f, 53.0f, 49.0f, 58.0f};
    float smokes[] = {80.0f, 65.0f, 90.0f, 60.0f, 75.0f,
                      70.0f, 62.0f, 78.0f, 68.0f, 85.0f};

    for (int z = 1; z <= 10; z++)
        arr.injectReading(z, temps[z-1], smokes[z-1], 20.0f + z);

    // Step 2: Validate all readings
    cout << "\n  [STEP 2] Validating all zone readings\n";
    subDivider();
    arr.validateAndFilter();
    arr.compareWithBaseline();

    // Step 3: Store all emergency events in linked list
    cout << "\n  [STEP 3] Storing all emergency events in event memory\n";
    subDivider();
    for (int z = 1; z <= 10; z++)
        ll.storeEvent(z, temps[z-1]);

    ll.traverseForward();

    // Step 4: Trigger emergency queue for all zones
    cout << "\n  [STEP 4] Triggering emergency tasks for all zones\n";
    subDivider();
    for (int z = 1; z <= 10; z++)
        q.addEmergencyTask(z);

    cout << "  Emergency tasks queued: " << q.getEmergencyCount() << "\n";

    // Step 5: Compute risk scores for all zones
    cout << "\n  [STEP 5] Computing risk scores for all 10 zones\n";
    subDivider();
    for (int z = 1; z <= 10; z++)
        tree.computeRiskScore(z, arr);

    // Step 6: Zone-level decisions for all zones
    cout << "\n  [STEP 6] Zone-level decisions across all zones\n";
    subDivider();
    for (int z = 1; z <= 10; z++)
        tree.zoneLevelDecision(z);

    // Step 7: BFS fire spread from the highest risk origin (Zone 3)
    cout << "\n  [STEP 7] BFS fire spread from Zone 3 (highest reading)\n";
    subDivider();
    graph.setFireLevel(3, 1.0f);
    graph.bfsFireSpread(3);

    // Step 8: DFS deep analysis from Zone 1
    cout << "\n  [STEP 8] DFS deep path analysis from Zone 1\n";
    subDivider();
    graph.dfsTraversal(1);

    // Step 9: Block highest fire zones from routing
    cout << "\n  [STEP 9] Blocking highest fire zones from routing\n";
    subDivider();
    graph.updateBlockedRoutes(3);
    graph.updateBlockedRoutes(10);
    graph.computeSafePath(1, 9);

    // Step 10: Index all zone data in hash table
    cout << "\n  [STEP 10] Indexing all zone data in hash table\n";
    subDivider();
    for (int z = 1; z <= 10; z++)
        hash.insertData(z, temps[z-1], smokes[z-1]);
    hash.viewIndexTable();
    hash.handleCollisions();

    // Step 11: Regional decision
    cout << "\n  [STEP 11] Regional decision processing\n";
    subDivider();
    tree.regionalDecision();

    // Step 12: Global emergency decision
    cout << "\n  [STEP 12] Global emergency decision\n";
    subDivider();
    tree.globalEmergencyDecision();

    // Step 13: Process all emergency tasks
    cout << "\n  [STEP 13] Processing all emergency tasks\n";
    subDivider();
    q.priorityFireResponse();

    // Step 14: Display full forest grid state
    cout << "\n  [STEP 14] Full forest grid under global emergency\n";
    subDivider();
    arr.display2DMatrix();
    arr.displayZoneConditions();

    // Step 15: Circular monitoring confirms global state
    cout << "\n  [STEP 15] Circular monitoring across all zones\n";
    subDivider();
    ll.circularMonitoring();

    // Step 16: Execute final global action
    cout << "\n  [STEP 16] Executing final global action\n";
    subDivider();
    tree.executeFinalAction();

    // Step 17: Restore blocked routes after response
    cout << "\n  [STEP 17] Restoring blocked routes post-response\n";
    subDivider();
    graph.updateBlockedRoutes(3);
    graph.updateBlockedRoutes(10);

    divider();
    cout << "  [SCENARIO 5 COMPLETE]\n";
    divider();
}