#pragma once
#include <string>
#include <vector>
#include <unordered_map>

struct Coord
{
    double lat;
    double lon;
    bool operator==(const Coord &other) const
    {
        return lat == other.lat && lon == other.lon;
    }
};

namespace std
{
    template <>
    struct hash<Coord>
    {
        size_t operator()(const Coord &c) const
        {
            return hash<double>()(c.lat) ^ (hash<double>()(c.lon) << 1);
        }
    };
}

enum class TransportMode
{
    CAR,
    METRO,
    BUS_BIKOLPO,
    BUS_UTTARA,
    WALK,
    NONE
};

struct Edge
{
    int to_node_id;
    double distance_km;
    TransportMode mode;
    double speed_kmh;
    double cost_per_km;
    int schedule_interval_mins;
    int start_hour;
    int end_hour;
    std::string route_name;
    Edge() : to_node_id(-1), distance_km(0), mode(TransportMode::NONE),
             speed_kmh(0), cost_per_km(0), schedule_interval_mins(0),
             start_hour(6), end_hour(23) {}
};

struct Node
{
    int id;
    Coord coord;
    std::string name;
    bool is_station;
    std::string station_type;
    std::vector<Edge> edges;
    Node() : id(-1), is_station(false) {}
};

class RoadNetwork
{
private:
    std::vector<Node> nodes;
    std::unordered_map<Coord, int> coord_to_node_id;
    void addEdgeInternal(int from, int to, double dist, TransportMode mode,
                         double speed, double cost, int interval,
                         int start_hr, int end_hr, const std::string &route_name);

public:
    RoadNetwork() {}
    int addNode(const Coord &coord, const std::string &name = "",
                bool is_station = false, const std::string &station_type = "");
    void addRoadEdge(int node1, int node2, double distance, double speed = 30.0);
    void addTransitEdge(int from, int to, double distance, TransportMode mode,
                        double speed, double cost, int interval,
                        int start_hr, int end_hr, const std::string &route_name);
    const Node &getNode(int id) const;
    Node &getNode(int id);
    int findNodeByCoord(const Coord &coord) const;
    void printInfo() const;
    int findNearestNode(const Coord &coord) const;
};