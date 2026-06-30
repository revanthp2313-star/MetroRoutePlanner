#pragma once

#include "Station.h"
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct Edge {
  int destId;
  double distance;
  double time;
  string lineName;

  Edge(int currentDist, double distances, double t, const string &line)
      : destId(currentDist), distance(distances), time(t), lineName(line) {}
};

class Graph {
private:
  unordered_map<int, Station> stations;
  unordered_map<int, vector<Edge>> adjList;

public:
  Graph() = default;

  void addStation(int id, const string &name, double x, double y);
  void addEdge(int src, int dest, double distance, double time,
               const string &lineName, bool bidirectional = true);

  Station getStation(int id) const;
  bool stationExists(int id) const;
  const unordered_map<int, Station> &getStations() const;
  const vector<Edge> &getNeighbors(int id) const;

  int getStationIdByName(const string &name) const;

  void printNetwork() const;
};
