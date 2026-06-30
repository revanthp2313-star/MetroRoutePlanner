#include "../include/Station.h"

using namespace std;

Station::Station() : id(-1), name(""), x(0.0), y(0.0) {}

Station::Station(int id, const string &name, double x, double y)
    : id(id), name(name), x(x), y(y) {}
