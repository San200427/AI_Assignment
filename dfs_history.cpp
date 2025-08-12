#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Depth First Search (DFS) 
bool depthFirstSearch(
    const map<string, vector<string>> &graph,
    const string &start,
    const string &goal,
    vector<string> &currentPath
) {
    currentPath.push_back(start);  // Add current node to path

    // Return true if goal is reached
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

            // Check if the neighbor is already in the path to avoid infinte loop
            if (find(currentPath.begin(), currentPath.end(), neighbor) == currentPath.end()) {
                bool found = depthFirstSearch(graph, neighbor, goal, currentPath);
                if (found) {
                    return true;
                }
            }
        }
    }

    //remove the current node from path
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

    bool pathExists = depthFirstSearch(graphSimple, "A", "H", foundPath);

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
