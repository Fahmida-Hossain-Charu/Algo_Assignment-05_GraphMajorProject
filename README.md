# Dhaka Route Optimization Assignment

Name: Fahmida Hossain
Roll:1603
Course: Algorithm Lab 
Course Code:CSE 2115L
Date: February 14, 2026

## What is this?
This is my submission for Assignment 5 - Graph Project. It finds optimal routes in Dhaka using different criteria (shortest distance, cheapest cost, fastest time, etc.) with car, metro and bus.

## Files in this project
- src/ - all the .cpp files (main code)
- include/ - all the .h files (headers)
- data/ - the CSV files with Dhaka road and transit data
- outputs/ - contains the KML and TXT files generated
- screenshots/ - 6 images showing routes on Google Maps

## The 6 problems
1. Shortest car route (just car)
2. Cheapest route (car + metro, no bus)
3. Cheapest route (car + metro + bus)
4. Cheapest route with schedule (buses every 15 mins)
5. Fastest route with schedule (10 km/h speed)
6. Cheapest route with deadline (must reach before given time)

## How the cases work
- Case a: both points are at nodes (intersections/stations)
- Case b: one point is on a road (not at node)
- Case c: point is outside network (walk to nearest node at 2km/h)

The program handles all cases automatically - you don't need to select them.

## How to compile and run
Open terminal in the project folder and type:
g++ -std=c++11 -Iinclude src/*.cpp -o route_optimizer
./route_optimizer

Then select problem 1-6 and enter coordinates when asked.

## Coordinates I used for testing
For problems 1,2,4,5,6:
Source: 90.363833, 23.834145
Destination: 90.366249, 23.815764

For problem 3 (longer route):
Source: 90.363833, 23.834145
Destination: 90.404618, 23.855031

For problems with time:
Start time: 5:43 PM
Deadline: 8:12 PM (only for problem 6)

## What gets generated
For each problem you get 2 files in outputs/ folder:
- problemX.kml - can be imported to Google My Maps to see the route
- problemX.txt - text description with times and costs

Total 12 files (6 KML + 6 TXT).

## Datasets used
- Roadmap-Dhaka.csv (roads)
- Roadmap-DhakaMetroRail.csv (metro lines)
- Roadmap-BikolpoBus.csv (Bikolpo bus routes)
- Roadmap-UttaraBus.csv (Uttara bus routes)

## Screenshots
I've included 6 screenshots showing each route in Google Maps:
- Problem1.png - car route
- Problem2.png - metro route
- Problem3.png - metro then car route
- Problem4.png - metro with schedule
- Problem5.png - fastest metro route
- Problem6.png - metro with deadline

## Things that I learned
- Dijkstra algorithm works well for shortest path
- Handling multiple transport modes is tricky
- KML files need longitude first (spent hours figuring this out)
- Google My Maps is picky about file formats
- Always check your coordinates are in the dataset!

## References
- Code Samurai 2019 problem set
- Dijkstra algorithm from class
- KML format documentation

