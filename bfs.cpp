#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

// Breadth First Search (BFS) without history
bool breadthFirstSearch(
    const map<string, vector<string>> &graph,
    const string &start,
    const string &goal,
    vector<string> &finalPath
) {
    queue<vector<string>> pathsToExplore;

    // Start with the initial path
    pathsToExplore.push({start});

    while (!pathsToExplore.empty()) {
        vector<string> currentPath = pathsToExplore.front();
        pathsToExplore.pop();

        string currentNode = currentPath.back();

        // If goal reached, terminate
        if (currentNode == goal) {
            finalPath = currentPath;
            return true;
        }

        auto it = graph.find(currentNode);
        if (it != graph.end()) {
            vector<string> neighbors = it->second;

            // Sort lexicographically for tie-breaking
            sort(neighbors.begin(), neighbors.end());

            for (const string &neighbor : neighbors) {
                // Check if the neighbor is already in the current path (avoid cycles)
                if (find(currentPath.begin(), currentPath.end(), neighbor) == currentPath.end()) {
                    vector<string> newPath = currentPath;
                    newPath.push_back(neighbor);
                    pathsToExplore.push(newPath);
                }
            }
        }
    }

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

    bool pathExists = breadthFirstSearch(graphSimple, "A", "H", foundPath);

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
