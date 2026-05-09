#include "hashs.h"

int HashLayer::hashFunction(int key) const {
    //calc index
    return key % HASH_TABLE_SIZE;
}

HashLayer::HashLayer() : cacheHead(0) {
    for(int i=0; i<HASH_TABLE_SIZE; i++)
        collisionTable[i] = nullptr;
}

HashLayer::~HashLayer() {
    for(int i=0; i<HASH_TABLE_SIZE; i++) {
        ChainNode* cur = collisionTable[i];
        while(cur) {
            ChainNode* tmp = cur->next;
            delete cur;
            cur = tmp;
        }
        collisionTable[i] = nullptr;
    }
}

void HashLayer::divider() const {
    cout<<"  ------------------------------------------------------------"<<endl;
}

void HashLayer::init() {
    int zones[] = {1,2,3,4,5};
    float temps[] = {25.0f,26.0f,24.0f,27.0f,25.0f};
    float smoke[] = {0.0f,0.0f,0.0f,0.0f,0.0f};
    for(int i=0; i<5; i++)
        insertData(zones[i], temps[i], smoke[i]);
    cout<<"  [INIT] hash layer ready with 5 zones"<<endl;
}

void HashLayer::addToCache(int zoneID, float temp, float smoke) {
    //circular cache just overwrite old
    cache[cacheHead].zoneID      = zoneID;
    cache[cacheHead].temperature = temp;
    cache[cacheHead].smokeLevel  = smoke;
    cache[cacheHead].valid       = true;
    cacheHead = (cacheHead+1) % CACHE_SIZE;
}

bool HashLayer::findInCache(int zoneID, float& temp, float& smoke) const {
    for(int i=0; i<CACHE_SIZE; i++) {
        if(cache[i].valid && cache[i].zoneID==zoneID) {
            temp  = cache[i].temperature;
            smoke = cache[i].smokeLevel;
            return true;
        }
    }
    return false;
}

void HashLayer::insertData(int zoneID, float temp, float smoke) {
    int idx = hashFunction(zoneID);
    cout<<"  [H1] zone "<<zoneID<<" -> index "<<zoneID<<" mod "<<HASH_TABLE_SIZE<<" = "<<idx<<endl;

    if(!primaryTable[idx].isOccupied) {
        primaryTable[idx] = ZoneData(zoneID, temp, smoke);
        cout<<"  [H1] stored at index "<<idx<<endl;
    } else if(primaryTable[idx].zoneID==zoneID) {
        //same zone just update
        primaryTable[idx].temperature = temp;
        primaryTable[idx].smokeLevel  = smoke;
        cout<<"  [H1] updated zone "<<zoneID<<" at index "<<idx<<endl;
    } else {
        //collision go to chain
        cout<<"  [H2] collision at "<<idx<<" zone "<<primaryTable[idx].zoneID<<" already there"<<endl;
        ChainNode* cur = collisionTable[idx];
        while(cur) {
            if(cur->data.zoneID==zoneID) {
                cur->data.temperature = temp;
                cur->data.smokeLevel  = smoke;
                cout<<"  [H2] updated chain node zone "<<zoneID<<endl;
                addToCache(zoneID, temp, smoke);
                return;
            }
            cur = cur->next;
        }
        ChainNode* node     = new ChainNode(zoneID, temp, smoke);
        node->next          = collisionTable[idx];
        collisionTable[idx] = node;
        cout<<"  [H2] zone "<<zoneID<<" chained at index "<<idx<<endl;
    }
    addToCache(zoneID, temp, smoke);
}

void HashLayer::retrieveData(int zoneID) {
    float cachedTemp, cachedSmoke;
    if(findInCache(zoneID, cachedTemp, cachedSmoke)) {
        //found in cache fast
        cout<<"\n  [H3] cache hit zone "<<zoneID<<endl;
        divider();
        cout<<"  zone="<<zoneID<<" temp="<<cachedTemp<<" smoke="<<cachedSmoke<<endl;
        return;
    }
    cout<<"\n  [H3] cache miss zone "<<zoneID<<" check primary table"<<endl;
    divider();
    int idx = hashFunction(zoneID);
    if(primaryTable[idx].isOccupied && primaryTable[idx].zoneID==zoneID) {
        cout<<"  [H1] found at index "<<idx<<endl;
        cout<<"  zone="<<zoneID<<" temp="<<primaryTable[idx].temperature<<" smoke="<<primaryTable[idx].smokeLevel<<endl;
        addToCache(zoneID, primaryTable[idx].temperature, primaryTable[idx].smokeLevel);
        return;
    }
    //check chain
    ChainNode* cur = collisionTable[idx];
    while(cur) {
        if(cur->data.zoneID==zoneID) {
            cout<<"  [H2] found in chain index "<<idx<<endl;
            cout<<"  zone="<<zoneID<<" temp="<<cur->data.temperature<<" smoke="<<cur->data.smokeLevel<<endl;
            addToCache(zoneID, cur->data.temperature, cur->data.smokeLevel);
            return;
        }
        cur = cur->next;
    }
    cout<<"  [NOT FOUND] zone "<<zoneID<<" not in table"<<endl;
}

void HashLayer::handleCollisions() {
    cout<<"\n  [H2] collision chain report"<<endl;
    divider();
    bool found = false;
    for(int i=0; i<HASH_TABLE_SIZE; i++) {
        if(collisionTable[i]) {
            found = true;
            cout<<"  index "<<i<<" primary zone "<<primaryTable[i].zoneID<<" -> chain: ";
            ChainNode* cur = collisionTable[i];
            while(cur) {
                cout<<"zone "<<cur->data.zoneID;
                if(cur->next) cout<<" -> ";
                cur = cur->next;
            }
            cout<<endl;
        }
    }
    if(!found)
        cout<<"  [OK] no collision in table"<<endl;
}

void HashLayer::updateCache(int zoneID) {
    int idx   = hashFunction(zoneID);
    float temp  = 0.0f;
    float smoke = 0.0f;
    bool found  = false;
    if(primaryTable[idx].isOccupied && primaryTable[idx].zoneID==zoneID) {
        temp  = primaryTable[idx].temperature;
        smoke = primaryTable[idx].smokeLevel;
        found = true;
    } else {
        ChainNode* cur = collisionTable[idx];
        while(cur) {
            if(cur->data.zoneID==zoneID) {
                temp  = cur->data.temperature;
                smoke = cur->data.smokeLevel;
                found = true;
                break;
            }
            cur = cur->next;
        }
    }
    if(found) {
        addToCache(zoneID, temp, smoke);
        cout<<"  [H3] cache updated zone "<<zoneID<<" temp="<<temp<<" smoke="<<smoke<<endl;
    } else {
        cout<<"  [ERROR] zone "<<zoneID<<" not found cant update cache"<<endl;
    }
}

void HashLayer::viewIndexTable() {
    cout<<"\n  [H1] primary hash table"<<endl;
    divider();
    cout<<"  index | zone | temp | smoke | status"<<endl;
    divider();
    for(int i=0; i<HASH_TABLE_SIZE; i++) {
        cout<<"  ["<<i<<"]   | ";
        if(primaryTable[i].isOccupied) {
            cout<<"z"<<primaryTable[i].zoneID
                <<" | "<<primaryTable[i].temperature
                <<"c | "<<primaryTable[i].smokeLevel
                <<" | occupied";
        } else {
            cout<<"-- | -- | -- | empty";
        }
        if(collisionTable[i]) cout<<" [+chain]";
        cout<<endl;
    }
    cout<<"\n  [H3] cache last "<<CACHE_SIZE<<" access"<<endl;
    divider();
    for(int i=0; i<CACHE_SIZE; i++) {
        cout<<"  slot "<<i<<": ";
        if(cache[i].valid)
            cout<<"zone="<<cache[i].zoneID<<" temp="<<cache[i].temperature<<" smoke="<<cache[i].smokeLevel<<endl;
        else
            cout<<"empty"<<endl;
    }
}

float HashLayer::getTemperature(int zoneID) const {
    int idx = hashFunction(zoneID);
    if(primaryTable[idx].isOccupied && primaryTable[idx].zoneID==zoneID)
        return primaryTable[idx].temperature;
    ChainNode* cur = collisionTable[idx];
    while(cur) {
        if(cur->data.zoneID==zoneID) return cur->data.temperature;
        cur = cur->next;
    }
    return 0.0f;
}

float HashLayer::getSmokeLevel(int zoneID) const {
    int idx = hashFunction(zoneID);
    if(primaryTable[idx].isOccupied && primaryTable[idx].zoneID==zoneID)
        return primaryTable[idx].smokeLevel;
    ChainNode* cur = collisionTable[idx];
    while(cur) {
        if(cur->data.zoneID==zoneID) return cur->data.smokeLevel;
        cur = cur->next;
    }
    return 0.0f;
}