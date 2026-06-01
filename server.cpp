#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <climits>
#include <algorithm>

#include "httplib.h"

using namespace std;

struct Edge {
    string city;
    int distance;
};

unordered_map<string, vector<Edge>> graph;

void addRoute(string from, string to, int distance) {
    graph[from].push_back({to, distance});
    graph[to].push_back({from, distance});
}

pair<int, vector<string>> dijkstra(string source, string destination) {

    unordered_map<string, int> dist;
    unordered_map<string, string> parent;

    for(auto &node : graph)
        dist[node.first] = INT_MAX;

    dist[source] = 0;

    priority_queue<
        pair<int,string>,
        vector<pair<int,string>>,
        greater<pair<int,string>>
    > pq;

    pq.push({0, source});

    while(!pq.empty()) {

        auto current = pq.top();
        pq.pop();

        int currentDist = current.first;
        string city = current.second;

        if(city == destination)
            break;

        for(auto &edge : graph[city]) {

            string nextCity = edge.city;
            int weight = edge.distance;

            if(currentDist + weight < dist[nextCity]) {

                dist[nextCity] = currentDist + weight;

                parent[nextCity] = city;

                pq.push({
                    dist[nextCity],
                    nextCity
                });
            }
        }
    }

    vector<string> path;

    string current = destination;

    while(current != source) {

        path.push_back(current);

        if(parent.find(current) == parent.end())
            return {-1, {}};

        current = parent[current];
    }

    path.push_back(source);

    reverse(path.begin(), path.end());

    return {dist[destination], path};
}

int main() {

    addRoute("Delhi", "Jaipur", 280);
    addRoute("Delhi", "Chandigarh", 250);
    addRoute("Delhi", "Mumbai", 1400);

    addRoute("Jaipur", "Mumbai", 1150);

    addRoute("Chandigarh", "Delhi", 250);
    addRoute("Chandigarh", "Jaipur", 500);

    addRoute("Mumbai", "Bangalore", 980);

    addRoute("Jaipur", "Bangalore", 1700);

    addRoute("Delhi", "Bangalore", 2100);

    httplib::Server server;

    server.Get("/route",
    [](const httplib::Request& req,
       httplib::Response& res)
    {

        auto source =
            req.get_param_value("source");

        auto destination =
            req.get_param_value("destination");

        auto result =
            dijkstra(source, destination);

        if(result.first == -1) {

            res.set_content(
                R"({"error":"No route found"})",
                "application/json"
            );

            return;
        }

        string json =
            "{\"distance\":"
            + to_string(result.first)
            + ",\"path\":[";

        for(size_t i=0;i<result.second.size();i++) {

            json += "\"" +
                    result.second[i] +
                    "\"";

            if(i < result.second.size()-1)
                json += ",";
        }

        json += "]}";

        res.set_content(
            json,
            "application/json"
        );

        res.set_header(
            "Access-Control-Allow-Origin",
            "*"
        );
    });

    cout << endl;
    cout << "==================================" << endl;
    cout << " SMART ROUTE PLANNER SERVER" << endl;
    cout << " Running on localhost:8080" << endl;
    cout << "==================================" << endl;
    cout << endl;

    server.listen("0.0.0.0", 8080);

    return 0;
}