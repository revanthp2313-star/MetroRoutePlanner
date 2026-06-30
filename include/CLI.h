#pragma once

#include "Graph.h"
#include "RoutingEngine.h"
#include <string>

using namespace std;

class CLI {
private:
  Graph &graph;
  RoutingEngine &engine;

  void printMenu() const;
  void handleFindPath();
  void handleFindNearby();
  void handleStationManagement();
  void printRouteResult(const RouteResult &result) const;

  int getIntInput(const string &prompt) const;
  double getDoubleInput(const string &prompt) const;
  string getStringInput(const string &prompt) const;

public:
  CLI(Graph &metroGraph, RoutingEngine &e);
  void start();
};
