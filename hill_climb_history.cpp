#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <set>
#include <algorithm>

using namespace std;
//hill climbing + history
bool hillClimbingSearch(
    const map<string, vector<pair<string,int>>> &graph,
    const string &start,
    const string &goal,
    vector<string> &currentPath,
    const map<string,int> &heuristicMap,
    set<string> &visitedNodes
){
    currentPath.push_back(start);
    visitedNodes.insert(start);

    if (start == goal) {
        return true;
    }

    auto it = graph.find(start);
    if (it != graph.end()) {
        vector<pair<string,int>> neighbors = it->second;

        sort(neighbors.begin(), neighbors.end(), 
            [&heuristicMap](const pair<string,int> &a, const pair<string,int> &b) {
                return heuristicMap.at(a.first) < heuristicMap.at(b.first);
            });

        for (size_t i = 0; i < neighbors.size(); i++) {
            string neighbor = neighbors[i].first;

            if (visitedNodes.find(neighbor) == visitedNodes.end()) {
                bool found = hillClimbingSearch(graph, neighbor, goal, currentPath, heuristicMap, visitedNodes);
                if (found) {
                    return true;
                }
            }
        }
    }

    currentPath.pop_back();
    return false;
}

int main()
{
    map<string, vector<pair<string,int>>> graph;
    graph["S"] = {{"A", 2}, {"B", 4}};
    graph["A"] = {{"S", 2}, {"B", 1}, {"D", 7}};
    graph["B"] = {{"A", 1}, {"S", 4}, {"C", 3}};
    graph["C"] = {{"B", 3}, {"E", 5}};
    graph["D"] = {{"A", 7}, {"G", 2}};
    graph["E"] = {{"C", 5}};
    graph["G"] = {{"D", 2}};

    map<string, int> hill_approx = {
        {"S", 10}, {"A", 7}, {"B", 6}, {"C", 7}, {"D", 5}, {"E", 6}, {"G", 0}
    };

    vector<string> path; 
    set<string> visitedNodes;

    if (hillClimbingSearch(graph, "S", "G", path, hill_approx, visitedNodes)) {
        cout << "Path found: ";
        for (size_t i = 0; i < path.size(); ++i) {
            cout << path[i];
            if (i != path.size() - 1) {
                cout << " -> ";
            }
        }
        cout << endl;
    } else {
        cout << "Goal not reachable." << endl;
    }

    return 0;
}
