#include "hashs.h"

int HashLayer::hashFunction(int key) const {
    //calc index
    return key % hashSize;
}

HashLayer::HashLayer() : cacheHead(0) {
    for(int i=0; i<hashSize; i++)
        collisionTable[i] = nullptr;
}

HashLayer::~HashLayer() {
    for(int i=0; i<hashSize; i++) {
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
    float temps[] = {25.0,26.0,24.0,27.0,25.0};
    float smoke[] = {0.0,0.0,0.0,0.0,0.0};
    for(int i=0; i<5; i++)
        insertData(zones[i], temps[i], smoke[i]);
    cout<<"  hash layer ready with 5 zones"<<endl;
}

void HashLayer::addToCache(int zoneID, float temp, float smoke) {
    //circular cache just overwrite old
    cache[cacheHead].zoneID      = zoneID;
    cache[cacheHead].temperature = temp;
    cache[cacheHead].smokeLevel  = smoke;
    cache[cacheHead].valid       = true;
    cacheHead = (cacheHead+1) % cacheSize;
}

bool HashLayer::findInCache(int zoneID, float& temp, float& smoke) const {
    for(int i=0; i<cacheSize; i++) {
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
    cout<<"  zone "<<zoneID<<" -> index "<<zoneID<<" mod "<<hashSize<<" = "<<idx<<endl;

    if(!primaryTable[idx].isOccupied) {
        primaryTable[idx] = ZoneData(zoneID, temp, smoke);
        cout<<"  stored at index "<<idx<<endl;
    } else if(primaryTable[idx].zoneID==zoneID) {
        //same zone just update
        primaryTable[idx].temperature = temp;
        primaryTable[idx].smokeLevel  = smoke;
        cout<<"  updated zone "<<zoneID<<" at index "<<idx<<endl;
    } else {
        //collision go to chain
        cout<<"  collision at "<<idx<<" zone "<<primaryTable[idx].zoneID<<" already there"<<endl;
        ChainNode* cur = collisionTable[idx];
        while(cur) {
            if(cur->data.zoneID==zoneID) {
                cur->data.temperature = temp;
                cur->data.smokeLevel  = smoke;
                cout<<"  updated chain node zone "<<zoneID<<endl;
                addToCache(zoneID, temp, smoke);
                return;
            }
            cur = cur->next;
        }
        ChainNode* node     = new ChainNode(zoneID, temp, smoke);
        node->next          = collisionTable[idx];
        collisionTable[idx] = node;
        cout<<"  zone "<<zoneID<<" chained at index "<<idx<<endl;
    }
    addToCache(zoneID, temp, smoke);
}

void HashLayer::retrieveData(int zoneID) {
    float cachedTemp, cachedSmoke;
    if(findInCache(zoneID, cachedTemp, cachedSmoke)) {
        //found in cache fast
        cout<<"\n  cache hit zone "<<zoneID<<endl;
        divider();
        cout<<"  zone="<<zoneID<<" temp="<<cachedTemp<<" smoke="<<cachedSmoke<<endl;
        return;
    }
    cout<<"\n  cache miss zone "<<zoneID<<" check primary table"<<endl;
    divider();
    int idx = hashFunction(zoneID);
    if(primaryTable[idx].isOccupied && primaryTable[idx].zoneID==zoneID) {
        cout<<"  found at index "<<idx<<endl;
        cout<<"  zone="<<zoneID<<" temp="<<primaryTable[idx].temperature<<" smoke="<<primaryTable[idx].smokeLevel<<endl;
        addToCache(zoneID, primaryTable[idx].temperature, primaryTable[idx].smokeLevel);
        return;
    }
    //check chain
    ChainNode* cur = collisionTable[idx];
    while(cur) {
        if(cur->data.zoneID==zoneID) {
            cout<<"  found in chain index "<<idx<<endl;
            cout<<"  zone="<<zoneID<<" temp="<<cur->data.temperature<<" smoke="<<cur->data.smokeLevel<<endl;
            addToCache(zoneID, cur->data.temperature, cur->data.smokeLevel);
            return;
        }
        cur = cur->next;
    }
    cout<<"  zone "<<zoneID<<" not in table"<<endl;
}

void HashLayer::handleCollisions() {
    cout<<"\n  collision chain report"<<endl;
    divider();
    bool found = false;
    for(int i=0; i<hashSize; i++) {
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
        cout<<"  no collision in table"<<endl;
}

void HashLayer::updateCache(int zoneID) {
    int idx   = hashFunction(zoneID);
    float temp  = 0.0;
    float smoke = 0.0;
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
        cout<<"  cache updated zone "<<zoneID<<" temp="<<temp<<" smoke="<<smoke<<endl;
    } else {
        cout<<"  zone "<<zoneID<<" not found cant update cache"<<endl;
    }
}

void HashLayer::viewIndexTable() {
    cout<<"\n  primary hash table"<<endl;
    divider();
    cout<<"  index | zone | temp | smoke | status"<<endl;
    divider();
    for(int i=0; i<hashSize; i++) {
        cout<< "  ";
        if(primaryTable[i].isOccupied) {
            cout<<"z"<<primaryTable[i].zoneID
                <<" | "<<primaryTable[i].temperature
                <<"c | "<<primaryTable[i].smokeLevel
                <<" | occupied";
        } else {
            cout<<"-- | -- | -- | empty";
        }
        if(collisionTable[i]) cout<<" ";
        cout<<endl;
    }
    cout<<"\n  cache last "<<cacheSize<<" access"<<endl;
    divider();
    for(int i=0; i<cacheSize; i++) {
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
    return 0.0;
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
    return 0.0;
}