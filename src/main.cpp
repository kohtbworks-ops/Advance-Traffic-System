#include "crow_all.h"
#include "Traffic/RoadNetwork.hpp"
#include <thread>
#include <chrono>
#include <sstream>
#include <memory>
#include <vector>

// Global pointer to the city infrastructure
auto city = std::make_shared<RoadNetwork>();

// Background Simulation Engine: Adaptive Logic
void intelligentSimulation() {
    while (true) {
        for (auto const& [id, light] : city->getSignals()) {
            // 1. Random inflow of cars
            if (rand() % 4 == 0) city->addTraffic(id, "V_" + std::to_string(id));
            
            // 2. Adaptive Pressure Logic
            double pressure = light->getCongestionDelay();
            if (pressure > 10.0 && light->getStatus() == RED) {
                city->updateLights(id, GREEN);
            } else if (pressure == 0 && light->getStatus() == GREEN) {
                city->updateLights(id, RED);
            }
            
            // 3. Process the queue
            light->processTraffic();
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(800));
    }
}

int main() {
    crow::SimpleApp app;

    // --- SETUP CITY GRID (3x3) ---
    for(int i = 1; i <= 9; ++i) city->addIntersection(i);
    
    // Add some roads with names
    city->addRoad(1, 2, 5.0, "Broadway");
    city->addRoad(2, 3, 4.0, "Main St");
    city->addRoad(3, 6, 6.0, "Oak Ave");
    city->addRoad(6, 9, 3.0, "Expressway");
    city->addRoad(1, 4, 8.0, "Industrial Way");
    city->addRoad(4, 7, 7.0, "Sunset Blvd");
    city->addRoad(7, 8, 2.0, "Park Lane");
    city->addRoad(8, 9, 4.0, "Highland Dr");

    // Start Simulation Thread
    std::thread simulationThread(intelligentSimulation);
    simulationThread.detach();

    // --- DASHBOARD ROUTE ---
    CROW_ROUTE(app, "/")([&]() {
        std::stringstream ss;
        ss << R"(
            <html>
            <head>
                <title>Advanced Traffic OS</title>
                <style>
                    body { background: #0f172a; color: white; font-family: 'Segoe UI', sans-serif; padding: 30px; }
                    .grid { display: grid; grid-template-columns: repeat(3, 1fr); gap: 20px; max-width: 1000px; margin: auto; }
                    .cell { background: #1e293b; padding: 20px; border-radius: 12px; border-left: 5px solid #3b82f6; box-shadow: 0 4px 6px rgba(0,0,0,0.3); }
                    .RED { color: #ef4444; } .GREEN { color: #22c55e; }
                    .emergency-panel { 
                        max-width: 1000px; margin: 40px auto; padding: 30px; 
                        background: #1a202c; border-radius: 15px; border: 2px solid #e74c3c; text-align: center;
                    }
                    .btn-dispatch {
                        background: #e74c3c; color: white; border: none; padding: 15px 40px;
                        font-size: 18px; font-weight: bold; border-radius: 8px; cursor: pointer;
                        transition: 0.3s; box-shadow: 0 0 15px rgba(231, 76, 60, 0.4);
                    }
                    .btn-dispatch:hover { background: #c0392b; transform: scale(1.05); }
                    h1, h2 { text-align: center; color: #3b82f6; }
                </style>
                <script>
                    setInterval(() => { location.reload(); }, 1200);
                    function sendAmbulance() {
                        fetch('/emergency/1/9', { method: 'POST' })
                        .then(response => {
                            if(response.ok) alert('EMERGENCY GREEN CORRIDOR ACTIVATED: Path 1 to 9 Cleared!');
                        });
                    }
                </script>
            </head>
            <body>
                <h1>Advanced Traffic Control</h1>
                <div class='grid'>
        )";

        // Render Intersection Cards
        for (auto const& [id, light] : city->getSignals()) {
            std::string status = light->getStatusString();
            ss << "<div class='cell'>"
               << "<h3>Node " << id << "</h3>"
               << "Status: <b class='" << status << "'>" << status << "</b><br>"
               << "Queue: <strong>" << light->getQueueSize() << "</strong> cars"
               << "</div>";
        }

        // Add Emergency Panel and Dispatch Button
        ss << R"(
                </div> <div class='emergency-panel'>
                    <h2>Emergency Response System</h2>
                    <button class='btn-dispatch' onclick='sendAmbulance()'>DISPATCH AMBULANCE</button>
                </div>

                <div style='text-align:center; margin-top:20px; color:#64748b;'>
                    <p>Adaptive Logic Active: Lights prioritize high-pressure nodes automatically.</p>
                </div>
            </body>
            </html>
        )";

        return ss.str();
    });

    // --- EMERGENCY API ROUTE ---
    CROW_ROUTE(app, "/emergency/<int>/<int>").methods("POST"_method)([](int start, int end) {
        city->clearEmergencyPath(start, end);
        return crow::response(200);
    });

    // --- DIJKSTRA PATH ROUTE (API) ---
    CROW_ROUTE(app, "/path/<int>/<int>")([](int start, int end) {
        auto path = city->findShortestPath(start, end);
        std::stringstream ss;
        for(size_t i=0; i<path.size(); ++i) {
            ss << path[i] << (i == path.size()-1 ? "" : " -> ");
        }
        return ss.str();
    });

    app.port(9000).multithreaded().run();
}