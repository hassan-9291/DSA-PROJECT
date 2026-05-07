#include "arrays.h"

void ArrayLayer::divider() const {
    cout << "  ------------------------------------------------------------\n";
}

void ArrayLayer::zoneToGrid(int zoneID, int& row, int& col) const {
    int idx = (zoneID - 1) % (GRID_ROWS * GRID_COLS);
    row = idx / GRID_COLS;
    col = idx % GRID_COLS;
}

bool ArrayLayer::isNoise(float newVal, float prevVal) const {
    float diff = newVal - prevVal;
    if (diff < 0) diff = -diff;
    return diff >= NOISE_DELT;
}

bool ArrayLayer::isOutOfRange(float temp, float smoke, float wind) const {
    if (temp < -10.0f || temp > 100.0f) return true;
    if (smoke < 0.0f  || smoke > 100.0f) return true;
    if (wind < 0.0f   || wind > 200.0f) return true;
    return false;
}

bool ArrayLayer::isAnomaly(float temp, float smoke, float humidity) const {
    if (temp  > TEMP_FIRE_THRESHOLD)  return true;
    if (smoke > SMOKE_FIRE_THRESHOLD) return true;
    if (humidity < HUMIDITY_DRY_LIMIT) return true;
    return false;
}

void ArrayLayer::printReading(const SensorReading& r) const {
    cout << "  Zone " << r.zoneID
         << " | Temp: " << r.temperature << "C"
         << " | Smoke: " << r.smokeLevel
         << " | Wind: " << r.windSpeed << "km/h"
         << " | " << (r.isValid ? "VALID" : "INVALID") << "\n";
}

void ArrayLayer::init() {
    float defaultTemps[MAX_ZONES]    = {25,26,24,25,27,26,25,24,26,25};
    float defaultSmoke[MAX_ZONES]    = {0,0,0,0,0,0,0,0,0,0};
    float defaultHumidity[MAX_ZONES] = {60,62,58,60,61,59,60,63,57,60};

    for (int i = 0; i < MAX_ZONES; i++) {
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

    for (int r = 0; r < GRID_ROWS; r++) {
        for (int c = 0; c < GRID_COLS; c++) {
            baselineGrid[r][c] = 25.0f;
            liveGrid[r][c]     = 0.0f;
            cellHasData[r][c]  = false;
        }
    }

    streamCount = 0;
    streamHead  = 0;

    cout << "  [INIT] Array layer initialised with baseline data for "
         << MAX_ZONES << " zones.\n";
}

void ArrayLayer::addSensorReading(int zoneID, float temp, float smoke, float wind) {
    if (zoneID < 1 || zoneID > MAX_ZONES) {
        cout << "  [ERROR] Zone ID " << zoneID << " is out of range (1-" << MAX_ZONES << ").\n";
        return;
    }

    int idx = streamCount % MAX_READINGS;
    sensorStream[idx] = SensorReading(zoneID, temp, smoke, wind);

    if (isOutOfRange(temp, smoke, wind)) {
        sensorStream[idx].isValid = false;
        cout << "  [REJECTED] Reading for Zone " << zoneID << " is out of physical range.\n";
    } else {
        if (streamCount > 0) {
            int prevIdx = (streamCount - 1) % MAX_READINGS;
            if (isNoise(temp, sensorStream[prevIdx].temperature)) {
                cout << "  [WARNING] Sudden temperature spike detected for Zone " << zoneID << ".\n";
            }
        }

        zoneConditions[zoneID - 1].temperature = temp;
        zoneConditions[zoneID - 1].smokeLevel  = smoke;
        zoneConditions[zoneID - 1].fireRisk    = isAnomaly(temp, smoke, zoneConditions[zoneID-1].humidity);
        zoneConditions[zoneID - 1].anomaly     = isAnomaly(temp, smoke, zoneConditions[zoneID-1].humidity);

        cout << "  [STORED] ";
        printReading(sensorStream[idx]);
    }

    streamCount++;
}

void ArrayLayer::storeDynamic() {
    if (streamCount == 0) {
        cout << "  [INFO] No sensor readings in stream yet.\n";
        return;
    }

    cout << "  [A4] Mapping sensor stream to live grid matrix...\n";
    divider();

    int total = streamCount < MAX_READINGS ? streamCount : MAX_READINGS;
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

    cout << "  [OK] " << mapped << " valid readings mapped to A4 grid.\n";
}

void ArrayLayer::compareWithBaseline() {
    if (streamCount == 0) {
        cout << "  [INFO] No readings to compare.\n";
        return;
    }

    cout << "  [A1 vs A2] Comparing live stream with static baseline...\n";
    divider();
    cout << "  " << "Zone" << "  " << "Baseline" << "  " << "Live" << "  " << "Deviation" << "  " << "Status\n";
    divider();

    int total = streamCount < MAX_READINGS ? streamCount : MAX_READINGS;

    for (int i = 0; i < total; i++) {
        if (!sensorStream[i].isValid) continue;

        int   z    = sensorStream[i].zoneID;
        float base = baselineTemp[z - 1];
        float live = sensorStream[i].temperature;
        float dev  = live - base;

        cout << "  Z" << z
             << "     " << base << "C"
             << "       " << live << "C"
             << "    " << (dev >= 0 ? "+" : "") << dev << "C"
             << "   " << (dev > 10 ? "ALERT" : "Normal") << "\n";
    }
}

void ArrayLayer::validateAndFilter() {
    if (streamCount == 0) {
        cout << "  [INFO] No readings to validate.\n";
        return;
    }

    cout << "  [VALIDATE] Running noise and range checks on A2 stream...\n";
    divider();

    int total   = streamCount < MAX_READINGS ? streamCount : MAX_READINGS;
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
            cout << "  [NOISE] Reading " << i << " Zone " << sensorStream[i].zoneID
                 << " flagged (sudden jump).\n";
        }

        if (sensorStream[i].isValid) valid++;
        else                         invalid++;
    }

    cout << "  [RESULT] Valid: " << valid << " | Invalid: " << invalid << "\n";
}

void ArrayLayer::display1DTimeSeries() const {
    if (streamCount == 0) {
        cout << "  [INFO] No time series data available.\n";
        return;
    }

    cout << "  [A2] 1D Sensor Stream (Time Series - Temperature)\n";
    divider();

    int total = streamCount < MAX_READINGS ? streamCount : MAX_READINGS;

    cout << "  Index | ";
    for (int i = 0; i < total; i++)
        cout << "[" << i << "] ";
    cout << "\n";

    cout << "  Temp  | ";
    for (int i = 0; i < total; i++)
        cout << sensorStream[i].temperature << " ";
    cout << "\n";

    cout << "  Zone  | ";
    for (int i = 0; i < total; i++)
        cout << "Z" << sensorStream[i].zoneID << "  ";
    cout << "\n";
}

void ArrayLayer::spatialInterpolation() {
    cout << "  [INTERP] Filling empty grid cells using neighbour average...\n";

    for (int r = 0; r < GRID_ROWS; r++) {
        for (int c = 0; c < GRID_COLS; c++) {
            if (cellHasData[r][c]) continue;

            float sum   = 0.0f;
            int   count = 0;

            if (r > 0           && cellHasData[r-1][c]) { sum += liveGrid[r-1][c]; count++; }
            if (r < GRID_ROWS-1 && cellHasData[r+1][c]) { sum += liveGrid[r+1][c]; count++; }
            if (c > 0           && cellHasData[r][c-1]) { sum += liveGrid[r][c-1]; count++; }
            if (c < GRID_COLS-1 && cellHasData[r][c+1]) { sum += liveGrid[r][c+1]; count++; }

            if (count > 0) {
                liveGrid[r][c]    = sum / count;
                cellHasData[r][c] = true;
                cout << "  [FILL] Cell [" << r << "][" << c << "] = " << liveGrid[r][c] << "C\n";
            } else {
                liveGrid[r][c] = baselineGrid[r][c];
                cout << "  [DEFAULT] Cell [" << r << "][" << c << "] = baseline " << baselineGrid[r][c] << "C\n";
            }
        }
    }
}

void ArrayLayer::display2DMatrix() {
    storeDynamic();
    spatialInterpolation();

    cout << "\n  [A3] Static Baseline Grid (2D Matrix)\n";
    divider();
    cout << "       ";
    for (int c = 0; c < GRID_COLS; c++)
        cout << "  C" << c << "  ";
    cout << "\n";

    for (int r = 0; r < GRID_ROWS; r++) {
        cout << "  R" << r << " |";
        for (int c = 0; c < GRID_COLS; c++)
            cout << "  " << baselineGrid[r][c] << " ";
        cout << "\n";
    }

    cout << "\n  [A4] Live Terrain Grid (2D Matrix)\n";
    divider();
    cout << "       ";
    for (int c = 0; c < GRID_COLS; c++)
        cout << "  C" << c << "  ";
    cout << "\n";

    for (int r = 0; r < GRID_ROWS; r++) {
        cout << "  R" << r << " |";
        for (int c = 0; c < GRID_COLS; c++) {
            cout << "  ";
            if (liveGrid[r][c] > TEMP_FIRE_THRESHOLD)
                cout << "!" << liveGrid[r][c];
            else
                cout << liveGrid[r][c];
            cout << " ";
        }
        cout << "\n";
    }
    cout << "  (! = fire risk zone)\n";

    boundaryDetection();
}

void ArrayLayer::boundaryDetection() const {
    cout << "\n  [BOUNDARY] Scanning for sharp temperature boundaries...\n";
    divider();

    bool found = false;
    for (int r = 0; r < GRID_ROWS; r++) {
        for (int c = 0; c < GRID_COLS; c++) {
            if (c < GRID_COLS - 1) {
                float diff = liveGrid[r][c] - liveGrid[r][c+1];
                if (diff < 0) diff = -diff;
                if (diff > 10.0f) {
                    cout << "  [BOUNDARY] Between [" << r << "][" << c << "] and ["
                         << r << "][" << c+1 << "] diff=" << diff << "C\n";
                    found = true;
                }
            }
            if (r < GRID_ROWS - 1) {
                float diff = liveGrid[r][c] - liveGrid[r+1][c];
                if (diff < 0) diff = -diff;
                if (diff > 10.0f) {
                    cout << "  [BOUNDARY] Between [" << r << "][" << c << "] and ["
                         << r+1 << "][" << c << "] diff=" << diff << "C\n";
                    found = true;
                }
            }
        }
    }

    if (!found)
        cout << "  [OK] No sharp boundaries detected.\n";
}

void ArrayLayer::displayZoneConditions() const {
    cout << "  [ZONES] Current Zone Condition Summary\n";
    divider();
    cout << "  Zone | Temp   | Smoke  | Humidity | FireRisk | Anomaly\n";
    divider();

    for (int i = 0; i < MAX_ZONES; i++) {
        const ZoneCondition& z = zoneConditions[i];
        cout << "  Z" << z.zoneID
             << "   | " << z.temperature << "C"
             << "  | " << z.smokeLevel
             << "    | " << z.humidity << "%"
             << "     | " << (z.fireRisk ? "YES" : "NO")
             << "      | " << (z.anomaly ? "YES" : "NO") << "\n";
    }
}

float ArrayLayer::getTemperature(int zoneID) const {
    if (zoneID < 1 || zoneID > MAX_ZONES) return 0.0f;
    return zoneConditions[zoneID - 1].temperature;
}

float ArrayLayer::getSmokeLevel(int zoneID) const {
    if (zoneID < 1 || zoneID > MAX_ZONES) return 0.0f;
    return zoneConditions[zoneID - 1].smokeLevel;
}

float ArrayLayer::getHumidity(int zoneID) const {
    if (zoneID < 1 || zoneID > MAX_ZONES) return 0.0f;
    return zoneConditions[zoneID - 1].humidity;
}

bool ArrayLayer::getFireRisk(int zoneID) const {
    if (zoneID < 1 || zoneID > MAX_ZONES) return false;
    return zoneConditions[zoneID - 1].fireRisk;
}

float ArrayLayer::getBaselineTemp(int zoneID) const {
    if (zoneID < 1 || zoneID > MAX_ZONES) return 25.0f;
    return baselineTemp[zoneID - 1];
}

int ArrayLayer::getStreamCount() const {
    return streamCount;
}

const SensorReading* ArrayLayer::getLatestReading(int zoneID) const {
    int total = streamCount < MAX_READINGS ? streamCount : MAX_READINGS;
    for (int i = total - 1; i >= 0; i--) {
        if (sensorStream[i].zoneID == zoneID && sensorStream[i].isValid)
            return &sensorStream[i];
    }
    return nullptr;
}

void ArrayLayer::setHumidity(int zoneID, float humidity) {
    if (zoneID < 1 || zoneID > MAX_ZONES) return;
    zoneConditions[zoneID - 1].humidity = humidity;
}

void ArrayLayer::injectReading(int zoneID, float temp, float smoke, float wind) {
    addSensorReading(zoneID, temp, smoke, wind);
}