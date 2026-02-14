#pragma once
#include "Graph.h"
#include <vector>
#include <queue>
#include <unordered_map>

struct RouteSegment
{
    TransportMode mode;
    Coord start;
    Coord end;
    double start_time;
    double end_time;
    double distance;
    double cost;
    std::string description;
};

struct DijkstraState
{
    int node_id;
    double cost;
    double time;
    int prev_node;
    TransportMode prev_mode;
    bool operator>(const DijkstraState &other) const
    {
        return cost > other.cost;
    }
};

struct TimeState
{
    int node_id;
    double time;
    double cost;
    int prev_node;
    bool operator>(const TimeState &other) const
    {
        return time > other.time;
    }
};

class Router
{
private:
    const RoadNetwork &network;
    double calculateWaitTime(double arrival_time, const Edge &edge) const;
    bool isOperating(double time_minutes, const Edge &edge) const;
    std::vector<RouteSegment> reconstructPath(
        int start_id, int end_id,
        const std::unordered_map<int, DijkstraState> &best_states) const;
    std::vector<RouteSegment> reconstructTimePath(
        int start_id, int end_id,
        const std::unordered_map<int, TimeState> &best_states) const;

public:
    Router(const RoadNetwork &net) : network(net) {}
    std::vector<RouteSegment> findShortestCarRoute(int start_id, int end_id) const;
    std::vector<RouteSegment> findCheapestRouteCarMetro(int start_id, int end_id) const;
    std::vector<RouteSegment> findCheapestRouteAllModes(int start_id, int end_id) const;
    std::vector<RouteSegment> findCheapestRouteWithSchedule(
        int start_id, int end_id, double start_time_minutes) const;
    std::vector<RouteSegment> findFastestRouteWithSchedule(
        int start_id, int end_id, double start_time_minutes) const;
    std::vector<RouteSegment> findCheapestRouteWithDeadline(
        int start_id, int end_id,
        double start_time_minutes, double deadline_minutes) const;
    std::pair<int, double> findClosestPointOnRoad(
        const Coord &coord, TransportMode mode = TransportMode::CAR) const;
    std::pair<int, std::vector<RouteSegment>> handleCaseC(
        const Coord &coord, bool is_source) const;
};