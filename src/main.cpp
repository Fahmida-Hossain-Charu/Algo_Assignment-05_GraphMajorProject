#include "Graph.h"
#include "Parser.h"
#include "Router.h"
#include "KMLGenerator.h"
#include "Utils.h"
#include <bits/stdc++.h>
using namespace std;

int main()
{
    RoadNetwork network;
    DataLoader loader(network);

    cout << "Loading Dhaka transport network..." << endl;

    loader.loadRoadmap("data/Roadmap-Dhaka.csv");
    loader.loadTransitRoute("data/Roadmap-DhakaMetroRail.csv", TransportMode::METRO);
    loader.loadTransitRoute("data/Roadmap-BikolpoBus.csv", TransportMode::BUS_BIKOLPO);
    loader.loadTransitRoute("data/Roadmap-UttaraBus.csv", TransportMode::BUS_UTTARA);

    cout << "Network loaded!" << endl;
    network.printInfo();

    while (true)
    {
        cout << "\nEnter problem number (1-6, 0 to exit): ";
        int problem;
        cin >> problem;

        if (problem == 0)
        {
            cout << "Exiting..." << endl;
            break;
        }

        if (problem < 1 || problem > 6)
        {
            cout << "Invalid problem number!" << endl;
            continue;
        }

        double src_lat, src_lon, dest_lat, dest_lon;
        cout << "Enter source (latitude, longitude): ";
        scanf("%lf, %lf", &src_lat, &src_lon);

        cout << "Enter destination (latitude, longitude): ";
        scanf("%lf, %lf", &dest_lat, &dest_lon);

        double start_time = 0, deadline = 0;
        if (problem >= 4)
        {
            int h, m;
            char colon;
            string ampm;
            cout << "Enter start time (e.g., 5:43 PM): ";
            cin >> h >> colon >> m >> ampm;

            if (ampm == "PM" && h != 12)
                h += 12;
            if (ampm == "AM" && h == 12)
                h = 0;
            start_time = h * 60 + m;
        }

        if (problem == 6)
        {
            int h, m;
            char colon;
            string ampm;
            cout << "Enter deadline time (e.g., 8:12 PM): ";
            cin >> h >> colon >> m >> ampm;

            if (ampm == "PM" && h != 12)
                h += 12;
            if (ampm == "AM" && h == 12)
                h = 0;
            deadline = h * 60 + m;
        }

        Coord source = {src_lat, src_lon};
        Coord dest = {dest_lat, dest_lon};

        Router router(network);

        int start_node = network.findNodeByCoord(source);
        int dest_node = network.findNodeByCoord(dest);

        vector<RouteSegment> walking;

        if (start_node == -1)
        {
            auto walk_info = router.handleCaseC(source, true);
            start_node = walk_info.first;
            walking = walk_info.second;
        }
        if (dest_node == -1)
        {
            auto walk_info = router.handleCaseC(dest, false);
            dest_node = walk_info.first;
            walking.insert(walking.end(), walk_info.second.begin(), walk_info.second.end());
        }

        vector<RouteSegment> route;
        switch (problem)
        {
        case 1:
            route = router.findShortestCarRoute(start_node, dest_node);
            break;
        case 2:
            route = router.findCheapestRouteCarMetro(start_node, dest_node);
            break;
        case 3:
            route = router.findCheapestRouteAllModes(start_node, dest_node);
            break;
        case 4:
            route = router.findCheapestRouteWithSchedule(start_node, dest_node, start_time);
            break;
        case 5:
            route = router.findFastestRouteWithSchedule(start_node, dest_node, start_time);
            break;
        case 6:
            route = router.findCheapestRouteWithDeadline(start_node, dest_node, start_time, deadline);
            break;
        }

        vector<RouteSegment> full_route;
        full_route.insert(full_route.end(), walking.begin(), walking.end());
        full_route.insert(full_route.end(), route.begin(), route.end());

        system("mkdir outputs 2> nul");

        string kml_file = "outputs/problem" + to_string(problem) + ".kml";
        string txt_file = "outputs/problem" + to_string(problem) + ".txt";

        KMLGenerator::generateKML(full_route, kml_file);

        string description = KMLGenerator::generateTextDescription(
            full_route, problem, source, dest, start_time, deadline);

        cout << "\n"
             << description << endl;

        ofstream txt(txt_file);
        txt << description;
        txt.close();

        cout << "\nFiles saved: " << kml_file << " and " << txt_file << endl;
    }

    return 0;
}