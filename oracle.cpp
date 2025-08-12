#include <bits/stdc++.h>
using namespace std;

// Oracle function for weighted graph with string nodes
int oracle(const map<string, vector<pair<string, int>>>& graph,
           const string& start,
           const string& goal,
           vector<string>& path) 
{
    if (start == goal) return 0; 

    path.push_back(start);
    int minDist = INT_MAX;

    if (graph.count(start)) {
        for (auto& [neighbor, weight] : graph.at(start)) {
            if (find(path.begin(), path.end(), neighbor) == path.end()) {
            int dist = oracle(graph, neighbor, goal, path);
            if (dist != INT_MAX) {
                minDist = min(minDist, weight + dist);
                if (neighbor == goal && minDist != INT_MAX) {
                for (const auto& node : path) cout << node << " -> ";
                cout << goal << endl;
                }
            }
            }
        }
    }

    path.pop_back(); 
    return minDist;
}

int main() {
    map<string, vector<pair<string, int>>> graph;

    // Add weighted edges
    graph["A"].push_back({"B", 2});
    graph["B"].push_back({"C", 3});
    graph["A"].push_back({"D", 6});
    graph["D"].push_back({"E", 1});
    graph["C"].push_back({"E", 5});

    vector<string> path;
    int shortest = oracle(graph, "A", "E", path);

    if (shortest == INT_MAX)
        cout << "No path found\n";
    else
        cout << "Shortest path length: " << shortest << "\n";

    return 0;
}
