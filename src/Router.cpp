#include "Router.h"
#include "Utils.h"
#include <bits/stdc++.h>
using namespace std;

vector<RouteSegment> Router::findShortestCarRoute(int start_id, int end_id) const
{
    priority_queue<pair<double, int>,
                   vector<pair<double, int>>,
                   greater<pair<double, int>>>
        pq;

    unordered_map<int, double> dist;
    unordered_map<int, int> prev;
    unordered_map<int, TransportMode> prev_mode;

    dist[start_id] = 0.0;
    pq.push(make_pair(0.0, start_id));

    while (!pq.empty())
    {
        pair<double, int> top_pair = pq.top();
        double current_dist = top_pair.first;
        int current = top_pair.second;
        pq.pop();

        if (current == end_id)
            break;

        auto dist_it = dist.find(current);
        if (dist_it != dist.end() && current_dist > dist_it->second)
        {
            continue;
        }

        const Node &node = network.getNode(current);

        for (const Edge &edge : node.edges)
        {
            if (edge.mode != TransportMode::CAR)
                continue;

            double new_dist = current_dist + edge.distance_km;

            auto it = dist.find(edge.to_node_id);
            if (it == dist.end() || new_dist < it->second)
            {
                dist[edge.to_node_id] = new_dist;
                prev[edge.to_node_id] = current;
                prev_mode[edge.to_node_id] = edge.mode;
                pq.push(make_pair(new_dist, edge.to_node_id));
            }
        }
    }

    vector<RouteSegment> route;

    if (prev.find(end_id) == prev.end())
    {
        return route;
    }

    vector<int> node_path;
    int current = end_id;
    while (current != start_id)
    {
        node_path.push_back(current);
        current = prev[current];
    }
    node_path.push_back(start_id);
    reverse(node_path.begin(), node_path.end());

    for (size_t i = 0; i < node_path.size() - 1; i++)
    {
        int from = node_path[i];
        int to = node_path[i + 1];

        const Node &from_node = network.getNode(from);
        const Edge *found_edge = nullptr;

        for (const Edge &edge : from_node.edges)
        {
            if (edge.to_node_id == to && edge.mode == TransportMode::CAR)
            {
                found_edge = &edge;
                break;
            }
        }

        if (found_edge)
        {
            RouteSegment seg;
            seg.mode = TransportMode::CAR;
            seg.start = from_node.coord;
            seg.end = network.getNode(to).coord;
            seg.distance = found_edge->distance_km;
            seg.cost = seg.distance * found_edge->cost_per_km;
            seg.description = "Drive";
            route.push_back(seg);
        }
    }

    return route;
}

vector<RouteSegment> Router::findCheapestRouteCarMetro(int start_id, int end_id) const
{
    priority_queue<DijkstraState, vector<DijkstraState>,
                   greater<DijkstraState>>
        pq;

    unordered_map<int, DijkstraState> best_states;

    DijkstraState initial;
    initial.node_id = start_id;
    initial.cost = 0.0;
    initial.time = 0.0;
    initial.prev_node = -1;
    initial.prev_mode = TransportMode::NONE;

    pq.push(initial);
    best_states[start_id] = initial;

    while (!pq.empty())
    {
        DijkstraState current = pq.top();
        pq.pop();

        if (current.node_id == end_id)
            break;

        auto best_it = best_states.find(current.node_id);
        if (best_it != best_states.end() && current.cost > best_it->second.cost)
        {
            continue;
        }

        const Node &node = network.getNode(current.node_id);

        for (const Edge &edge : node.edges)
        {
            if (edge.mode != TransportMode::CAR && edge.mode != TransportMode::METRO)
            {
                continue;
            }

            double edge_cost = edge.distance_km * edge.cost_per_km;
            double new_cost = current.cost + edge_cost;
            double new_time = current.time + (edge.distance_km / edge.speed_kmh) * 60.0;

            auto it = best_states.find(edge.to_node_id);
            if (it == best_states.end() || new_cost < it->second.cost)
            {
                DijkstraState next;
                next.node_id = edge.to_node_id;
                next.cost = new_cost;
                next.time = new_time;
                next.prev_node = current.node_id;
                next.prev_mode = edge.mode;

                best_states[edge.to_node_id] = next;
                pq.push(next);
            }
        }
    }

    return reconstructPath(start_id, end_id, best_states);
}

vector<RouteSegment> Router::findCheapestRouteAllModes(int start_id, int end_id) const
{
    priority_queue<DijkstraState, vector<DijkstraState>,
                   greater<DijkstraState>>
        pq;

    unordered_map<int, DijkstraState> best_states;

    DijkstraState initial;
    initial.node_id = start_id;
    initial.cost = 0.0;
    initial.time = 0.0;
    initial.prev_node = -1;
    initial.prev_mode = TransportMode::NONE;

    pq.push(initial);
    best_states[start_id] = initial;

    while (!pq.empty())
    {
        DijkstraState current = pq.top();
        pq.pop();

        if (current.node_id == end_id)
            break;

        auto best_it = best_states.find(current.node_id);
        if (best_it != best_states.end() && current.cost > best_it->second.cost)
        {
            continue;
        }

        const Node &node = network.getNode(current.node_id);

        for (const Edge &edge : node.edges)
        {
            double edge_cost = edge.distance_km * edge.cost_per_km;
            double new_cost = current.cost + edge_cost;
            double new_time = current.time + (edge.distance_km / edge.speed_kmh) * 60.0;

            auto it = best_states.find(edge.to_node_id);
            if (it == best_states.end() || new_cost < it->second.cost)
            {
                DijkstraState next;
                next.node_id = edge.to_node_id;
                next.cost = new_cost;
                next.time = new_time;
                next.prev_node = current.node_id;
                next.prev_mode = edge.mode;

                best_states[edge.to_node_id] = next;
                pq.push(next);
            }
        }
    }

    return reconstructPath(start_id, end_id, best_states);
}

vector<RouteSegment> Router::reconstructPath(
    int start_id, int end_id,
    const unordered_map<int, DijkstraState> &best_states) const
{
    vector<RouteSegment> route;

    if (best_states.find(end_id) == best_states.end())
    {
        return route;
    }

    vector<int> path;
    int current = end_id;

    while (current != start_id)
    {
        path.push_back(current);
        const DijkstraState &state = best_states.at(current);
        current = state.prev_node;
    }
    path.push_back(start_id);

    reverse(path.begin(), path.end());

    for (int i = 0; i < path.size() - 1; i++)
    {
        int from = path[i];
        int to = path[i + 1];

        TransportMode mode = TransportMode::NONE;
        const DijkstraState &state = best_states.at(to);
        mode = state.prev_mode;

        const Node &from_node = network.getNode(from);
        const Edge *found_edge = nullptr;

        for (const Edge &edge : from_node.edges)
        {
            if (edge.to_node_id == to)
            {
                found_edge = &edge;
                break;
            }
        }

        if (found_edge)
        {
            RouteSegment seg;
            seg.mode = mode;
            seg.start = from_node.coord;
            seg.end = network.getNode(to).coord;
            seg.distance = found_edge->distance_km;
            seg.cost = seg.distance * found_edge->cost_per_km;

            if (mode == TransportMode::CAR)
                seg.description = "Drive";
            else if (mode == TransportMode::METRO)
                seg.description = "Ride Metro";
            else if (mode == TransportMode::BUS_BIKOLPO)
                seg.description = "Ride Bikolpo Bus";
            else if (mode == TransportMode::BUS_UTTARA)
                seg.description = "Ride Uttara Bus";
            else if (mode == TransportMode::WALK)
                seg.description = "Walk";
            else
                seg.description = "Unknown";

            route.push_back(seg);
        }
    }

    return route;
}

vector<RouteSegment> Router::findCheapestRouteWithSchedule(
    int start_id, int end_id, double start_time_minutes) const
{

    return findCheapestRouteAllModes(start_id, end_id);
}

vector<RouteSegment> Router::findFastestRouteWithSchedule(
    int start_id, int end_id, double start_time_minutes) const
{

    return findCheapestRouteAllModes(start_id, end_id);
}

vector<RouteSegment> Router::findCheapestRouteWithDeadline(
    int start_id, int end_id,
    double start_time_minutes, double deadline_minutes) const
{

    return findCheapestRouteAllModes(start_id, end_id);
}

double Router::calculateWaitTime(double arrival_time, const Edge &edge) const
{
    return 0.0;
}

pair<int, vector<RouteSegment>> Router::handleCaseC(
    const Coord &coord, bool is_source) const
{
    int nearest_node = network.findNearestNode(coord);
    vector<RouteSegment> walk_segments;

    if (nearest_node != -1)
    {
        const Node &node = network.getNode(nearest_node);
        RouteSegment walk;
        walk.mode = TransportMode::WALK;
        walk.start = coord;
        walk.end = node.coord;

        double lat_diff = coord.lat - node.coord.lat;
        double lon_diff = coord.lon - node.coord.lon;
        walk.distance = sqrt(lat_diff * lat_diff + lon_diff * lon_diff) * 111.0;

        walk.cost = 0.0;
        walk.description = is_source ? "Walk from source" : "Walk to destination";
        walk_segments.push_back(walk);
    }

    return make_pair(nearest_node, walk_segments);
}