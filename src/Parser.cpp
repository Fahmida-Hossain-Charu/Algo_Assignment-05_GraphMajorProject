#include "Parser.h"
#include <bits/stdc++.h>
using namespace std;

vector<string> CSVParser::split(const string &str, char delim)
{
    vector<string> tokens;
    string token;
    istringstream tokenStream(str);

    while (getline(tokenStream, token, delim))
    {
        tokens.push_back(token);
    }

    return tokens;
}

Coord CSVParser::parseCoord(const string &coord_str)
{
    vector<string> parts = split(coord_str, ',');
    Coord coord;

    if (parts.size() >= 2)
    {
        coord.lat = stod(parts[0]);
        coord.lon = stod(parts[1]);
    }

    return coord;
}

double CSVParser::calculateDistance(const Coord &c1, const Coord &c2)
{
    double dx = c1.lat - c2.lat;
    double dy = c1.lon - c2.lon;
    return sqrt(dx * dx + dy * dy);
}

bool DataLoader::loadRoadmap(const string &filename)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cerr << "Cannot open file: " << filename << endl;
        return false;
    }

    string line;
    while (getline(file, line))
    {
        vector<string> tokens = CSVParser::split(line, ',');

        if (tokens.size() < 5)
            continue;

        string data_type = tokens[0];
        if (data_type != "DhakaStreet")
            continue;

        vector<Coord> coords;
        for (size_t i = 1; i < tokens.size() - 2; i += 2)
        {
            if (i + 1 >= tokens.size())
                break;

            Coord coord;
            coord.lat = stod(tokens[i]);
            coord.lon = stod(tokens[i + 1]);
            coords.push_back(coord);
        }

        if (coords.size() < 2)
            continue;

        addPath(coords, TransportMode::CAR, "Road");
    }

    file.close();
    return true;
}

bool DataLoader::loadTransitRoute(const string &filename, TransportMode mode)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cerr << "Cannot open file: " << filename << endl;
        return false;
    }

    string line;
    while (getline(file, line))
    {
        vector<string> tokens = CSVParser::split(line, ',');

        if (tokens.size() < 5)
            continue;

        string transport_type = tokens[0];
        string start_name = tokens[tokens.size() - 2];
        string end_name = tokens[tokens.size() - 1];

        vector<Coord> coords;
        for (size_t i = 1; i < tokens.size() - 2; i += 2)
        {
            if (i + 1 >= tokens.size())
                break;

            Coord coord;
            coord.lat = stod(tokens[i]);
            coord.lon = stod(tokens[i + 1]);
            coords.push_back(coord);
        }

        if (coords.size() < 2)
            continue;

        string route_name = transport_type + ": " + start_name + " to " + end_name;
        addPath(coords, mode, route_name);
    }

    file.close();
    return true;
}

void DataLoader::addPath(const vector<Coord> &coords, TransportMode mode,
                         const string &route_name)
{

    double speed, cost;
    int interval = 0;
    int start_hour = 6, end_hour = 23;

    if (mode == TransportMode::CAR)
    {
        speed = CAR_SPEED;
        cost = CAR_COST;
        interval = 0;
    }
    else if (mode == TransportMode::METRO)
    {
        speed = METRO_SPEED;
        cost = METRO_COST;
        interval = 15;
    }
    else if (mode == TransportMode::BUS_BIKOLPO || mode == TransportMode::BUS_UTTARA)
    {
        speed = BUS_SPEED;
        cost = BUS_COST;
        interval = 15;
    }

    vector<int> node_ids;

    for (const auto &coord : coords)
    {
        string name = "";
        bool is_station = (mode != TransportMode::CAR);
        string station_type = "";

        if (mode == TransportMode::METRO)
            station_type = "metro";
        else if (mode == TransportMode::BUS_BIKOLPO)
            station_type = "bus_bikolpo";
        else if (mode == TransportMode::BUS_UTTARA)
            station_type = "bus_uttara";

        int node_id = network.addNode(coord, name, is_station, station_type);
        node_ids.push_back(node_id);
    }

    for (size_t i = 0; i < node_ids.size() - 1; i++)
    {
        int from = node_ids[i];
        int to = node_ids[i + 1];

        double distance = CSVParser::calculateDistance(
            network.getNode(from).coord,
            network.getNode(to).coord);

        if (mode == TransportMode::CAR)
        {
            network.addRoadEdge(from, to, distance, speed);
        }
        else
        {
            network.addTransitEdge(from, to, distance, mode, speed, cost,
                                   interval, start_hour, end_hour, route_name);
        }
    }
}

void DataLoader::addWalkingEdge(int from_node, const Coord &to_coord)
{
    Node &from_node_obj = network.getNode(from_node);
    Coord from_coord = from_node_obj.coord;

    double distance = CSVParser::calculateDistance(from_coord, to_coord);

    Edge walk_edge;
    walk_edge.to_node_id = -1;
    walk_edge.distance_km = distance;
    walk_edge.mode = TransportMode::WALK;
    walk_edge.speed_kmh = WALK_SPEED;
    walk_edge.cost_per_km = WALK_COST;
    walk_edge.schedule_interval_mins = 0;
    walk_edge.start_hour = 0;
    walk_edge.end_hour = 24;
    walk_edge.route_name = "Walk";

    from_node_obj.edges.push_back(walk_edge);
}