#include "../include/RoutingEngine.h"
#include <queue>
#include <cmath>
#include <limits>
#include <algorithm>
#include <iostream>
#include <unordered_set>

using namespace std;

RoutingEngine::RoutingEngine(const Graph& metroGraph) : graph(metroGraph) {}

void RoutingEngine::calculatePathStats(RouteResult& result) const {
    result.totalDistance = 0.0;
    result.totalTime = 0.0;

    for (size_t i = 0; i + 1 < result.path.size(); ++i) {
        int currentStation = result.path[i];
        int nextStation = result.path[i + 1];

        for (const auto& edge : graph.getNeighbors(currentStation)) {
            if (edge.destId == nextStation) {
                result.totalDistance += edge.distance;
                result.totalTime += edge.time;
                break;
            }
        }
    }

    result.fare = estimateFare(result.path);
}

double RoutingEngine::estimateFare(const vector<int>& path) const {
    if (path.size() < 2) return 0.0;

    double baseFare = 2.0;
    double perStation = 0.5;

    return baseFare + ((path.size() - 1) * perStation);
}

double RoutingEngine::calculateHeuristic(int currentStation, int nextStation) const {
    Station stationA = graph.getStation(currentStation);
    Station stationB = graph.getStation(nextStation);

    return sqrt(pow(stationA.x - stationB.x, 2) + pow(stationA.y - stationB.y, 2));
}

RouteResult RoutingEngine::findShortestPathBFS(int src, int dest) const {
    RouteResult result;
    if (!graph.stationExists(src) || !graph.stationExists(dest)) return result;

    queue<int> searchQueue;
    unordered_map<int, int> previousStation;
    unordered_set<int> visited;

    searchQueue.push(src);
    visited.insert(src);
    previousStation[src] = -1;

    bool found = false;

    while (!searchQueue.empty()) {
        int currentStation = searchQueue.front();
        searchQueue.pop();

        if (currentStation == dest) {
            found = true;
            break;
        }

        for (const auto& edge : graph.getNeighbors(currentStation)) {
            if (visited.find(edge.destId) == visited.end()) {
                visited.insert(edge.destId);
                previousStation[edge.destId] = currentStation;
                searchQueue.push(edge.destId);
            }
        }
    }

    if (found) {
        int currentPathNode = dest;
        while (currentPathNode != -1) {
            result.path.push_back(currentPathNode);
            currentPathNode = previousStation[currentPathNode];
        }
        reverse(result.path.begin(), result.path.end());
        calculatePathStats(result);
    }

    return result;
}

RouteResult RoutingEngine::findShortestPathDijkstra(int src, int dest, bool optimizeForTime) const {
    RouteResult result;
    if (!graph.stationExists(src) || !graph.stationExists(dest)) return result;

    using pii = pair<double, int>;
    priority_queue<pii, vector<pii>, greater<pii>> priorityQueue;

    unordered_map<int, double> distances;
    unordered_map<int, int> previousStation;

    for (const auto& pair : graph.getStations()) {
        distances[pair.first] = numeric_limits<double>::infinity();
    }

    priorityQueue.push({0.0, src});
    distances[src] = 0.0;
    previousStation[src] = -1;

    while (!priorityQueue.empty()) {
        int currentStation = priorityQueue.top().second;
        double currentDist = priorityQueue.top().first;
        priorityQueue.pop();

        if (currentDist > distances[currentStation]) continue;
        if (currentStation == dest) break;

        for (const auto& edge : graph.getNeighbors(currentStation)) {
            double weight = optimizeForTime ? edge.time : edge.distance;

            if (distances[currentStation] + weight < distances[edge.destId]) {
                distances[edge.destId] = distances[currentStation] + weight;
                previousStation[edge.destId] = currentStation;
                priorityQueue.push({distances[edge.destId], edge.destId});
            }
        }
    }

    if (distances[dest] != numeric_limits<double>::infinity()) {
        int currentPathNode = dest;
        while (currentPathNode != -1) {
            result.path.push_back(currentPathNode);
            currentPathNode = previousStation[currentPathNode];
        }
        reverse(result.path.begin(), result.path.end());
        calculatePathStats(result);
    }

    return result;
}

RouteResult RoutingEngine::findShortestPathAStar(int src, int dest) const {
    RouteResult result;
    if (!graph.stationExists(src) || !graph.stationExists(dest)) return result;

    using pii = pair<double, int>;
    priority_queue<pii, vector<pii>, greater<pii>> priorityQueue;

    unordered_map<int, double> gScore; 
    unordered_map<int, int> previousStation;

    for (const auto& pair : graph.getStations()) {
        gScore[pair.first] = numeric_limits<double>::infinity();
    }

    gScore[src] = 0.0;
    previousStation[src] = -1;
    priorityQueue.push({calculateHeuristic(src, dest), src});

    while (!priorityQueue.empty()) {
        int currentStation = priorityQueue.top().second;
        priorityQueue.pop();

        if (currentStation == dest) break;

        for (const auto& edge : graph.getNeighbors(currentStation)) {
            double tentativeGScore = gScore[currentStation] + edge.distance;

            if (tentativeGScore < gScore[edge.destId]) {
                previousStation[edge.destId] = currentStation;
                gScore[edge.destId] = tentativeGScore;
                double fScore = tentativeGScore + calculateHeuristic(edge.destId, dest);
                priorityQueue.push({fScore, edge.destId});
            }
        }
    }

    if (gScore[dest] != numeric_limits<double>::infinity()) {
        int currentPathNode = dest;
        while (currentPathNode != -1) {
            result.path.push_back(currentPathNode);
            currentPathNode = previousStation[currentPathNode];
        }
        reverse(result.path.begin(), result.path.end());
        calculatePathStats(result);
    }

    return result;
}

RouteResult RoutingEngine::findShortestPathBidirectionalBFS(int src, int dest) const {
    RouteResult result;
    if (!graph.stationExists(src) || !graph.stationExists(dest)) return result;
    if (src == dest) {
        result.path.push_back(src);
        return result;
    }

    queue<int> forwardQueue, backwardQueue;
    unordered_map<int, int> forwardParents, backwardParents;
    unordered_set<int> forwardVisited, backwardVisited;

    forwardQueue.push(src);
    forwardVisited.insert(src);
    forwardParents[src] = -1;

    backwardQueue.push(dest);
    backwardVisited.insert(dest);
    backwardParents[dest] = -1;

    int intersection = -1;

    while (!forwardQueue.empty() && !backwardQueue.empty()) {

        int currentStation = forwardQueue.front();
        forwardQueue.pop();

        for (const auto& edge : graph.getNeighbors(currentStation)) {
            if (forwardVisited.find(edge.destId) == forwardVisited.end()) {
                forwardVisited.insert(edge.destId);
                forwardParents[edge.destId] = currentStation;
                forwardQueue.push(edge.destId);
            }
            if (backwardVisited.find(edge.destId) != backwardVisited.end()) {
                intersection = edge.destId;
                break;
            }
        }
        if (intersection != -1) break;

        int nextStation = backwardQueue.front();
        backwardQueue.pop();

        for (const auto& edge : graph.getNeighbors(nextStation)) {
            if (backwardVisited.find(edge.destId) == backwardVisited.end()) {
                backwardVisited.insert(edge.destId);
                backwardParents[edge.destId] = nextStation;
                backwardQueue.push(edge.destId);
            }
            if (forwardVisited.find(edge.destId) != forwardVisited.end()) {
                intersection = edge.destId;
                break;
            }
        }
        if (intersection != -1) break;
    }

    if (intersection != -1) {

        vector<int> pathFwd;
        int currentPathNode = intersection;
        while (currentPathNode != -1) {
            pathFwd.push_back(currentPathNode);
            currentPathNode = forwardParents[currentPathNode];
        }
        reverse(pathFwd.begin(), pathFwd.end());

        vector<int> pathBwd;
        currentPathNode = backwardParents[intersection];
        while (currentPathNode != -1) {
            pathBwd.push_back(currentPathNode);
            currentPathNode = backwardParents[currentPathNode];
        }

        result.path = pathFwd;
        result.path.insert(result.path.end(), pathBwd.begin(), pathBwd.end());
        calculatePathStats(result);
    }

    return result;
}

void RoutingEngine::computeAllPairsShortestPathFloydWarshall() const {
    const auto& stations = graph.getStations();
    int maxId = 0;
    for (const auto& pair : stations) {
        maxId = max(maxId, pair.first);
    }
    int n = maxId + 1;

    vector<vector<double>> distances(n, vector<double>(n, numeric_limits<double>::infinity()));

    for (const auto& pair : stations) {
        distances[pair.first][pair.first] = 0.0;
        for (const auto& edge : graph.getNeighbors(pair.first)) {
            distances[pair.first][edge.destId] = edge.distance;
        }
    }

    for (int k = 0; k < n; ++k) {
        if (!graph.stationExists(k)) continue;
        for (int i = 0; i < n; ++i) {
            if (!graph.stationExists(i)) continue;
            for (int j = 0; j < n; ++j) {
                if (!graph.stationExists(j)) continue;
                if (distances[i][k] != numeric_limits<double>::infinity() && 
                    distances[k][j] != numeric_limits<double>::infinity() &&
                    distances[i][k] + distances[k][j] < distances[i][j]) {
                    distances[i][j] = distances[i][k] + distances[k][j];
                }
            }
        }
    }

    cout << "Floyd-Warshall computation complete for " << stations.size() << " stations.\n";

}

vector<Station> RoutingEngine::findNearbyStations(double x, double y, double radius) const {
    vector<Station> nearby;
    for (const auto& pair : graph.getStations()) {
        Station s = pair.second;
        double distances = sqrt(pow(s.x - x, 2) + pow(s.y - y, 2));
        if (distances <= radius) {
            nearby.push_back(s);
        }
    }
    return nearby;
}
