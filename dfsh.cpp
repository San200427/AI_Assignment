#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <set>
#include <algorithm>

using namespace std;

// Depth First Search (DFS) with history
bool depthFirstSearch(
    const map<string, vector<string>> &graph,
    const string &start,
    const string &goal,
    vector<string> &currentPath,
    set<string> &visitedNodes
) {
    currentPath.push_back(start);
    //mark the current node as visited
    visitedNodes.insert(start);

    //break as soon as a valid path is found
    if (start == goal) {
        return true; 
    }

    auto it = graph.find(start);
    if (it != graph.end()) {
        vector<string> neighbors = it->second;

        // Sort neighbors lexicographically for tiebreaks
        sort(neighbors.begin(), neighbors.end());

        for (size_t i = 0; i < neighbors.size(); i++) {
            string neighbor = neighbors[i];
            if (visitedNodes.find(neighbor) == visitedNodes.end()) {
                bool found = depthFirstSearch(graph, neighbor, goal, currentPath, visitedNodes);
                if (found) {
                    return true;
                }
            }
        }
    }

    // Backtrack
    currentPath.pop_back();
    return false;
}

int main() {
    map<string, vector<string>> graphSimple = {
        {"A", {"B", "C"}},
        {"B", {"D", "E"}},
        {"C", {"D", "F"}},
        {"D", {"E", "G"}},
        {"E", {"H"}},
        {"F", {"H"}},
        {"G", {"H"}},
        {"H", {}}
    };

    vector<string> foundPath;
    set<string> visitedSet;

    bool pathExists = depthFirstSearch(graphSimple, "A", "H", foundPath, visitedSet);

    if (pathExists) {
        cout << "Path from A to H: ";
        for (size_t i = 0; i < foundPath.size(); i++) {
            cout << foundPath[i];
            if (i + 1 < foundPath.size()) {
                cout << " -> ";
            }
        }
        cout << endl;
    } else {
        cout << "No path found from A to H." << endl;
    }

    return 0;
}