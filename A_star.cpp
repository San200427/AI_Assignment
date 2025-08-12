#include <bits/stdc++.h>
using namespace std;

// Oracle 
int oracle(const map<string, vector<pair<string, int>>>& graph,
                    const string& current,
                    const string& goal,
                    vector<string>& path,
                    int accumulated) 
{
    if (current == goal) {
        cout << "[Oracle Path] ";
        for (auto& node : path) cout << node << " ";
        cout << "| Cost: " << accumulated << "\n";
        return accumulated;
    }

    int best_cost = INT_MAX;

    if (graph.count(current)) {
        for (auto& [next_node, edge_cost] : graph.at(current)) {
            if (find(path.begin(), path.end(), next_node) == path.end()) {
                path.push_back(next_node);
                best_cost = min(best_cost, oracle(graph, next_node, goal, path, accumulated + edge_cost));
                path.pop_back();
            }
        }
    }
    return best_cost;
}

int a_star_pathfind(const map<string, vector<pair<string, int>>>& graph,
                    const unordered_map<string, int>& h_score,
                    const string& start,
                    const string& goal,
                    int bound)
{
    using State = tuple<int,int,string,vector<string>>; 
    priority_queue<State, vector<State>, greater<State>> open_list;

    open_list.push({h_score.at(start), 0, start, {start}});
    unordered_map<string, int> best_g;
    best_g[start] = 0;

    int min_found_cost = INT_MAX;

    while (!open_list.empty()) {
        auto [f, g, node, path] = open_list.top();
        open_list.pop();

        if (g > min_found_cost || f > bound) continue;

        if (node == goal) {
            if (g < min_found_cost) {
                min_found_cost = g;
                cout << "[A* Path] ";
                for (auto& step : path) cout << step << " ";
                cout << "| Cost: " << g << "\n";
            }
            continue;
        }

        if (graph.count(node)) {
            for (auto& [neighbor, w] : graph.at(node)) {
                int g_new = g + w;
                if (!best_g.count(neighbor) || g_new < best_g[neighbor]) {
                    best_g[neighbor] = g_new;
                    int f_new = g_new + h_score.at(neighbor);
                    auto new_path = path;
                    new_path.push_back(neighbor);
                    open_list.push({f_new, g_new, neighbor, new_path});
                }
            }
        }
    }

    return (min_found_cost == INT_MAX) ? -1 : min_found_cost;
}

int main() {
    map<string, vector<pair<string, int>>> graph;
    graph["A"] = {{"B", 2}, {"D", 6}};
    graph["B"] = {{"C", 3}};
    graph["C"] = {{"E", 5}};
    graph["D"] = {{"E", 1}};

    unordered_map<string, int> heuristic = {
        {"A", 6}, {"B", 4}, {"C", 4}, {"D", 1}, {"E", 0}
    };

    string start_node = "A";
    string goal_node = "E";

    vector<string> oracle_path = {start_node};
    int oracle_cost = oracle(graph, start_node, goal_node, oracle_path, 0);

    if (oracle_cost == INT_MAX) {
        cout << "No path found by oracle.\n";
        return 0;
    }
    cout << "Oracle min cost: " << oracle_cost << "\n";

    int best_cost = a_star_pathfind(graph, heuristic, start_node, goal_node, oracle_cost);

    if (best_cost == -1)
        cout << "No path found by A*.\n";
    else
        cout << "A* min cost: " << best_cost << "\n";

    return 0;
}
