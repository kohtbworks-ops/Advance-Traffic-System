#ifndef TRAFFICLIGHT_HPP
#define TRAFFICLIGHT_HPP

#include <queue>
#include <string>
#include <mutex>

enum LightColor { RED, GREEN, YELLOW };

class TrafficLight {
private:
    int id;
    LightColor status;
    std::queue<std::string> vehicleQueue;
    mutable std::mutex mtx; 

public:
    TrafficLight(int _id);
    void addVehicle(std::string vehicleID);
    void changeLight(LightColor newColor);
    void processTraffic(); 
    double getCongestionDelay() const;
    int getQueueSize() const;
    std::string getStatusString() const;
    LightColor getStatus() const; // Declaration only!
    double getPressureScore() const;
};

#endif