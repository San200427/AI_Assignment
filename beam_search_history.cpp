#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <algorithm>
#include <queue>
#include <set>

using namespace std;

// Beam Search with History (weighted graph version)
bool beamSearchWithHistory(
    const map<string, vector<pair<string,int>>> &graph,
    const string &start,
    const string &goal,
    vector<string> &currentPath,
    int beamWidth,
    const map<string, int> &heuristicMap
) {
    vector<vector<string>> queue = {{start}};
    set<string> visited;  // History of visited nodes

    while (!queue.empty()) {
        // Sort paths by their heuristic score 
        sort(queue.begin(), queue.end(), [&](const vector<string>& a, const vector<string>& b) {
            return heuristicMap.at(a.back()) < heuristicMap.at(b.back()); 
        });

        if ((int)queue.size() > beamWidth) {
            queue.resize(beamWidth);
        }

        vector<vector<string>> newQueue;

        for (const auto& path : queue) {
            string node = path.back();  
            
            // Check if the node has already been visited globally
            if (visited.find(node) != visited.end()) {
                continue;  // Skip if already visited
            }
            
            // Mark the current node as visited globally
            visited.insert(node);

            if (node == goal) {
                currentPath = path;  
                return true;  // Goal found
            }

            auto it = graph.find(node);
            if (it != graph.end()) {
                for (const auto& neighbor : it->second) { 
                    vector<string> newPath = path; 
                    newPath.push_back(neighbor.first);    
                    newQueue.push_back(newPath);    
                }
            }
        }

        queue = newQueue;
    }

    return false; 
}

int main() {
    map<string, vector<pair<string,int>>> graph = {
        {"S", {{"A", 2}, {"B", 4}}},
        {"A", {{"D", 7}, {"B", 1}, {"S", 2}}},
        {"B", {{"A", 1}, {"C", 3}, {"S", 4}}},
        {"C", {{"E", 5}, {"B", 3}}},
        {"D", {{"A", 7}, {"G", 2}}},
        {"E", {{"C", 5}}},
        {"G", {{"D", 2}}}
    };

    map<string, int> heuristicMap = {
        {"S", 10}, {"A", 7}, {"B", 6}, {"C", 7}, {"D", 5}, {"E", 6}, {"G", 0}
    };

    vector<string> currentPath; 
    int beamWidth = 2;  

    if (!beamSearchWithHistory(graph, "S", "G", currentPath, beamWidth, heuristicMap)) {
        cout << "Goal not reachable." << endl;
    } else {
        cout << "Path found: ";
        for (const string &node : currentPath) {
            cout << node << " ";
        }
        cout << endl;
    }

    return 0;
}
