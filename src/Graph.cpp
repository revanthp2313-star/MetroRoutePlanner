#include "../include/Graph.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>

using namespace std;

void Graph::addStation(int id, const string &name, double x, double y) {
  if (stations.find(id) == stations.end()) {
    stations[id] = Station(id, name, x, y);

    if (adjList.find(id) == adjList.end()) {
      adjList[id] = vector<Edge>();
    }
  } else {
    cerr << "Station with ID " << id << " already exists." << endl;
  }
}

void Graph::addEdge(int src, int dest, double distance, double time,
                    const string &lineName, bool bidirectional) {
  if (stations.find(src) == stations.end() ||
      stations.find(dest) == stations.end()) {
    cerr << "Error: Source or destination station does not exist."
              << endl;
    return;
  }

  adjList[src].emplace_back(dest, distance, time, lineName);

  if (bidirectional) {
    adjList[dest].emplace_back(src, distance, time, lineName);
  }
}

Station Graph::getStation(int id) const {
  auto it = stations.find(id);
  if (it != stations.end()) {
    return it->second;
  }
  throw runtime_error("Station not found");
}

bool Graph::stationExists(int id) const {
  return stations.find(id) != stations.end();
}

const unordered_map<int, Station> &Graph::getStations() const {
  return stations;
}

const vector<Edge> &Graph::getNeighbors(int id) const {
  auto it = adjList.find(id);
  if (it != adjList.end()) {
    return it->second;
  }
  static const vector<Edge> empty;
  return empty;
}

int Graph::getStationIdByName(const string &name) const {
  string searchName = name;
  transform(searchName.begin(), searchName.end(), searchName.begin(),
                 ::tolower);

  for (const auto &pair : stations) {
    string stationName = pair.second.name;
    transform(stationName.begin(), stationName.end(), stationName.begin(), ::tolower);
    if (stationName == searchName) {
      return pair.first;
    }
  }
  return -1;
}

void Graph::printNetwork() const {
  cout << "--- Metro Network ---" << endl;
  for (const auto &pair : stations) {
    int sourceId = pair.first;
    cout << "Station " << sourceId << " (" << pair.second.name
              << ") connects to:" << endl;
    for (const auto &edge : getNeighbors(sourceId)) {
      cout << "  -> " << stations.at(edge.destId).name << " ["
                << edge.lineName << "] (Dist: " << edge.distance
                << ", Time: " << edge.time << ")" << endl;
    }
  }
  cout << "---------------------" << endl;
}
