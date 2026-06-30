# Metro Route Planner

Hey there! This is a C++ project I built to figure out the best ways to get around a city's metro network. Instead of just picking a random path, it uses some cool graph algorithms to find you the quickest route, the one with the fewest stops, or the cheapest ride.

## What it does
* **Smart Route Finding**: Whether you want the shortest distance, the fastest travel time, or the fewest transfers, it calculates the best path for you.
* **Under the Hood Algorithms**: It doesn't just use one method—it actually runs Breadth-First Search (BFS), Dijkstra, A*, Bidirectional BFS, and Floyd-Warshall so you can see which one works best.
* **Find Stations Near You**: You can type in your current X/Y coordinates, give it a radius, and it'll tell you which stations are within walking distance.
* **Fare Estimates**: Gives you an idea of what the trip will cost based on how far you're going and how many stops you pass through.
* **Add Your Own Stations**: There's an interactive menu that lets you build your own metro lines and stations on the fly without having to dive into the code.

## How I built it
* **Language**: C++ (specifically C++17)
* **Data Structures**: Used the standard library stuff like `unordered_map`, `priority_queue`, and `vector` to keep things fast and memory-efficient.
* **Build System**: Used CMake to tie it all together.

## How to try it out
If you want to play around with it locally:

1. Make sure you have a C++ compiler and CMake installed.
2. Clone the repo and run these commands to build it:
   ```bash
   cmake -B build -S .
   cmake --build build
   ```
3. Run the app:
   ```bash
   ./build/MetroRoutePlanner
   ```

## The Interactive Menu
Once you run it, a terminal menu pops up asking what you want to do:
1. **Print Network**: See a list of all the stations and how they connect to each other.
2. **Find Route**: Pick a start and end station, choose your algorithm, and see the results!
3. **Find Nearby Stations**: Drop a pin (X, Y) and find stations around you.
4. **Station Management**: Get creative and add some new stations and tracks to the map.
