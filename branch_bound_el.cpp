#include <bits/stdc++.h>
using namespace std;

// Oracle
int oracle(const map<string, vector<pair<string, int>>>& graph,
           const string& start,
           const string& goal,
           vector<string>& oraclePath) 
{
    if (start == goal) return 0;

    oraclePath.push_back(start);
    int minDist = INT_MAX;

    if (graph.count(start)) {
        for (auto& [neighbor, weight] : graph.at(start)) {
            if (find(oraclePath.begin(), oraclePath.end(), neighbor) == oraclePath.end()) {
                int dist = oracle(graph, neighbor, goal, oraclePath);
                if (dist != INT_MAX) {
                    minDist = min(minDist, weight + dist);
                   
                }
            }
        }
    }

    oraclePath.pop_back();
    return minDist;
}

// Branch and Bound with Extended List 
int branch_and_bound_extended_no_heuristic(
    const map<string, vector<pair<string, int>>>& graph,
    const string& start,
    const string& goal,
    int bound)
{
    using BnbState = pair<int, pair<string, vector<string>>>; 
    priority_queue<BnbState, vector<BnbState>, greater<BnbState>> bnbQueue;

    bnbQueue.push({0, {start, {start}}}); // gCost only

    unordered_map<string, int> bestCost;
    bestCost[start] = 0;

    while (!bnbQueue.empty()) {
        auto [gCost, nodePath] = bnbQueue.top();
        auto [currentNode, currentPath] = nodePath;
        bnbQueue.pop();

        if (gCost > bound) continue;

        if (currentNode == goal) {
            cout << "[BnB+Extended List Path] ";
            for (size_t i = 0; i < currentPath.size(); ++i) {
                if (i) cout << " -> ";
                cout << currentPath[i];
            }
            cout << "  |  Distance: " << gCost << "\n";
            return gCost;
        }

        if (graph.count(currentNode)) {
            for (auto& [neighbor, weight] : graph.at(currentNode)) {
                int newG = gCost + weight;
                if (!bestCost.count(neighbor) || newG < bestCost[neighbor]) {
                    bestCost[neighbor] = newG;
                    vector<string> newPath = currentPath;
                    newPath.push_back(neighbor);
                    bnbQueue.push({newG, {neighbor, newPath}});
                }
            }
        }
    }
    return -1;
}

int main() {
    map<string, vector<pair<string, int>>> graph;

    graph["A"].push_back({"B", 2});
    graph["B"].push_back({"C", 3});
    graph["A"].push_back({"D", 6});
    graph["D"].push_back({"E", 1});
    graph["C"].push_back({"E", 5});

    vector<string> oraclePath;
    int oracleDist = oracle(graph, "A", "E", oraclePath);

    if (oracleDist == INT_MAX) {
        cout << "No path found via Oracle.\n";
        return 0;
    } else {
        cout << "Oracle shortest path length: " << oracleDist << "\n";
    }

    int bnbResult = branch_and_bound_extended_no_heuristic(graph, "A", "E", oracleDist);

    if (bnbResult == -1)
        cout << "Goal not reachable via BnB+Extended List.\n";
    else
        cout << "Best path cost via BnB+Extended List: " << bnbResult << "\n";

    return 0;
}
