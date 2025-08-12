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

// Branch and Bound + Heuristic
int branch_and_bound_heuristic(const map<string, vector<pair<string, int>>>& graph,
                               const map<string, int>& heuristic,
                               const string& start,
                               const string& goal,
                               int bound)
{
    using BnbState = pair<pair<int, int>, pair<string, vector<string>>>; 
    priority_queue<BnbState, vector<BnbState>, greater<BnbState>> bnbQueue;

    int initial_est = heuristic.at(start);
    bnbQueue.push({{initial_est, 0}, {start, {start}}});

    unordered_set<string> visited;

    while (!bnbQueue.empty()) {
        auto [costs, nodePath] = bnbQueue.top();
        auto [estCost, gCost] = costs;
        auto [currentNode, currentPath] = nodePath;
        bnbQueue.pop();

        if (gCost > bound) return -1;

        if (currentNode == goal) {
            cout << "[BnB+Heuristic Path] ";
            for (size_t i = 0; i < currentPath.size(); ++i) {
                if (i) cout << " -> ";
                cout << currentPath[i];
            }
            cout << "  |  Distance: " << gCost << "\n";
            return gCost;
        }

        visited.insert(currentNode);

        if (graph.count(currentNode)) {
            for (auto& [neighbor, weight] : graph.at(currentNode)) {
                if (!visited.count(neighbor)) {
                    int newG = gCost + weight;
                    int newF = newG + heuristic.at(neighbor);
                    vector<string> newPath = currentPath;
                    newPath.push_back(neighbor);
                    bnbQueue.push({{newF, newG}, {neighbor, newPath}});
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

    map<string, int> heuristic = {
        {"A", 6},
        {"B", 4},
        {"C", 3},
        {"D", 1},
        {"E", 0}
    };

    vector<string> oraclePath;
    int oracleDist = oracle(graph, "A", "E", oraclePath);

    if (oracleDist == INT_MAX) {
        cout << "No path found via Oracle.\n";
        return 0;
    } else {
        cout << "Oracle shortest path length: " << oracleDist << "\n";
    }

    int bnbResult = branch_and_bound_heuristic(graph, heuristic, "A", "E", oracleDist);

    if (bnbResult == -1)
        cout << "Goal not reachable via BnB+Heuristic.\n";
    else
        cout << "Best path cost via BnB+Heuristic: " << bnbResult << "\n";

    return 0;
}
