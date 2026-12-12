#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <unordered_set>
using namespace std;

int main() {
    unordered_map<int, vector<int>> adj;
    ifstream ifs("inputs/day6.txt");
    string line;
    while (ifs >> line) {
        auto start = line.find('-');
        int u = stod(line.substr(0, start));

        ++start;
        while (start < line.size()) {
            auto pos = line.find(',', start);
            int v;
            if (pos == string::npos) {
                v = stod(line.substr(start));
                adj[u].push_back(v);
                adj[v].push_back(u);
                break;
            }

            v = stod(line.substr(start, pos - start));
            adj[u].push_back(v);
            adj[v].push_back(u);
            start = pos + 1;
        }
    }

    queue<int> q;
    unordered_set<int> visited;
    for (auto& [u, vs] : adj) {
        if (vs.size() == 2 || vs.size() == 3) {
            q.push(u);
            visited.insert(u);
        }
    }

    while (!q.empty()) {
        int n = q.size();
        if (n == 1) {
            cout << q.front() << '\n';
            return 0;
        }

        for (int i = 0; i < n; ++i) {
            int u = q.front();
            q.pop();
            for (auto& v : adj[u]) {
                if (visited.count(v)) continue;
                q.push(v);
                visited.insert(v);
            }
        }
    }
}