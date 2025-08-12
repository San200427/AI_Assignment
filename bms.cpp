#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <set>
#include <algorithm> // for sort()

using namespace std;

// British Museum Search (BMS)
void britishMuseumSearch(
    const map<string, vector<string>> &graph,
    const string &start,
    const string &goal,
    vector<string> currentPath,
    set<string> visitedNodes,
    vector<vector<string>> &allPaths
) {
    //if current path is empty, try again from start
    if (currentPath.empty()) {
        currentPath.push_back(start);
    }
    //if the goal is reached store the solution
    if (start == goal) {
        allPaths.push_back(currentPath);
        return;
    }
    //mark current node as visited
    visitedNodes.insert(start);

    auto iter = graph.find(start);
    if (iter != graph.end()) {
        vector<string> neighbors = iter->second;

        // Sorting neighbors to ensure lexicographical order in tie-breaks
        sort(neighbors.begin(), neighbors.end());

        for (size_t i = 0; i < neighbors.size(); i++) {
            string neighbor = neighbors[i];
            if (visitedNodes.find(neighbor) == visitedNodes.end()) {
                vector<string> newPath = currentPath;
                newPath.push_back(neighbor);
                set<string> newVisited = visitedNodes;
                britishMuseumSearch(graph, neighbor, goal, newPath, newVisited, allPaths);
            }
        }
    }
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

    vector<vector<string>> foundPaths;
    vector<string> emptyPath;
    set<string> emptyVisited;

    britishMuseumSearch(graphSimple, "A", "H", emptyPath, emptyVisited, foundPaths);

    for (size_t i = 0; i < foundPaths.size(); i++) {
        cout << "Path " << (i + 1) << ": ";
        for (size_t j = 0; j < foundPaths[i].size(); j++) {
            cout << foundPaths[i][j];
            if (j + 1 < foundPaths[i].size()) {
                cout << " -> ";
            }
        }
        cout << endl;
    }

    return 0;
}
