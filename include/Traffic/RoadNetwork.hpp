#ifndef ROADNETWORK_HPP
#define ROADNETWORK_HPP

#include <vector>
#include <map>
#include <string>
#include "Traffic/TrafficLight.hpp"

struct Road {
    int from, to;
    double baseWeight;
    double currentSpeedLimit;
    bool isBlocked;
    std::string roadName;

    Road(int f, int t, double w, std::string name) 
        : from(f), to(t), baseWeight(w), currentSpeedLimit(60.0), isBlocked(false), roadName(name) {}

    double getTravelTime(double congestionDelay) const {
        if (isBlocked) return 1e9;
        return (baseWeight + congestionDelay) * (60.0 / currentSpeedLimit);
    }
};

class RoadNetwork {
private:
    std::map<int, std::vector<Road>> adjList;
    std::map<int, TrafficLight*> signals;

public:
    RoadNetwork();
    ~RoadNetwork();

    void addIntersection(int id);
    void addRoad(int u, int v, double baseTime, std::string name);
    void addTraffic(int id, std::string vID);        // Fixed: Added declaration
    void updateLights(int id, LightColor color);    // Fixed: Added declaration
    void toggleRoadBlock(int u, int v);
    void setSpeedLimit(int u, int v, double newLimit);

    void clearEmergencyPath(int start, int end);
    
    std::vector<int> findShortestPath(int start, int end);
    std::map<int, TrafficLight*>& getSignals() { return signals; }
    std::map<int, std::vector<Road>>& getRoads() { return adjList; }
};

#endif