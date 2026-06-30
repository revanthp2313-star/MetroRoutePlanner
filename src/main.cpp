#include "../include/CLI.h"
#include "../include/Graph.h"
#include "../include/RoutingEngine.h"

using namespace std;

#include <fstream>
#include <sstream>
#include <iostream>

void loadGraphFromCSV(Graph& graph) {
    std::ifstream stationsFile("data/stations.csv");
    std::string line;
    if (stationsFile.is_open()) {
        std::getline(stationsFile, line); 
        while (std::getline(stationsFile, line)) {
            std::stringstream ss(line);
            std::string idStr, name, xStr, yStr;
            std::getline(ss, idStr, ',');
            std::getline(ss, name, ',');
            std::getline(ss, xStr, ',');
            std::getline(ss, yStr, ',');
            if (!idStr.empty()) {
                graph.addStation(std::stoi(idStr), name, std::stod(xStr), std::stod(yStr));
            }
        }
    } else {
        std::cout << "Could not open data/stations.csv\n";
    }

    std::ifstream edgesFile("data/edges.csv");
    if (edgesFile.is_open()) {
        std::getline(edgesFile, line); 
        while (std::getline(edgesFile, line)) {
            std::stringstream ss(line);
            std::string srcStr, destStr, distStr, timeStr, lineName, bidirStr;
            std::getline(ss, srcStr, ',');
            std::getline(ss, destStr, ',');
            std::getline(ss, distStr, ',');
            std::getline(ss, timeStr, ',');
            std::getline(ss, lineName, ',');
            std::getline(ss, bidirStr, ',');
            if (!srcStr.empty()) {
                graph.addEdge(std::stoi(srcStr), std::stoi(destStr), std::stod(distStr), std::stod(timeStr), lineName, std::stoi(bidirStr) != 0);
            }
        }
    } else {
        std::cout << "Could not open data/edges.csv\n";
    }
}

int main() {
  Graph metroGraph;
  loadGraphFromCSV(metroGraph);

  RoutingEngine engine(metroGraph);

  engine.computeAllPairsShortestPathFloydWarshall();

  CLI cli(metroGraph, engine);
  cli.start();

  return 0;
}
