#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>
#include <cmath>
#include <limits>
#include <unordered_map>
#include <algorithm>

using namespace std;

struct Node {
    long long osm_id;
    double lat;
    double lon;
};

struct Edge {
    int to;
    double weight;
};

const double INF=1e18;
const double R=6371000.0;
const double PI=3.14159265358979323846;

double haversine(double lat1,double lon1,double lat2,double lon2) {
    double dLat=(lat2-lat1)*PI/180.0;
    double dLon=(lon2-lon1)*PI/180.0;
    lat1=lat1*PI/180.0;
    lat2=lat2*PI/180.0;
    double a=sin(dLat/2)*sin(dLat/2)+cos(lat1)*cos(lat2)*sin(dLon/2)*sin(dLon/2);
    double c=2*atan2(sqrt(a),sqrt(1-a));
    return R*c;
}

class RoadNetwork {
private:
    vector<Node> nodes;
    unordered_map<long long,int> id_to_idx;
    vector<vector<Edge>> adj;

public:
    void loadNodes(string filename) {
        ifstream file(filename);
        string line;
        getline(file,line);
        while(getline(file,line)) {
            stringstream ss(line);
            string id_s,lat_s,lon_s;
            getline(ss,id_s,',');
            getline(ss,lat_s,',');
            getline(ss,lon_s,',');
            if(id_s.empty()) continue;

            long long id=stoll(id_s);
            double lat=stod(lat_s);
            double lon=stod(lon_s);

            int idx=nodes.size();
            id_to_idx[id]=idx;
            nodes.push_back({id,lat,lon});
        }
        adj.resize(nodes.size());
    }

    void loadEdges(string filename) {
        ifstream file(filename);
        string line;
        getline(file,line);
        while(getline(file,line)) {
            stringstream ss(line);
            string u_s,v_s,w_s;
            getline(ss,u_s,',');
            getline(ss,v_s,',');
            getline(ss,w_s,',');
            if(u_s.empty()) continue;

            long long u_osm=stoll(u_s);
            long long v_osm=stoll(v_s);
            double dist=stod(w_s);

            if(id_to_idx.count(u_osm) && id_to_idx.count(v_osm)) {
                int u=id_to_idx[u_osm];
                int v=id_to_idx[v_osm];
                adj[u].push_back({v,dist});
            }
        }
    }

    int findNearestNode(double lat,double lon) {
        int best=-1;
        double min_d=INF;
        for(int i=0;i<(int)nodes.size();i++) {
            double d=haversine(lat,lon,nodes[i].lat,nodes[i].lon);
            if(d<min_d) {
                min_d=d;
                best=i;
            }
        }
        return best;
    }

    pair<double,vector<int>> shortestPath(int src,int dst) {
        int n=nodes.size();
        vector<double> dist(n,INF);
        vector<int> parent(n,-1);
        priority_queue<pair<double,int>,vector<pair<double,int>>,greater<pair<double,int>>> pq;

        dist[src]=0.0;
        pq.push({0.0,src});

        while(!pq.empty()) {
            double d=pq.top().first;
            int u=pq.top().second;
            pq.pop();

            if(d>dist[u]) continue;
            if(u==dst) break;

            for(auto &e:adj[u]) {
                if(dist[u]+e.weight<dist[e.to]) {
                    dist[e.to]=dist[u]+e.weight;
                    parent[e.to]=u;
                    pq.push({dist[e.to],e.to});
                }
            }
        }

        vector<int> path;
        if(dist[dst]==INF) return {INF,path};

        for(int cur=dst;cur!=-1;cur=parent[cur]) {
            path.push_back(cur);
        }
        reverse(path.begin(),path.end());
        return {dist[dst],path};
    }

    void exportGeoJSON(vector<int> &path,string filename) {
        ofstream out(filename);
        out<<"{\n  \"type\": \"FeatureCollection\",\n  \"features\": [\n    {\n"
           <<"      \"type\": \"Feature\",\n      \"properties\": {},\n"
           <<"      \"geometry\": {\n        \"type\": \"LineString\",\n        \"coordinates\": [\n";
        for(int i=0;i<(int)path.size();i++) {
            out<<"          ["<<nodes[path[i]].lon<<", "<<nodes[path[i]].lat<<"]"
               <<(i+1<(int)path.size()?",":"")<<"\n";
        }
        out<<"        ]\n      }\n    }\n  ]\n}\n";
    }
};

int main() {
    RoadNetwork net;
    net.loadNodes("nodes.csv");
    net.loadEdges("edges.csv");

    double slat,slon,elat,elon;
    cout<<"Enter Start (lat lon): ";
    cin>>slat>>slon;
    cout<<"Enter Destination (lat lon): ";
    cin>>elat>>elon;

    int src=net.findNearestNode(slat,slon);
    int dst=net.findNearestNode(elat,elon);

    pair<double,vector<int>> res=net.shortestPath(src,dst);
    double total_dist=res.first;
    vector<int> path=res.second;

    if(path.empty()) {
        cout<<"No route found.\n";
    } else {
        cout<<"Shortest Distance: "<<total_dist/1000.0<<" km ("<<path.size()<<" nodes)\n";
        net.exportGeoJSON(path,"route.geojson");
        cout<<"Saved to route.geojson\n";
    }
    return 0;
}
