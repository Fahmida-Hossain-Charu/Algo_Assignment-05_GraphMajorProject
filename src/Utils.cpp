#include "Utils.h"
#include <bits/stdc++.h>
using namespace std;

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

double Utils::timeToMinutes(const string &time_str)
{
    int hour, minute;
    char colon;
    string period;
    stringstream ss(time_str);

    ss >> hour >> colon >> minute >> period;

    if (period == "PM" && hour != 12)
        hour += 12;
    if (period == "AM" && hour == 12)
        hour = 0;

    return hour * 60.0 + minute;
}

string Utils::minutesToTime(double minutes)
{
    int total_minutes = static_cast<int>(minutes);
    int hour = (total_minutes / 60) % 24;
    int minute = total_minutes % 60;

    string period = (hour < 12) ? "AM" : "PM";
    if (hour > 12)
        hour -= 12;
    if (hour == 0)
        hour = 12;

    stringstream ss;
    ss << hour << ":" << setfill('0') << setw(2) << minute << " " << period;
    return ss.str();
}

double Utils::calculateDistance(const Coord &c1, const Coord &c2)
{
    double dx = c1.lat - c2.lat;
    double dy = c1.lon - c2.lon;
    return sqrt(dx * dx + dy * dy);
}

double Utils::haversineDistance(const Coord &c1, const Coord &c2)
{
    const double R = 6371.0;
    double lat1 = c1.lat * M_PI / 180.0;
    double lon1 = c1.lon * M_PI / 180.0;
    double lat2 = c2.lat * M_PI / 180.0;
    double lon2 = c2.lon * M_PI / 180.0;

    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;

    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1) * cos(lat2) *
                   sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return R * c;
}

Coord Utils::closestPointOnSegment(const Coord &p, const Coord &a, const Coord &b)
{
    double ax = a.lat, ay = a.lon;
    double bx = b.lat, by = b.lon;
    double px = p.lat, py = p.lon;

    double abx = bx - ax;
    double aby = by - ay;
    double apx = px - ax;
    double apy = py - ay;

    double ab_ap = abx * apx + aby * apy;
    double ab_ab = abx * abx + aby * aby;

    double t = ab_ap / ab_ab;
    t = max(0.0, min(1.0, t));

    Coord result;
    result.lat = ax + abx * t;
    result.lon = ay + aby * t;

    return result;
}

string Utils::formatDouble(double value, int precision)
{
    stringstream ss;
    ss << fixed << setprecision(precision) << value;
    return ss.str();
}

bool Utils::isWithinOperatingHours(double time_minutes, int start_hour, int end_hour)
{
    int hour = static_cast<int>(time_minutes / 60) % 24;
    return hour >= start_hour && hour < end_hour;
}