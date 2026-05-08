#pragma once
#include <iostream>
using namespace std;

const int HASH_TABLE_SIZE = 13;
const int CACHE_SIZE = 5;

struct ZoneData {
    int   zoneID;
    float temperature;
    float smokeLevel;
    bool  isOccupied;

    ZoneData() : zoneID(-1), temperature(0), smokeLevel(0), isOccupied(false) {}
    ZoneData(int z, float t, float s) : zoneID(z), temperature(t), smokeLevel(s), isOccupied(true) {}
};

struct ChainNode {
    ZoneData data;
    ChainNode* next;

    ChainNode(int z, float t, float s) : data(z, t, s), next(nullptr) {}
};

struct CacheEntry {
    int   zoneID;
    float temperature;
    float smokeLevel;
    bool  valid;

    CacheEntry() : zoneID(-1), temperature(0), smokeLevel(0), valid(false) {}
};

class HashLayer {
private:
    ZoneData   primaryTable[HASH_TABLE_SIZE];
    ChainNode* collisionTable[HASH_TABLE_SIZE];
    CacheEntry cache[CACHE_SIZE];
    int        cacheHead;

    void divider() const;
    int  hashFunction(int key) const;
    void addToCache(int zoneID, float temp, float smoke);
    bool findInCache(int zoneID, float& temp, float& smoke) const;

public:
    HashLayer();
    ~HashLayer();

    void init();
    void insertData(int zoneID, float temp, float smoke);
    void retrieveData(int zoneID);
    void handleCollisions();
    void updateCache(int zoneID);
    void viewIndexTable();

    float getTemperature(int zoneID) const;
    float getSmokeLevel(int zoneID) const;
};