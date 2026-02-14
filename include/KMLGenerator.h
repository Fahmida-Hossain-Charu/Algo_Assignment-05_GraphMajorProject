#pragma once
#include "Graph.h"
#include "Router.h"
#include <string>
#include <vector>
#include <fstream>

class KMLGenerator
{
public:
    static bool generateKML(const std::vector<RouteSegment> &route,
                            const std::string &filename,
                            const std::string &route_name = "Route");
    static std::string generateTextDescription(
        const std::vector<RouteSegment> &route,
        int problem_num,
        const Coord &source,
        const Coord &dest,
        double start_time = 0,
        double deadline = 0);

private:
    static void writeKMLHeader(std::ofstream &file);
    static void writeCoordinates(std::ofstream &file,
                                 const std::vector<Coord> &coords);
    static void writeKMLFooter(std::ofstream &file);
    static std::string getColorForMode(TransportMode mode);
};