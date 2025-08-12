#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Depth Limited Search (DLS)
bool depthLimitedSearch(
    const map<string, vector<string>> &graph,
    const string &currentNode,
    const string &goalNode,
    int limit,
    vector<string> &currentPath
) {
    currentPath.push_back(currentNode);

    // Goal check
    if (currentNode == goalNode) {
        return true;
    }

    // Stop if limit reached
    if (limit <= 0) {
        currentPath.pop_back();
        return false;
    }

    auto it = graph.find(currentNode);
    if (it != graph.end()) {
        vector<string> neighbors = it->second;

        // Lexicographical order for tie-breaking
        sort(neighbors.begin(), neighbors.end());

        for (const string &neighbor : neighbors) {
            // Avoid revisiting nodes already in path
            if (find(currentPath.begin(), currentPath.end(), neighbor) == currentPath.end()) {
                if (depthLimitedSearch(graph, neighbor, goalNode, limit - 1, currentPath)) {
                    return true;
                }
            }
        }
    }

    // Backtrack
    currentPath.pop_back();
    return false;
}

// Iterative Deepening DFS (IDDFS)
bool iterativeDeepeningDFS(
    const map<string, vector<string>> &graph,
    const string &startNode,
    const string &goalNode,
    vector<string> &resultPath
) {
    int depth = 0;
    while (true) {
        vector<string> tempPath;
        if (depthLimitedSearch(graph, startNode, goalNode, depth, tempPath)) {
            resultPath = tempPath;
            return true;
        }
        depth++;
    }
    return false; 
}

int main() {
    map<string, vector<string>> graphSimple = {
        {"S", {"A", "B"}},
        {"A", {"D", "B", "S"}},
        {"B", {"A", "C", "S"}},
        {"C", {"E", "B"}},
        {"D", {"A", "G"}},
        {"E", {"C"}},
        {"G", {"D"}}
    };

    vector<string> foundPath;

    if (iterativeDeepeningDFS(graphSimple, "S", "G", foundPath)) {
        cout << "Path from S to G: ";
        for (size_t i = 0; i < foundPath.size(); i++) {
            cout << foundPath[i];
            if (i + 1 < foundPath.size()) cout << " -> ";
        }
        cout << endl;
    } else {
        cout << "No path found from S to G." << endl;
    }

    return 0;
}
