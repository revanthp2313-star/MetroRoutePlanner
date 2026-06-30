#pragma once

#include <string>

using namespace std;

class Station {
public:
  int id;
  string name;
  double x; 
  double y;

  Station();
  Station(int id, const string &name, double x, double y);

  bool operator==(const Station &other) const { return id == other.id; }
};
