# MapRoute C++ — Real-World Road Network Shortest Path Engine

A high-performance shortest-path routing engine written in **C++17** that processes real-world OpenStreetMap road network data (**15,775 nodes** and **38,602 directed weighted edges**) and exports computed routes as **GeoJSON** for interactive map visualization.

![Sample Route](Sample_route.png.png)


## Key Features
- **Real-World Road Graph:** Extracts drivable intersections (latitude/longitude) and road segment distances from OpenStreetMap via `OSMnx`.
- **GPS-to-Node Snapping:** Maps arbitrary user-input `(lat, lon)` coordinates to the nearest road network intersection using the **Haversine distance formula**.
- **Dijkstra's Shortest Path Engine:** Implements priority-queue Dijkstra's algorithm (`std::priority_queue`) in $O((V + E)\log V)$ time with early target termination and parent-pointer path reconstruction.
- **GeoJSON Visualization:** Outputs standard `LineString` GeoJSON (`route.geojson`) compatible with [geojson.io](https://geojson.io) and Leaflet/Mapbox.

## Quick Start

### 1. Export Map Data (Optional — `nodes.csv` & `edges.csv` included)
```bash
pip install osmnx pandas
python map.py
