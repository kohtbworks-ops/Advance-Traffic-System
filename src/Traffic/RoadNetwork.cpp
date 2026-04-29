#include "Traffic/RoadNetwork.hpp"
#include <queue>
#include <algorithm>
#include <limits>

RoadNetwork::RoadNetwork() {}

RoadNetwork::~RoadNetwork() {
    // Clean up dynamically allocated TrafficLight objects
    for (auto& pair : signals) {
        delete pair.second;
    }
}

void RoadNetwork::addIntersection(int id) {
    if (signals.find(id) == signals.end()) {
        signals[id] = new TrafficLight(id);
    }
}

void RoadNetwork::addRoad(int u, int v, double baseTime, std::string name) {
    // Ensure the intersections exist before adding a road between them
    addIntersection(u);
    addIntersection(v);
    
    // Add a directed road from u to v
    adjList[u].emplace_back(u, v, baseTime, name);
}

void RoadNetwork::toggleRoadBlock(int u, int v) {
    if (adjList.count(u)) {
        for (auto& road : adjList[u]) {
            if (road.to == v) {
                road.isBlocked = !road.isBlocked;
            }
        }
    }
}

void RoadNetwork::setSpeedLimit(int u, int v, double newLimit) {
    if (adjList.count(u)) {
        for (auto& road : adjList[u]) {
            if (road.to == v) {
                road.currentSpeedLimit = newLimit;
            }
        }
    }
}

void RoadNetwork::addTraffic(int id, std::string vID) {
    if (signals.count(id)) {
        signals[id]->addVehicle(vID);
    }
}

void RoadNetwork::updateLights(int id, LightColor color) {
    if (signals.count(id)) {
        signals[id]->changeLight(color);
    }
}
void RoadNetwork::clearEmergencyPath(int start, int end) {
    // 1. Find the path the ambulance will take
    std::vector<int> path = findShortestPath(start, end);
    
    // 2. Force every intersection on that path to GREEN
    for (int nodeID : path) {
        if (signals.count(nodeID)) {
            // We bypass standard pressure logic
            signals[nodeID]->changeLight(GREEN);
            
            // Advanced: Clear the queue immediately to simulate cars pulling over
            for(int i = 0; i < 5; ++i) { 
                signals[nodeID]->processTraffic(); 
            }
        }
    }
}

std::vector<int> RoadNetwork::findShortestPath(int start, int end) {
    // Use a large value for infinity
    const double INF = std::numeric_limits<double>::max();
    
    std::map<int, double> dist;
    std::map<int, int> parent;

    // Initialize all distances to infinity
    for (auto const& [id, light] : signals) {
        dist[id] = INF;
        parent[id] = -1;
    }

    // Min-priority queue for Dijkstra (distance, node_id)
    using pdi = std::pair<double, int>;
    std::priority_queue<pdi, std::vector<pdi>, std::greater<pdi>> pq;

    // Starting point
    if (dist.find(start) == dist.end()) return {}; // Start node doesn't exist
    
    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        double d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        // Standard Dijkstra optimization
        if (d > dist[u]) continue;

        // Stop if we reached the destination
        if (u == end) break;

        // Check all roads leaving intersection u
        if (adjList.count(u)) {
            for (auto& road : adjList[u]) {
                // If road is blocked, getTravelTime returns a massive weight (1e9)
                // We also factor in the congestion delay from the destination's traffic light
                double congestion = signals[road.to]->getCongestionDelay();
                double weight = road.getTravelTime(congestion);

                if (dist[u] + weight < dist[road.to]) {
                    dist[road.to] = dist[u] + weight;
                    parent[road.to] = u;
                    pq.push({dist[road.to], road.to});
                }
            }
        }
    }

    // Reconstruct path from parent pointers
    std::vector<int> path;
    if (dist[end] == INF) return {}; // No path found (e.g., road blocks)

    for (int v = end; v != -1; v = parent[v]) {
        path.push_back(v);
        if (v == start) break;
    }
    
    std::reverse(path.begin(), path.end());
    return path;
}