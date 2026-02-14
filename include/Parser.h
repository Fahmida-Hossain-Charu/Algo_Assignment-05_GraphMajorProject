#pragma once
#include "Graph.h"
#include <string>
#include <vector>

class CSVParser
{
public:
    static std::vector<std::string> split(const std::string &str, char delim);
    static Coord parseCoord(const std::string &coord_str);
    static double calculateDistance(const Coord &c1, const Coord &c2);
};

class DataLoader
{
private:
    RoadNetwork &network;
    const double CAR_COST = 20.0;
    const double METRO_COST = 5.0;
    const double BUS_COST = 7.0;
    const double CAR_SPEED = 30.0;
    const double METRO_SPEED = 30.0;
    const double BUS_SPEED = 30.0;
    const double WALK_SPEED = 2.0;
    const double WALK_COST = 0.0;

public:
    DataLoader(RoadNetwork &net) : network(net) {}
    bool loadRoadmap(const std::string &filename);
    bool loadTransitRoute(const std::string &filename, TransportMode mode);
    void addPath(const std::vector<Coord> &coords, TransportMode mode,
                 const std::string &route_name = "");
    void addWalkingEdge(int from_node, const Coord &to_coord);
};