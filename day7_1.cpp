#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <sstream>
#include <queue>
using namespace std;
using pii = pair<int, int>;

int main() {
    unordered_map<string, pii> positions;
    unordered_map<string, vector<string>> adj;
    unordered_map<string, int> indegree;
    unordered_map<string, pii> froms;
    unordered_map<string, pair<string, string>> betweens;

    ifstream ifs("inputs/day7.txt");
    string line;
    while (getline(ifs, line)) {
        istringstream iss(line);
        string word;
        vector<string> words;
        while (iss >> word) words.emplace_back(word);

        if (words[2] == "at") {
            int split = words[3].find(',');
            int x = stoi(words[3].substr(0, split));
            int y = stoi(words[3].substr(split + 1));
            positions[words[0]] = {x, y};

        } else if (words[3] == "from") {
            int split = words[2].find(',');
            int dx = stoi(words[2].substr(0, split));
            int dy = stoi(words[2].substr(split + 1));
            adj[words[4]].emplace_back(words[0]);
            ++indegree[words[0]];
            froms[words[0]] = {dx, dy};

        } else if (words[2] == "between") {
            adj[words[3]].emplace_back(words[0]);
            adj[words[5]].emplace_back(words[0]);
            indegree[words[0]] += 2;
            betweens[words[0]] = {words[3], words[5]};
        }
    }

    queue<string> q;
    for (auto& [u, _] : positions) {
        q.emplace(u);
    }
    while (!q.empty()) {
        auto u = q.front();
        q.pop();
        if (u == "SHOVEL") break;

        for (auto& v : adj[u]) {
            if (--indegree[v] == 0) {
                if (froms.contains(v)) {
                    auto [x, y] = positions[u];
                    auto [dx, dy] = froms[v];
                    positions[v] = {x + dx, y + dy};

                } else if (betweens.contains(v)) {
                    auto [u1, u2] = betweens[v];
                    auto [x1, y1] = positions[u1];
                    auto [x2, y2] = positions[u2];
                    positions[v] = {(x1 + x2) / 2, (y1 + y2) / 2};
                }
                q.emplace(v);
            }
        }
    }

    auto [x, y] = positions["SHOVEL"];
    cout << x << ',' << y << '\n';
}