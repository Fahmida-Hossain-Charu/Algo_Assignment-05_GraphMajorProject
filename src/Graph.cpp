#include "Graph.h"
#include <bits/stdc++.h>
using namespace std;

int RoadNetwork::addNode(const Coord &coord, const string &name,
                         bool is_station, const string &station_type)
{
    auto it = coord_to_node_id.find(coord);
    if (it != coord_to_node_id.end())
    {
        return it->second;
    }

    Node node;
    node.id = nodes.size();
    node.coord = coord;
    node.name = name;
    node.is_station = is_station;
    node.station_type = station_type;

    nodes.push_back(node);
    coord_to_node_id[coord] = node.id;

    return node.id;
}

void RoadNetwork::addEdgeInternal(int from, int to, double dist, TransportMode mode,
                                  double speed, double cost, int interval,
                                  int start_hr, int end_hr, const string &route_name)
{
    if (from < 0 || from >= nodes.size() || to < 0 || to >= nodes.size())
    {
        return;
    }

    Edge edge;
    edge.to_node_id = to;
    edge.distance_km = dist;
    edge.mode = mode;
    edge.speed_kmh = speed;
    edge.cost_per_km = cost;
    edge.schedule_interval_mins = interval;
    edge.start_hour = start_hr;
    edge.end_hour = end_hr;
    edge.route_name = route_name;

    nodes[from].edges.push_back(edge);
}

void RoadNetwork::addRoadEdge(int node1, int node2, double distance, double speed)
{
    double cost = 20.0;
    addEdgeInternal(node1, node2, distance, TransportMode::CAR,
                    speed, cost, 0, 0, 24, "Road");
    addEdgeInternal(node2, node1, distance, TransportMode::CAR,
                    speed, cost, 0, 0, 24, "Road");
}

void RoadNetwork::addTransitEdge(int from, int to, double distance, TransportMode mode,
                                 double speed, double cost, int interval,
                                 int start_hr, int end_hr, const string &route_name)
{
    addEdgeInternal(from, to, distance, mode, speed, cost,
                    interval, start_hr, end_hr, route_name);
}

const Node &RoadNetwork::getNode(int id) const
{
    return nodes[id];
}

Node &RoadNetwork::getNode(int id)
{
    return nodes[id];
}

int RoadNetwork::findNodeByCoord(const Coord &coord) const
{
    auto it = coord_to_node_id.find(coord);
    if (it != coord_to_node_id.end())
    {
        return it->second;
    }
    return -1;
}

int RoadNetwork::findNearestNode(const Coord &coord) const
{
    if (nodes.empty())
        return -1;

    int nearest_id = 0;
    double min_dist = 1e18;

    for (const auto &node : nodes)
    {
        double dx = node.coord.lat - coord.lat;
        double dy = node.coord.lon - coord.lon;
        double dist = dx * dx + dy * dy;

        if (dist < min_dist)
        {
            min_dist = dist;
            nearest_id = node.id;
        }
    }

    return nearest_id;
}

void RoadNetwork::printInfo() const
{
    cout << "Nodes: " << nodes.size() << endl;

    int car_edges = 0, metro_edges = 0, bus_edges = 0;

    for (const auto &node : nodes)
    {
        for (const auto &edge : node.edges)
        {
            switch (edge.mode)
            {
            case TransportMode::CAR:
                car_edges++;
                break;
            case TransportMode::METRO:
                metro_edges++;
                break;
            case TransportMode::BUS_BIKOLPO:
            case TransportMode::BUS_UTTARA:
                bus_edges++;
                break;
            default:
                break;
            }
        }
    }

    cout << "Car edges: " << car_edges << endl;
    cout << "Metro edges: " << metro_edges << endl;
    cout << "Bus edges: " << bus_edges << endl;
}