#pragma once

#include "Graph.h"
#include <string>
#include <vector>

using namespace std;

struct RouteResult {
  vector<int> path;
  double totalDistance;
  double totalTime;
  double fare;

  RouteResult() : totalDistance(0.0), totalTime(0.0), fare(0.0) {}
};

class RoutingEngine {
private:
  const Graph &graph;

  double calculateHeuristic(int currentStation, int nextStation) const; 
  void calculatePathStats(
      RouteResult &result) const; 

public:
  RoutingEngine(const Graph &metroGraph);

  RouteResult findShortestPathBFS(int src, int dest) const; 
  RouteResult findShortestPathDijkstra(int src, int dest,
                                       bool optimizeForTime = false) const;
  RouteResult findShortestPathAStar(int src, int dest) const;
  RouteResult findShortestPathBidirectionalBFS(int src,
                                               int dest) const; 

  void computeAllPairsShortestPathFloydWarshall() const;

  vector<Station> findNearbyStations(double x, double y,
                                          double radius) const;
  double estimateFare(const vector<int> &path) const;
};
