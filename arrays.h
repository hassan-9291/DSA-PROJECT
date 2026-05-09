#pragma once
#include <iostream>
using namespace std;


const int numZones = 10;
const int maxReads = 50;

const int rowsNum = 4;
const int colsNum = 4;

const float TEMP_FIRE_THRESHOLD  = 45.0;
const float SMOKE_FIRE_THRESHOLD = 70.0;
const float HUMIDITY_DRY_LIMIT   = 20.0;
const float NOISE_DELT= 15.0;

struct SensorReading {
    int zoneID;
    float temperature;
    float smokeLevel;
    float windSpeed;
    bool isValid;

    SensorReading(): zoneID(0), temperature(0),smokeLevel(0),windSpeed(0),isValid(false) {}

    SensorReading(int z, float t, float s, float w): zoneID(z),  temperature(t),smokeLevel(s),  windSpeed(w), isValid(true) {}
};

struct ZoneCondition {
    int zoneID;
    float temperature;
    float smokeLevel;
    float humidity;
    bool fireRisk;
    bool anomaly;

    ZoneCondition() : zoneID(0),  temperature(25.0),smokeLevel(0.0),humidity(60.0),fireRisk(false),anomaly(false) {}
};

class ArrayLayer {
private:

    float baselineTemp[numZones];
    float baselineSmoke[numZones];
    float baselineHumidity[numZones];

    SensorReading sensorStream[maxReads];

    int streamCount;
    int streamHead;

    float baselineGrid[rowsNum][colsNum];

    float liveGrid[rowsNum][colsNum];
    bool cellHasData[rowsNum][colsNum];

    ZoneCondition zoneConditions[numZones];

    void zoneToGrid(int zoneID, int& row, int& col) const;

    bool isNoise(float newVal, float prevVal) const;

    bool isOutOfRange(float temp, float smoke, float wind) const;

    bool isAnomaly(float temp, float smoke, float humidity) const;

    void printReading(const SensorReading& r) const;

    void divider() const;

public:

    void init();

    void addSensorReading(int zoneID,      float temp,      float smoke,      float wind);

    void storeDynamic();

    void compareWithBaseline();

    void validateAndFilter();

    void display1DTimeSeries() const;

    void display2DMatrix();

    void displayZoneConditions() const;

    void spatialInterpolation();

    void boundaryDetection() const;

    float getTemperature(int zoneID) const;

    float getSmokeLevel(int zoneID) const;

    float getHumidity(int zoneID) const;

    bool getFireRisk(int zoneID) const;

    float getBaselineTemp(int zoneID) const;

    int getStreamCount() const;

    const SensorReading* getLatestReading(int zoneID) const;

    void setHumidity(int zoneID, float humidity);

    void injectReading(int zoneID,   float temp,   float smoke,   float wind);
};