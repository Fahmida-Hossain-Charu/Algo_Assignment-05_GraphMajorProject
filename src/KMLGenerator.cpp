#include "KMLGenerator.h"
#include <bits/stdc++.h>
using namespace std;

bool KMLGenerator::generateKML(const vector<RouteSegment> &route,
                               const string &filename,
                               const string &route_name)
{
    ofstream file(filename);
    if (!file.is_open())
        return false;

    file << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    file << "<kml xmlns=\"http://earth.google.com/kml/2.1\">\n";
    file << "<Document>\n";
    file << "<Placemark>\n";
    file << "<name>" << route_name << "</name>\n";
    file << "<LineString>\n";
    file << "<tessellate>1</tessellate>\n";
    file << "<coordinates>\n";

    if (route.size() > 0)
    {
        // Debug - shows what values we have
        cout << "KML Debug - First point: lon=" << route[0].start.lon
             << " lat=" << route[0].start.lat << endl;

        // FIXED: Swap the order because your data has lat/lon swapped
        // KML wants lon,lat but your data has lat in lon field
        file << route[0].start.lat << "," << route[0].start.lon << ",0\n";

        for (const auto &segment : route)
        {
            file << segment.end.lat << "," << segment.end.lon << ",0\n";
        }
    }

    file << "</coordinates>\n";
    file << "</LineString>\n";
    file << "</Placemark>\n";
    file << "</Document>\n";
    file << "</kml>\n";

    file.close();
    return true;
}

string KMLGenerator::generateTextDescription(
    const vector<RouteSegment> &route,
    int problem_num,
    const Coord &source,
    const Coord &dest,
    double start_time,
    double deadline)
{
    stringstream ss;

    ss << "Problem No: " << problem_num << "\n";
    ss << "Source: (" << source.lat << ", " << source.lon << ")\n";
    ss << "Destination: (" << dest.lat << ", " << dest.lon << ")\n";

    if (start_time > 0)
    {
        int h = (int)start_time / 60;
        int m = (int)start_time % 60;
        string ampm = "AM";
        if (h >= 12)
        {
            ampm = "PM";
            if (h > 12)
                h -= 12;
        }
        if (h == 0)
            h = 12;

        ss << "Starting time at source: " << h << ":"
           << (m < 10 ? "0" : "") << m << " " << ampm << "\n";
    }

    if (deadline > 0)
    {
        int h = (int)deadline / 60;
        int m = (int)deadline % 60;
        string ampm = "AM";
        if (h >= 12)
        {
            ampm = "PM";
            if (h > 12)
                h -= 12;
        }
        if (h == 0)
            h = 12;

        ss << "Destination reaching time: " << h << ":"
           << (m < 10 ? "0" : "") << m << " " << ampm << "\n";
    }

    ss << "\n";

    double current = start_time;
    double total = 0;

    for (int i = 0; i < route.size(); i++)
    {
        const RouteSegment &seg = route[i];

        double speed = 30.0;
        if (seg.mode == TransportMode::WALK)
            speed = 2.0;
        double travel = (seg.distance / speed) * 60.0;

        int h1 = (int)current / 60;
        int m1 = (int)current % 60;
        string ampm1 = "AM";
        if (h1 >= 12)
        {
            ampm1 = "PM";
            if (h1 > 12)
                h1 -= 12;
        }
        if (h1 == 0)
            h1 = 12;

        double end = current + travel;
        int h2 = (int)end / 60;
        int m2 = (int)end % 60;
        string ampm2 = "AM";
        if (h2 >= 12)
        {
            ampm2 = "PM";
            if (h2 > 12)
                h2 -= 12;
        }
        if (h2 == 0)
            h2 = 12;

        ss << h1 << ":" << (m1 < 10 ? "0" : "") << m1 << " " << ampm1 << " - "
           << h2 << ":" << (m2 < 10 ? "0" : "") << m2 << " " << ampm2 << ", ";

        ss << "Cost: " << fixed << setprecision(2) << seg.cost << ": ";

        if (seg.mode == TransportMode::WALK)
            ss << "Walk";
        else if (seg.mode == TransportMode::CAR)
            ss << "Drive";
        else if (seg.mode == TransportMode::METRO)
            ss << "Ride Metro";
        else if (seg.mode == TransportMode::BUS_BIKOLPO)
            ss << "Ride Bikolpo Bus";
        else if (seg.mode == TransportMode::BUS_UTTARA)
            ss << "Ride Uttara Bus";

        ss << " from (" << seg.start.lat << ", " << seg.start.lon
           << ") to (" << seg.end.lat << ", " << seg.end.lon << ")\n";

        current = end;
        total += seg.cost;
    }

    ss << "\nTotal cost: " << fixed << setprecision(2) << total << "\n";

    int total_min = (int)(current - start_time);
    ss << "Total time: " << total_min << " minutes\n";

    return ss.str();
}