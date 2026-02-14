#pragma once
#include "Graph.h"
#include <string>

namespace Utils
{
    double timeToMinutes(const std::string &time_str);
    std::string minutesToTime(double minutes);
    double calculateDistance(const Coord &c1, const Coord &c2);
    double haversineDistance(const Coord &c1, const Coord &c2);
    Coord closestPointOnSegment(const Coord &p, const Coord &a, const Coord &b);
    std::string formatDouble(double value, int precision = 2);
    bool isWithinOperatingHours(double time_minutes, int start_hour, int end_hour);
}