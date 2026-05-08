#include "hashs.h"

void HashLayer::divider() const {
    cout << "  ------------------------------------------------------------\n";
}

int HashLayer::hashFunction(int key) const {
    // Time complexity: O(1)
    return key % HASH_TABLE_SIZE;
}

HashLayer::HashLayer() : cacheHead(0) {
    for (int i = 0; i < HASH_TABLE_SIZE; i++)
        collisionTable[i] = nullptr;
}

HashLayer::~HashLayer() {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        ChainNode* cur = collisionTable[i];
        while (cur) {
            ChainNode* tmp = cur->next;
            delete cur;
            cur = tmp;
        }
        collisionTable[i] = nullptr;
    }
}

void HashLayer::init() {
    int   zones[] = {1, 2, 3, 4, 5};
    float temps[] = {25.0f, 26.0f, 24.0f, 27.0f, 25.0f};
    float smoke[] = {0.0f,  0.0f,  0.0f,  0.0f,  0.0f};

    for (int i = 0; i < 5; i++)
        insertData(zones[i], temps[i], smoke[i]);

    cout << "  [INIT] Hash layer initialised with 5 baseline zone records.\n";
}

void HashLayer::addToCache(int zoneID, float temp, float smoke) {
    // Circular cache using mod - O(1)
    cache[cacheHead].zoneID      = zoneID;
    cache[cacheHead].temperature = temp;
    cache[cacheHead].smokeLevel  = smoke;
    cache[cacheHead].valid       = true;
    cacheHead = (cacheHead + 1) % CACHE_SIZE;
}

bool HashLayer::findInCache(int zoneID, float& temp, float& smoke) const {
    for (int i = 0; i < CACHE_SIZE; i++) {
        if (cache[i].valid && cache[i].zoneID == zoneID) {
            temp  = cache[i].temperature;
            smoke = cache[i].smokeLevel;
            return true;
        }
    }
    return false;
}

void HashLayer::insertData(int zoneID, float temp, float smoke) {
    // Hash insert - O(1) average, O(n) worst case with chaining
    int idx = hashFunction(zoneID);

    cout << "  [H1] Insert Zone " << zoneID
         << " -> Index = " << zoneID << " mod " << HASH_TABLE_SIZE
         << " = " << idx << "\n";

    if (!primaryTable[idx].isOccupied) {
        primaryTable[idx] = ZoneData(zoneID, temp, smoke);
        cout << "  [H1] Stored at index " << idx << "\n";
    } else if (primaryTable[idx].zoneID == zoneID) {
        primaryTable[idx].temperature = temp;
        primaryTable[idx].smokeLevel  = smoke;
        cout << "  [H1] Updated existing entry at index " << idx << "\n";
    } else {
        // Collision - store in chaining table H2
        cout << "  [H2] Collision at index " << idx
             << " (Zone " << primaryTable[idx].zoneID << " already there)"
             << " -> chaining\n";

        ChainNode* cur = collisionTable[idx];
        while (cur) {
            if (cur->data.zoneID == zoneID) {
                cur->data.temperature = temp;
                cur->data.smokeLevel  = smoke;
                cout << "  [H2] Updated existing chain node for Zone " << zoneID << "\n";
                addToCache(zoneID, temp, smoke);
                return;
            }
            cur = cur->next;
        }

        ChainNode* node  = new ChainNode(zoneID, temp, smoke);
        node->next       = collisionTable[idx];
        collisionTable[idx] = node;
        cout << "  [H2] Zone " << zoneID << " added to collision chain at index " << idx << "\n";
    }

    addToCache(zoneID, temp, smoke);
}

void HashLayer::retrieveData(int zoneID) {
    // Check cache first - O(1)
    float cachedTemp, cachedSmoke;
    if (findInCache(zoneID, cachedTemp, cachedSmoke)) {
        cout << "\n  [H3] Cache HIT for Zone " << zoneID << "\n";
        divider();
        cout << "  Zone=" << zoneID
             << " Temp=" << cachedTemp
             << " Smoke=" << cachedSmoke << "\n";
        return;
    }

    cout << "\n  [H3] Cache MISS for Zone " << zoneID << " -> checking primary table\n";
    divider();

    int idx = hashFunction(zoneID);

    if (primaryTable[idx].isOccupied && primaryTable[idx].zoneID == zoneID) {
        cout << "  [H1] Found at index " << idx << "\n";
        cout << "  Zone=" << zoneID
             << " Temp=" << primaryTable[idx].temperature
             << " Smoke=" << primaryTable[idx].smokeLevel << "\n";
        addToCache(zoneID, primaryTable[idx].temperature, primaryTable[idx].smokeLevel);
        return;
    }

    // Check collision chain H2
    ChainNode* cur = collisionTable[idx];
    while (cur) {
        if (cur->data.zoneID == zoneID) {
            cout << "  [H2] Found in collision chain at index " << idx << "\n";
            cout << "  Zone=" << zoneID
                 << " Temp=" << cur->data.temperature
                 << " Smoke=" << cur->data.smokeLevel << "\n";
            addToCache(zoneID, cur->data.temperature, cur->data.smokeLevel);
            return;
        }
        cur = cur->next;
    }

    cout << "  [NOT FOUND] Zone " << zoneID << " not in hash table.\n";
}

void HashLayer::handleCollisions() {
    cout << "\n  [H2] Collision Chain Report\n";
    divider();

    bool found = false;
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (collisionTable[i]) {
            found = true;
            cout << "  Index " << i << " (primary: Zone "
                 << primaryTable[i].zoneID << ") -> chain: ";
            ChainNode* cur = collisionTable[i];
            while (cur) {
                cout << "Zone " << cur->data.zoneID;
                if (cur->next) cout << " -> ";
                cur = cur->next;
            }
            cout << "\n";
        }
    }

    if (!found)
        cout << "  [OK] No collisions in current table.\n";
}

void HashLayer::updateCache(int zoneID) {
    int idx = hashFunction(zoneID);

    float temp  = 0.0f;
    float smoke = 0.0f;
    bool  found = false;

    if (primaryTable[idx].isOccupied && primaryTable[idx].zoneID == zoneID) {
        temp  = primaryTable[idx].temperature;
        smoke = primaryTable[idx].smokeLevel;
        found = true;
    } else {
        ChainNode* cur = collisionTable[idx];
        while (cur) {
            if (cur->data.zoneID == zoneID) {
                temp  = cur->data.temperature;
                smoke = cur->data.smokeLevel;
                found = true;
                break;
            }
            cur = cur->next;
        }
    }

    if (found) {
        addToCache(zoneID, temp, smoke);
        cout << "  [H3] Cache updated for Zone " << zoneID
             << " Temp=" << temp << " Smoke=" << smoke << "\n";
    } else {
        cout << "  [ERROR] Zone " << zoneID << " not found. Cannot update cache.\n";
    }
}

void HashLayer::viewIndexTable() {
    cout << "\n  [H1] Primary Hash Table\n";
    divider();
    cout << "  Index | Zone | Temp   | Smoke  | Status\n";
    divider();

    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        cout << "  [" << i << "]   | ";
        if (primaryTable[i].isOccupied) {
            cout << "Z" << primaryTable[i].zoneID
                 << "   | " << primaryTable[i].temperature
                 << "C  | " << primaryTable[i].smokeLevel
                 << "    | OCCUPIED";
        } else {
            cout << "--   | --      | --     | empty";
        }
        if (collisionTable[i])
            cout << " [+chain]";
        cout << "\n";
    }

    cout << "\n  [H3] Cache (most recent " << CACHE_SIZE << " accesses)\n";
    divider();
    for (int i = 0; i < CACHE_SIZE; i++) {
        cout << "  Slot " << i << ": ";
        if (cache[i].valid)
            cout << "Zone=" << cache[i].zoneID
                 << " Temp=" << cache[i].temperature
                 << " Smoke=" << cache[i].smokeLevel << "\n";
        else
            cout << "empty\n";
    }
}

float HashLayer::getTemperature(int zoneID) const {
    int idx = hashFunction(zoneID);
    if (primaryTable[idx].isOccupied && primaryTable[idx].zoneID == zoneID)
        return primaryTable[idx].temperature;

    ChainNode* cur = collisionTable[idx];
    while (cur) {
        if (cur->data.zoneID == zoneID) return cur->data.temperature;
        cur = cur->next;
    }
    return 0.0f;
}

float HashLayer::getSmokeLevel(int zoneID) const {
    int idx = hashFunction(zoneID);
    if (primaryTable[idx].isOccupied && primaryTable[idx].zoneID == zoneID)
        return primaryTable[idx].smokeLevel;

    ChainNode* cur = collisionTable[idx];
    while (cur) {
        if (cur->data.zoneID == zoneID) return cur->data.smokeLevel;
        cur = cur->next;
    }
    return 0.0f;
}