#include "../include/CLI.h"
#include <iostream>
#include <limits>

using namespace std;

CLI::CLI(Graph &metroGraph, RoutingEngine &e) : graph(metroGraph), engine(e) {}

void CLI::printMenu() const {
  cout << "\n=== Metro Route Planner ===\n";
  cout << "1. Print Network\n";
  cout << "2. Find Route\n";
  cout << "3. Find Nearby Stations\n";
  cout << "4. Station Management\n";
  cout << "5. Exit\n";
  cout << "===========================\n";
}

int CLI::getIntInput(const string &prompt) const {
  int value;
  cout << prompt;
  while (!(cin >> value)) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input. " << prompt;
  }
  return value;
}

double CLI::getDoubleInput(const string &prompt) const {
  double value;
  cout << prompt;
  while (!(cin >> value)) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input. " << prompt;
  }
  return value;
}

string CLI::getStringInput(const string &prompt) const {
  string value;
  cout << prompt;
  cin >> ws;
  getline(cin, value);
  return value;
}

void CLI::printRouteResult(const RouteResult &result) const {
  if (result.path.empty()) {
    cout << "No route found between the specified stations.\n";
    return;
  }

  cout << "\n--- Route Info ---\n";
  cout << "Path: ";
  for (size_t i = 0; i < result.path.size(); ++i) {
    cout << graph.getStation(result.path[i]).name;
    if (i < result.path.size() - 1) {
      cout << " -> ";
    }
  }
  cout << "\n";
  cout << "Total Stops: " << result.path.size() - 1 << "\n";
  cout << "Total Distance: " << result.totalDistance << "\n";
  cout << "Estimated Time: " << result.totalTime << " mins\n";
  cout << "Estimated Fare: $" << result.fare << "\n";
  cout << "------------------\n";
}

void CLI::handleFindPath() {
  int src = getIntInput("Enter source station ID: ");
  int dest = getIntInput("Enter destination station ID: ");

  if (!graph.stationExists(src) || !graph.stationExists(dest)) {
    cout << "Invalid station ID(s).\n";
    return;
  }

  cout << "\nAlgorithms:\n";
  cout << "1. BFS (Minimum Stops)\n";
  cout << "2. Dijkstra (Shortest Distance)\n";
  cout << "3. Dijkstra (Minimum Time)\n";
  cout << "4. A* Search (Shortest Distance)\n";
  cout << "5. Bidirectional BFS (Minimum Stops)\n";

  int choice = getIntInput("Choose algorithm: ");
  RouteResult result;

  switch (choice) {
  case 1:
    result = engine.findShortestPathBFS(src, dest);
    break;
  case 2:
    result = engine.findShortestPathDijkstra(src, dest, false);
    break;
  case 3:
    result = engine.findShortestPathDijkstra(src, dest, true);
    break;
  case 4:
    result = engine.findShortestPathAStar(src, dest);
    break;
  case 5:
    result = engine.findShortestPathBidirectionalBFS(src, dest);
    break;
  default:
    cout << "Invalid choice.\n";
    return;
  }

  printRouteResult(result);
}

void CLI::handleFindNearby() {
  double x = getDoubleInput("Enter X coordinate: ");
  double y = getDoubleInput("Enter Y coordinate: ");
  double r = getDoubleInput("Enter radius: ");

  auto nearby = engine.findNearbyStations(x, y, r);

  cout << "\nNearby Stations:\n";
  if (nearby.empty()) {
    cout << "None found within radius.\n";
  } else {
    for (const auto &s : nearby) {
      cout << "- " << s.name << " (ID: " << s.id << ") at (" << s.x << ", "
                << s.y << ")\n";
    }
  }
}

void CLI::handleStationManagement() {
  cout << "\n--- Station Management ---\n";
  cout << "1. Add Station\n";
  cout << "2. Add Connection (Edge)\n";
  cout << "3. Back to Main Menu\n";
  int choice = getIntInput("Enter choice: ");

  if (choice == 1) {
    int id = getIntInput("Enter new station ID: ");
    if (graph.stationExists(id)) {
      cout << "Station ID already exists.\n";
      return;
    }
    string name = getStringInput("Enter station name: ");
    double x = getDoubleInput("Enter X coordinate: ");
    double y = getDoubleInput("Enter Y coordinate: ");
    graph.addStation(id, name, x, y);
    cout << "Station added successfully.\n";
  } else if (choice == 2) {
    int src = getIntInput("Enter source station ID: ");
    int dest = getIntInput("Enter destination station ID: ");
    if (!graph.stationExists(src) || !graph.stationExists(dest)) {
      cout << "One or both stations do not exist.\n";
      return;
    }
    double distances = getDoubleInput("Enter distance: ");
    double time = getDoubleInput("Enter time (mins): ");
    string line = getStringInput("Enter line name: ");
    int bidir = getIntInput("Is it bidirectional? (1 for Yes, 0 for No): ");
    graph.addEdge(src, dest, distances, time, line, bidir != 0);
    cout << "Connection added successfully.\n";
  }
}

void CLI::start() {
  bool running = true;
  while (running) {
    printMenu();
    int choice = getIntInput("Enter choice: ");

    switch (choice) {
    case 1:
      graph.printNetwork();
      break;
    case 2:
      handleFindPath();
      break;
    case 3:
      handleFindNearby();
      break;
    case 4:
      handleStationManagement();
      break;
    case 5:
      running = false;
      cout << "Exiting...\n";
      break;
    default:
      cout << "Invalid choice.\n";
    }
  }
}
