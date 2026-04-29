#include "Traffic/TrafficLight.hpp"

TrafficLight::TrafficLight(int _id) : id(_id), status(RED) {}

void TrafficLight::addVehicle(std::string vehicleID) {
    std::lock_guard<std::mutex> lock(mtx);
    vehicleQueue.push(vehicleID);
}

void TrafficLight::processTraffic() {
    std::lock_guard<std::mutex> lock(mtx);
    if (status == GREEN && !vehicleQueue.empty()) {
        int departed = 0;
        while(departed < 3 && !vehicleQueue.empty()) {
            vehicleQueue.pop();
            departed++;
        }
    }
}

void TrafficLight::changeLight(LightColor newColor) {
    std::lock_guard<std::mutex> lock(mtx);
    status = newColor;
}

double TrafficLight::getCongestionDelay() const {
    std::lock_guard<std::mutex> lock(mtx);
    return vehicleQueue.size() * 1.5; // Dynamic weight for Dijkstra
}

int TrafficLight::getQueueSize() const {
    std::lock_guard<std::mutex> lock(mtx);
    return vehicleQueue.size();
}

std::string TrafficLight::getStatusString() const {
    std::lock_guard<std::mutex> lock(mtx);
    if (status == GREEN) return "GREEN";
    if (status == RED) return "RED";
    return "YELLOW";
}

LightColor TrafficLight::getStatus() const {
    std::lock_guard<std::mutex> lock(mtx);
    return status;
}

double TrafficLight::getPressureScore() const {
    std::lock_guard<std::mutex> lock(mtx);
    // Pressure = (Number of cars) * (Wait Time Multiplier)
    // In a real system, you'd track how long the first car has been waiting.
    return vehicleQueue.size() * 1.2; 
}