#include <iostream>
#include "arrays.h"
#include "linked_list.h"
#include "queue.h"
#include "tree.h"
#include "graph.h"
#include "hashs.h"
#include "monitoring.h"
#include "scenarios.h"

using namespace std;

void clearScreen() {
    cout << "\n\n";
}

void pause() {
    cout << "\n  Press Enter to return to menu...";
    int fake; 
    cin>>fake; 
}

void divider() {
    cout << "  ============================================================\n";
}

int readInt(const string& prompt) {
    int val;

    while (true) {
        cout << prompt;

        if (cin >> val) {
            cin.ignore(10000, '\n');
            return val;
        }

        cin.clear();
        cin.ignore(10000, '\n');

        cout << "  [!] Invalid input. Please enter a number.\n";
    }
}

float readFloat(const string& prompt) {
    float val;

    while (true) {
        cout << prompt;

        if (cin >> val) {
            cin.ignore(10000, '\n');
            return val;
        }

        cin.clear();
        cin.ignore(10000, '\n');

        cout << "  [!] Invalid input. Please enter a number.\n";
    }
}

ArrayLayer arrayLayer;
LinkedListLayer linkedListLayer;
QueueLayer queueLayer;
TreeLayer treeLayer;
GraphLayer graphLayer;
HashLayer hashLayer;
MonitorLayer monitorLayer;

void menuEnvironmentalData() {
    int choice = -1;

    while (choice != 0) {
        clearScreen();

        divider();
        cout << "  IFAMDS >> 1. Input Environmental Data\n";
        divider();

        cout << "  1. Add Sensor Reading (Temperature, Smoke, Wind)\n";
        cout << "  2. Store Data in Dynamic Array\n";
        cout << "  3. Compare with Static Baseline\n";
        cout << "  4. Validate and Filter Noise\n";
        cout << "  0. Back to Main Menu\n";

        divider();

        choice = readInt("  Enter choice: ");

        switch (choice) {
            case 1: {
                int zone = readInt("  Enter Zone ID (1-10): ");
                float temp = readFloat("  Enter Temperature (°C): ");
                float smoke = readFloat("  Enter Smoke Level (0-100): ");
                float wind = readFloat("  Enter Wind Speed (km/h): ");

                arrayLayer.addSensorReading(zone, temp, smoke, wind);

                pause();
                break;
            }

            case 2:
                arrayLayer.storeDynamic();
                pause();
                break;

            case 3:
                arrayLayer.compareWithBaseline();
                pause();
                break;

            case 4:
                arrayLayer.validateAndFilter();
                pause();
                break;

            case 0:
                break;

            default:
                cout << "  [!] Invalid option.\n";
                pause();
        }
    }
}

void menuForestGrid() {
    int choice = -1;

    while (choice != 0) {
        clearScreen();

        divider();
        cout << "  IFAMDS >> 2. View Forest Grid Status\n";
        divider();

        cout << "  1. Display 1D Time Series Data\n";
        cout << "  2. Display 2D Forest Zone Matrix\n";
        cout << "  3. View Zone-wise Conditions\n";
        cout << "  0. Back to Main Menu\n";

        divider();

        choice = readInt("  Enter choice: ");

        switch (choice) {
            case 1:
                arrayLayer.display1DTimeSeries();
                pause();
                break;

            case 2:
                arrayLayer.display2DMatrix();
                pause();
                break;

            case 3:
                arrayLayer.displayZoneConditions();
                pause();
                break;

            case 0:
                break;

            default:
                cout << "  [!] Invalid option.\n";
                pause();
        }
    }
}

void menuEventMemory() {
    int choice = -1;

    while (choice != 0) {
        clearScreen();

        divider();
        cout << "  IFAMDS >> 3. Event Memory System\n";
        divider();

        cout << "  1. Store Event (Linked List)\n";
        cout << "  2. Traverse Event History Forward\n";
        cout << "  3. Traverse Event History Backward\n";
        cout << "  4. Circular Event Monitoring\n";
        cout << "  5. Restore Last Stable State\n";
        cout << "  0. Back to Main Menu\n";

        divider();

        choice = readInt("  Enter choice: ");

        switch (choice) {
            case 1: {
                int zone = readInt("  Enter Zone ID: ");
                float val = readFloat("  Enter Sensor Value: ");

                linkedListLayer.storeEvent(zone, val);

                pause();
                break;
            }

            case 2:
                linkedListLayer.traverseForward();
                pause();
                break;

            case 3:
                linkedListLayer.traverseBackward();
                pause();
                break;

            case 4:
                linkedListLayer.circularMonitoring();
                pause();
                break;

            case 5:
                linkedListLayer.restoreLastStable();
                pause();
                break;

            case 0:
                break;

            default:
                cout << "  [!] Invalid option.\n";
                pause();
        }
    }
}

void menuFireControl() {
    int choice = -1;

    while (choice != 0) {
        clearScreen();

        divider();
        cout << "  IFAMDS >> 4. Fire Detection and Control\n";
        divider();

        cout << "  1. Detect Fire Risk (Threshold Check)\n";
        cout << "  2. Trigger Emergency Alert\n";
        cout << "  3. Priority-Based Fire Response\n";
        cout << "  4. Simulate Fire Spread (Graph BFS)\n";
        cout << "  5. Allocate Firefighting Resources\n";
        cout << "  0. Back to Main Menu\n";

        divider();

        choice = readInt("  Enter choice: ");

        switch (choice) {
            case 1: {
                int zone = readInt("  Enter Zone ID to check: ");

                treeLayer.detectFireRisk(zone, arrayLayer);

                pause();
                break;
            }

            case 2: {
                int zone = readInt("  Enter Zone ID for emergency: ");

                queueLayer.triggerEmergency(zone);

                pause();
                break;
            }

            case 3:
                queueLayer.priorityFireResponse();
                pause();
                break;

            case 4: {
                int startZone = readInt("  Enter starting Zone ID for fire spread: ");

                graphLayer.bfsFireSpread(startZone);

                pause();
                break;
            }

            case 5:
                treeLayer.allocateResources();
                pause();
                break;

            case 0:
                break;

            default:
                cout << "  [!] Invalid option.\n";
                pause();
        }
    }
}

void menuTaskScheduling() {
    int choice = -1;

    while (choice != 0) {
        clearScreen();

        divider();
        cout << "  IFAMDS >> 5. Task Scheduling System\n";
        divider();

        cout << "  1. Add Routine Task (Queue)\n";
        cout << "  2. Add Surveillance Task\n";
        cout << "  3. Add Emergency Task (Priority Queue)\n";
        cout << "  4. Process Tasks (FIFO / Priority)\n";
        cout << "  5. Pause and Resume Tasks\n";
        cout << "  0. Back to Main Menu\n";

        divider();

        choice = readInt("  Enter choice: ");

        switch (choice) {
            case 1: {
                int zone = readInt("  Enter Zone ID for routine task: ");

                queueLayer.addRoutineTask(zone);

                pause();
                break;
            }

            case 2: {
                int zone = readInt("  Enter Zone ID for surveillance task: ");

                queueLayer.addSurveillanceTask(zone);

                pause();
                break;
            }

            case 3: {
                int zone = readInt("  Enter Zone ID for emergency task: ");

                queueLayer.addEmergencyTask(zone);

                pause();
                break;
            }

            case 4:
                queueLayer.processTasks();
                pause();
                break;

            case 5:
                queueLayer.pauseResumeTasks();
                pause();
                break;

            case 0:
                break;

            default:
                cout << "  [!] Invalid option.\n";
                pause();
        }
    }
}

void menuDecisionSystem() {
    int choice = -1;

    while (choice != 0) {
        clearScreen();

        divider();
        cout << "  IFAMDS >> 6. Decision System\n";
        divider();

        cout << "  1. Compute Risk Score\n";
        cout << "  2. Zone-Level Decision Tree\n";
        cout << "  3. Regional Decision Processing\n";
        cout << "  4. Global Emergency Decision\n";
        cout << "  5. Execute Final Action\n";
        cout << "  0. Back to Main Menu\n";

        divider();

        choice = readInt("  Enter choice: ");

        switch (choice) {
            case 1: {
                int zone = readInt("  Enter Zone ID: ");

                treeLayer.computeRiskScore(zone, arrayLayer);

                pause();
                break;
            }

            case 2: {
                int zone = readInt("  Enter Zone ID: ");

                treeLayer.zoneLevelDecision(zone);

                pause();
                break;
            }

            case 3:
                treeLayer.regionalDecision();
                pause();
                break;

            case 4:
                treeLayer.globalEmergencyDecision();
                pause();
                break;

            case 5:
                treeLayer.executeFinalAction();
                pause();
                break;

            case 0:
                break;

            default:
                cout << "  [!] Invalid option.\n";
                pause();
        }
    }
}

void menuSpatialRouting() {
    int choice = -1;

    while (choice != 0) {
        clearScreen();

        divider();
        cout << "  IFAMDS >> 7. Spatial Routing System\n";
        divider();

        cout << "  1. Load Graph (Adjacency List)\n";
        cout << "  2. Load Graph (Adjacency Matrix)\n";
        cout << "  3. BFS Traversal (Fire Spread)\n";
        cout << "  4. DFS Traversal (Deep Analysis)\n";
        cout << "  5. Compute Safe Path\n";
        cout << "  6. Update Blocked Routes\n";
        cout << "  0. Back to Main Menu\n";

        divider();

        choice = readInt("  Enter choice: ");

        switch (choice) {
            case 1:
                graphLayer.loadAdjacencyList();
                pause();
                break;

            case 2:
                graphLayer.loadAdjacencyMatrix();
                pause();
                break;

            case 3: {
                int start = readInt("  Enter start Zone ID: ");

                graphLayer.bfsTraversal(start);

                pause();
                break;
            }

            case 4: {
                int start = readInt("  Enter start Zone ID: ");

                graphLayer.dfsTraversal(start);

                pause();
                break;
            }

            case 5: {
                int src = readInt("  Enter source Zone ID: ");
                int dst = readInt("  Enter destination Zone ID: ");

                graphLayer.computeSafePath(src, dst);

                pause();
                break;
            }

            case 6: {
                int zone = readInt("  Enter Zone ID to block: ");

                graphLayer.updateBlockedRoutes(zone);

                pause();
                break;
            }

            case 0:
                break;

            default:
                cout << "  [!] Invalid option.\n";
                pause();
        }
    }
}

void menuHashAccess() {
    int choice = -1;

    while (choice != 0) {
        clearScreen();

        divider();
        cout << "  IFAMDS >> 8. Hash-Based Fast Access System\n";
        divider();

        cout << "  1. Insert Data (Hash Table)\n";
        cout << "  2. Retrieve Data (O(1) Access)\n";
        cout << "  3. Handle Collisions\n";
        cout << "  4. Update Cache\n";
        cout << "  5. View Index Table\n";
        cout << "  0. Back to Main Menu\n";

        divider();

        choice = readInt("  Enter choice: ");

        switch (choice) {
            case 1: {
                int zone = readInt("  Enter Zone ID (key): ");
                float temp = readFloat("  Enter Temperature: ");
                float smoke = readFloat("  Enter Smoke Level: ");

                hashLayer.insertData(zone, temp, smoke);

                pause();
                break;
            }

            case 2: {
                int zone = readInt("  Enter Zone ID to retrieve: ");

                hashLayer.retrieveData(zone);

                pause();
                break;
            }

            case 3:
                hashLayer.handleCollisions();
                pause();
                break;

            case 4: {
                int zone = readInt("  Enter Zone ID to cache: ");

                hashLayer.updateCache(zone);

                pause();
                break;
            }

            case 5:
                hashLayer.viewIndexTable();
                pause();
                break;

            case 0:
                break;

            default:
                cout << "  [!] Invalid option.\n";
                pause();
        }
    }
}

void menuSystemMonitoring() {
    int choice = -1;

    while (choice != 0) {
        clearScreen();

        divider();
        cout << "  IFAMDS >> 9. System Monitoring\n";
        divider();

        cout << "  1. Monitor System Load\n";
        cout << "  2. Track Execution Time\n";
        cout << "  3. Detect Bottlenecks\n";
        cout << "  4. Optimize Performance\n";
        cout << "  5. View System Health\n";
        cout << "  0. Back to Main Menu\n";

        divider();

        choice = readInt("  Enter choice: ");

        switch (choice) {
            case 1:
                monitorLayer.monitorLoad(queueLayer);
                pause();
                break;

            case 2:
                monitorLayer.trackExecutionTime();
                pause();
                break;

            case 3:
                monitorLayer.detectBottlenecks(queueLayer, graphLayer);
                pause();
                break;

            case 4:
                monitorLayer.optimizePerformance();
                pause();
                break;

            case 5:
                monitorLayer.viewSystemHealth();
                pause();
                break;

            case 0:
                break;

            default:
                cout << "  [!] Invalid option.\n";
                pause();
        }
    }
}

void menuScenarios() {
    int choice = -1;

    while (choice != 0) {
        clearScreen();

        divider();
        cout << "  IFAMDS >> 10. Scenario Simulation\n";
        divider();

        cout << "  1. Scenario 1 - Cascading Fire & Resource Conflict\n";
        cout << "  2. Scenario 2 - Sensor Failure & System Reconstruction\n";
        cout << "  3. Scenario 3 - Multi-Factor Anomaly Escalation\n";
        cout << "  4. Scenario 4 - System Overload & Load Redistribution\n";
        cout << "  5. Scenario 5 - Global Multi-Zone Emergency Sync\n";
        cout << "  6. Run Full System Simulation (All Scenarios)\n";
        cout << "  0. Back to Main Menu\n";

        divider();

        choice = readInt("  Enter choice: ");

        switch (choice) {
            case 1:
                runScenario1(arrayLayer, linkedListLayer, queueLayer,
                             treeLayer, graphLayer, hashLayer);
                pause();
                break;

            case 2:
                runScenario2(arrayLayer, linkedListLayer, queueLayer,
                             treeLayer, graphLayer, hashLayer);
                pause();
                break;

            case 3:
                runScenario3(arrayLayer, linkedListLayer, queueLayer,
                             treeLayer, graphLayer, hashLayer);
                pause();
                break;

            case 4:
                runScenario4(arrayLayer, linkedListLayer, queueLayer,
                             treeLayer, graphLayer, hashLayer);
                pause();
                break;

            case 5:
                runScenario5(arrayLayer, linkedListLayer, queueLayer,
                             treeLayer, graphLayer, hashLayer);
                pause();
                break;

            case 6:
                cout << "\n  [*] Running Full System Simulation...\n";

                divider();

                runScenario1(arrayLayer, linkedListLayer, queueLayer,
                             treeLayer, graphLayer, hashLayer);

                runScenario2(arrayLayer, linkedListLayer, queueLayer,
                             treeLayer, graphLayer, hashLayer);

                runScenario3(arrayLayer, linkedListLayer, queueLayer,
                             treeLayer, graphLayer, hashLayer);

                runScenario4(arrayLayer, linkedListLayer, queueLayer,
                             treeLayer, graphLayer, hashLayer);

                runScenario5(arrayLayer, linkedListLayer, queueLayer,
                             treeLayer, graphLayer, hashLayer);

                cout << "\n  [✓] Full simulation complete.\n";

                pause();
                break;

            case 0:
                break;

            default:
                cout << "  [!] Invalid option.\n";
                pause();
        }
    }
}

void printBanner() {
    cout << "\n";

    divider();

    cout << "  IFAMDS - Intelligent Forest Advisory &\n";
    cout << "           Multi-Structure Decision System\n";
    cout << "  CL2001 Data Structures Project 2026\n";

    divider();
}

void mainMenu() {
    int choice = -1;

    while (choice != 0) {
        clearScreen();

        printBanner();

        cout << "  1.  Input Environmental Data\n";
        cout << "  2.  View Forest Grid Status\n";
        cout << "  3.  Event Memory System\n";
        cout << "  4.  Fire Detection and Control\n";
        cout << "  5.  Task Scheduling System\n";
        cout << "  6.  Decision System\n";
        cout << "  7.  Spatial Routing System\n";
        cout << "  8.  Hash-Based Fast Access System\n";
        cout << "  9.  System Monitoring\n";
        cout << "  10. Scenario Simulation\n";
        cout << "  0.  Exit System\n";

        divider();

        choice = readInt("  Enter choice: ");

        switch (choice) {
            case 1:
                menuEnvironmentalData();
                break;

            case 2:
                menuForestGrid();
                break;

            case 3:
                menuEventMemory();
                break;

            case 4:
                menuFireControl();
                break;

            case 5:
                menuTaskScheduling();
                break;

            case 6:
                menuDecisionSystem();
                break;

            case 7:
                menuSpatialRouting();
                break;

            case 8:
                menuHashAccess();
                break;

            case 9:
                menuSystemMonitoring();
                break;

            case 10:
                menuScenarios();
                break;

            case 0:
                cout << "\n  [*] Shutting down IFAMDS. Goodbye.\n\n";
                break;

            default:
                cout << "  [!] Invalid option. Choose 0-10.\n";
                pause();
        }
    }
}

int main() {
    arrayLayer.init();
    linkedListLayer.init();
    queueLayer.init();
    treeLayer.init();
    graphLayer.init();
    hashLayer.init();
    monitorLayer.init();

    mainMenu();

    return 0;
}