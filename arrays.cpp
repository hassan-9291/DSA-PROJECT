#include "arrays.h"

void ArrayLayer::divider() const {
    cout<<"  ------------------------------------------------------------\n";
}

void ArrayLayer::zoneToGrid(int zoneID, int& row, int& col) const {
    int idx = (zoneID - 1) % (rowsNum * colsNum);
    row = idx / colsNum;
    col = idx % colsNum;
}

bool ArrayLayer::isNoise(float newVal, float prevVal) const {
    float diff = newVal - prevVal;
    if (diff < 0) diff = -diff;
    return diff >= NOISE_DELT;
}

bool ArrayLayer::isOutOfRange(float temp, float smoke, float wind) const {
    if (temp < -10.0 || temp > 100.0) return true;
    if (smoke < 0.0  || smoke > 100.0) return true;
    if (wind < 0.0   || wind > 200.0) return true;
    return false;
}

bool ArrayLayer::isAnomaly(float temp, float smoke, float humidity) const {
    if (temp  > TEMP_FIRE_THRESHOLD)  return true;
    if (smoke > SMOKE_FIRE_THRESHOLD) return true;
    if (humidity < HUMIDITY_DRY_LIMIT) return true;
    return false;
}

void ArrayLayer::printReading(const SensorReading& r) const {
    cout<<"  Zone "<<r.zoneID
        <<" | Temp: "<<r.temperature<<"C"
        <<" | Smoke: "<<r.smokeLevel
        <<" | Wind: "<<r.windSpeed<<"km/h"
        <<" | "<<(r.isValid ? "VALID" : "INVALID")<<"\n";
}

void ArrayLayer::init() {
    float defaultTemps[numZones]    = {25,26,24,25,27,26,25,24,26,25};
    float defaultSmoke[numZones]    = {0,0,0,0,0,0,0,0,0,0};
    float defaultHumidity[numZones] = {60,62,58,60,61,59,60,63,57,60};

    for (int i = 0; i < numZones; i++) {
        baselineTemp[i]     = defaultTemps[i];
        baselineSmoke[i]    = defaultSmoke[i];
        baselineHumidity[i] = defaultHumidity[i];

        zoneConditions[i].zoneID      = i + 1;
        zoneConditions[i].temperature = defaultTemps[i];
        zoneConditions[i].smokeLevel  = defaultSmoke[i];
        zoneConditions[i].humidity    = defaultHumidity[i];
        zoneConditions[i].fireRisk    = false;
        zoneConditions[i].anomaly     = false;
    }

    for (int r = 0; r < rowsNum; r++) {
        for (int c = 0; c < colsNum; c++) {
            baselineGrid[r][c] = 25.0;
            liveGrid[r][c]     = 0.0;
            cellHasData[r][c]  = false;
        }
    }

    streamCount = 0;
    streamHead  = 0;
    cout<<"  Array layer initialised with baseline data for "
        <<numZones<<" zones.\n";
}

void ArrayLayer::addSensorReading(int zoneID, float temp, float smoke, float wind) {
    if (zoneID < 1 || zoneID > numZones) {
        cout<<"  Zone ID "<<zoneID<<" is out of range (1-"<<numZones<<").\n";
        return;
    }

    int idx = streamCount % maxReads;
    sensorStream[idx] = SensorReading(zoneID, temp, smoke, wind);

    if (isOutOfRange(temp, smoke, wind)) {
        sensorStream[idx].isValid = false;
        cout<<"  Reading for Zone "<<zoneID<<" is out of physical range.\n";
    } else {
        if (streamCount > 0) {
            int prevIdx = (streamCount - 1) % maxReads;
            if (isNoise(temp, sensorStream[prevIdx].temperature)) {
                cout<<"  Sudden temperature spike detected for Zone "<<zoneID<<".\n";
            }
        }

        zoneConditions[zoneID - 1].temperature = temp;
        zoneConditions[zoneID - 1].smokeLevel  = smoke;
        zoneConditions[zoneID - 1].fireRisk    = isAnomaly(temp, smoke, zoneConditions[zoneID-1].humidity);
        zoneConditions[zoneID - 1].anomaly     = isAnomaly(temp, smoke, zoneConditions[zoneID-1].humidity);

        cout<<"  ";
        printReading(sensorStream[idx]);
    }

    streamCount++;
}

void ArrayLayer::storeDynamic() {
    if (streamCount == 0) {
        cout<<"  No sensor readings in stream yet.\n";
        return;
    }

    cout<<"  Mapping sensor stream to live grid matrix...\n";
    divider();

    int total = streamCount < maxReads ? streamCount : maxReads;
    int mapped = 0;

    for (int i = 0; i < total; i++) {
        if (sensorStream[i].isValid) {
            int row, col;
            zoneToGrid(sensorStream[i].zoneID, row, col);
            liveGrid[row][col]    = sensorStream[i].temperature;
            cellHasData[row][col] = true;
            mapped++;
        }
    }

    cout<<"  "<<mapped<<" valid readings mapped to A4 grid.\n";
}

void ArrayLayer::compareWithBaseline() {
    if (streamCount == 0) {
        cout<<" No readings to compare.\n";
        return;
    }

    cout<<"  Comparing live stream with static baseline...\n";
    divider();
    cout<<"  "<<"Zone"<<"  "<<"Baseline"<<"  "<<"Live"<<"  "<<"Deviation"<<"  "<<"Status\n";
    divider();

    int total = streamCount < maxReads ? streamCount : maxReads;

    for (int i = 0; i < total; i++) {
        if (!sensorStream[i].isValid) continue;

        int   z    = sensorStream[i].zoneID;
        float base = baselineTemp[z - 1];
        float live = sensorStream[i].temperature;
        float dev  = live - base;

        cout<<"  Z"<<z
            <<"     "<<base<<"C"
            <<"       "<<live<<"C"
            <<"    "<<(dev >= 0 ? "+" : "")<<dev<<"C"
            <<"   "<<(dev > 10 ? "ALERT" : "Normal")<<"\n";
    }
}

void ArrayLayer::validateAndFilter() {
    if (streamCount == 0) {
        cout<<"  No readings to validate.\n";
        return;
    }

    cout<<"  Running noise and range checks on A2 stream...\n";
    divider();

    int total   = streamCount < maxReads ? streamCount : maxReads;
    int valid   = 0;
    int invalid = 0;

    for (int i = 0; i < total; i++) {
        if (isOutOfRange(sensorStream[i].temperature,
                         sensorStream[i].smokeLevel,
                         sensorStream[i].windSpeed)) {
            sensorStream[i].isValid = false;
        }

        if (i > 0 && isNoise(sensorStream[i].temperature,
                              sensorStream[i-1].temperature)) {
            cout<<"  Reading "<<i<<" Zone "<<sensorStream[i].zoneID
                <<" flagged.\n";
        }

        if (sensorStream[i].isValid) valid++;
        else                         invalid++;
    }

    cout<<"  Valid: "<<valid<<" | Invalid: "<<invalid<<"\n";
}

void ArrayLayer::display1DTimeSeries() const {
    if (streamCount == 0) {
        cout<<"  No time series data available.\n";
        return;
    }

    cout<<"  1D Sensor Stream\n";
    divider();

    int total = streamCount < maxReads ? streamCount : maxReads;

    cout<<"  Index | ";
    for (int i = 0; i < total; i++)
        cout<< "  ";
    cout<<"\n";

    cout<<"  Temp  | ";
    for (int i = 0; i < total; i++)
        cout<<sensorStream[i].temperature<<" ";
    cout<<"\n";

    cout<<"  Zone  | ";
    for (int i = 0; i < total; i++)
        cout<<"Z"<<sensorStream[i].zoneID<<"  ";
    cout<<"\n";
}

void ArrayLayer::spatialInterpolation() {
    cout<<"  Filling empty grid cells using neighbour average...\n";

    for (int r = 0; r < rowsNum; r++) {
        for (int c = 0; c < colsNum; c++) {
            if (cellHasData[r][c]) continue;

            float sum   = 0.0;
            int   count = 0;

            if (r > 0           && cellHasData[r-1][c]) { sum += liveGrid[r-1][c]; count++; }
            if (r < rowsNum-1 && cellHasData[r+1][c]) { sum += liveGrid[r+1][c]; count++; }
            if (c > 0           && cellHasData[r][c-1]) { sum += liveGrid[r][c-1]; count++; }
            if (c < colsNum-1 && cellHasData[r][c+1]) { sum += liveGrid[r][c+1]; count++; }

            if (count > 0) {
                liveGrid[r][c]    = sum / count;
                cellHasData[r][c] = true;
                cout<< "  "<<c<<"] = "<<liveGrid[r][c]<<"C\n";
            } else {
                liveGrid[r][c] = baselineGrid[r][c];
                cout<< "  "<<c<<"] = baseline "<<baselineGrid[r][c]<<"C\n";
            }}}}

void ArrayLayer::display2DMatrix() {
    storeDynamic();
    spatialInterpolation();

    cout<<"\n  Static Baseline Grid\n";
    divider();
    cout<<"       ";
    for (int c = 0; c < colsNum; c++)
        cout<<"  C"<<c<<"  ";
    cout<<"\n";

    for (int r = 0; r < rowsNum; r++) {
        cout<<"  R"<<r<<" |";
        for (int c = 0; c < colsNum; c++)
            cout<<"  "<<baselineGrid[r][c]<<" ";
        cout<<"\n";}

    cout<<"\n  Live Terrain Grid\n";
    divider();
    cout<<"       ";
    for (int c = 0; c < colsNum; c++)
        cout<<"  C"<<c<<"  ";
    cout<<"\n";

    for (int r = 0; r < rowsNum; r++) {
        cout<<"  R"<<r<<" |";
        for (int c = 0; c < colsNum; c++) {
            cout<<"  ";
            if (liveGrid[r][c] > TEMP_FIRE_THRESHOLD)
                cout<<"!"<<liveGrid[r][c];
            else
                cout<<liveGrid[r][c];
            cout<<" ";
        }
        cout<<"\n";
    }
    cout<<"\n";

    boundaryDetection();
}

void ArrayLayer::boundaryDetection() const {
    cout<<"\n  Scanning for sharp temperature boundaries...\n";
    divider();

    bool found = false;
    for (int r = 0; r < rowsNum; r++) {
        for (int c = 0; c < colsNum; c++) {
            if (c < colsNum - 1) {
                float diff = liveGrid[r][c] - liveGrid[r][c+1];
                if (diff < 0) diff = -diff;
                if (diff > 10.0) {
                    cout<< "  "<<c<< "  "<<c+1<<"] diff="<<diff<<"C\n";
                    found = true;
                }
            }
            if (r < rowsNum - 1) {
                float diff = liveGrid[r][c] - liveGrid[r+1][c];
                if (diff < 0) diff = -diff;
                if (diff > 10.0) {
                    cout<< "  "<<c<<"] and ["
                        <<r+1<< "  "<<diff<<"C\n";
                    found = true;
                }}}}

    if (!found)
        cout<<"  No sharp boundaries detected.\n";
}

void ArrayLayer::displayZoneConditions() const {
    cout<<"  Current Zone Condition Summary\n";
    divider();
    cout<<"  Zone | Temp   | Smoke  | Humidity | FireRisk | Anomaly\n";
    divider();

    for (int i = 0; i < numZones; i++) {
        const ZoneCondition& z = zoneConditions[i];
        cout<<"  Z"<<z.zoneID
            <<"   | "<<z.temperature<<"C"
            <<"  | "<<z.smokeLevel
            <<"    | "<<z.humidity<<"%"
            <<"     | "<<(z.fireRisk ? "YES" : "NO")
            <<"      | "<<(z.anomaly ? "YES" : "NO")<<"\n";
    }
}

float ArrayLayer::getTemperature(int zoneID) const {
    if (zoneID < 1 || zoneID > numZones) return 0.0;
    return zoneConditions[zoneID - 1].temperature;
}

float ArrayLayer::getSmokeLevel(int zoneID) const {
    if (zoneID < 1 || zoneID > numZones) return 0.0;
    return zoneConditions[zoneID - 1].smokeLevel;
}

float ArrayLayer::getHumidity(int zoneID) const {
    if (zoneID < 1 || zoneID > numZones) return 0.0;
    return zoneConditions[zoneID - 1].humidity;
}

bool ArrayLayer::getFireRisk(int zoneID) const {
    if (zoneID < 1 || zoneID > numZones) return false;
    return zoneConditions[zoneID - 1].fireRisk;
}

float ArrayLayer::getBaselineTemp(int zoneID) const {
    if (zoneID < 1 || zoneID > numZones) return 25.0;
    return baselineTemp[zoneID - 1];
}

int ArrayLayer::getStreamCount() const {
    return streamCount;
}

const SensorReading* ArrayLayer::getLatestReading(int zoneID) const {
    int total = streamCount < maxReads ? streamCount : maxReads;
    for (int i = total - 1; i >= 0; i--) {
        if (sensorStream[i].zoneID == zoneID && sensorStream[i].isValid)
            return &sensorStream[i];
    }
    return nullptr;
}

void ArrayLayer::setHumidity(int zoneID, float humidity) {
    if (zoneID < 1 || zoneID > numZones) return;
    zoneConditions[zoneID - 1].humidity = humidity;
}

void ArrayLayer::injectReading(int zoneID, float temp, float smoke, float wind) {
    addSensorReading(zoneID, temp, smoke, wind);
}