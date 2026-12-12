#include <cmath>
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

using ll = long long;
using pll = pair<ll, ll>;

struct FromEdge {
    string to;
    ll dx, dy;
};

struct FromRule {
    string y, x; // y - x = (dx, dy)
    ll dx, dy;
};

struct BetweenRule {
    string z, x, y; // x + y - 2z = 0
};

int main() {
    unordered_set<string> all_nodes;
    unordered_map<string, pll> positions;
    unordered_map<string, vector<FromEdge>> from_adj;
    vector<FromRule> from_rules;
    vector<BetweenRule> between_rules;
    unordered_map<string, vector<int>> between_adj;

    ifstream ifs("inputs/day7.txt");
    string line;
    while (getline(ifs, line)) {
        istringstream iss(line);
        string word;
        vector<string> words;
        while (iss >> word) words.emplace_back(word);
        if (words.empty()) continue;

        if (words[2] == "at") {
            all_nodes.insert(words[0]);
            size_t split = words[3].find(',');
            ll x = stoll(words[3].substr(0, split));
            ll y = stoll(words[3].substr(split + 1));
            positions[words[0]] = {x, y};

        } else if (words[3] == "from") {
            all_nodes.insert(words[0]);
            all_nodes.insert(words[4]);
            size_t split = words[2].find(',');
            ll dx = stoll(words[2].substr(0, split));
            ll dy = stoll(words[2].substr(split + 1));
            from_rules.push_back({words[0], words[4], dx, dy});
            from_adj[words[4]].push_back({words[0], dx, dy});
            from_adj[words[0]].push_back({words[4], -dx, -dy});

        } else if (words[2] == "between") {
            all_nodes.insert(words[0]);
            all_nodes.insert(words[3]);
            all_nodes.insert(words[5]);
            int id = between_rules.size();
            between_rules.push_back({words[0], words[3], words[5]});
            between_adj[words[0]].push_back(id);
            between_adj[words[3]].push_back(id);
            between_adj[words[5]].push_back(id);
        }
    }

    queue<string> q;
    for (auto& [u, _] : positions) q.emplace(u);

    auto set_pos = [&](const string& node, pll pos) {
        if (!positions.contains(node)) {
            positions[node] = pos;
            q.emplace(node);
        }
    };

    while (!q.empty()) {
        auto u = q.front();
        q.pop();

        auto [ux, uy] = positions[u];
        for (auto& e : from_adj[u]) {
            set_pos(e.to, {ux + e.dx, uy + e.dy});
        }
        for (int id : between_adj[u]) {
            auto& r = between_rules[id];
            bool hz = positions.contains(r.z);
            bool hx = positions.contains(r.x);
            bool hy = positions.contains(r.y);

            if (hx && hy && !hz) {
                auto [x1, y1] = positions[r.x];
                auto [x2, y2] = positions[r.y];
                set_pos(r.z, {(x1 + x2) / 2, (y1 + y2) / 2});
            } else if (hz && hx && !hy) {
                auto [xz, yz] = positions[r.z];
                auto [x1, y1] = positions[r.x];
                set_pos(r.y, {2 * xz - x1, 2 * yz - y1});
            } else if (hz && hy && !hx) {
                auto [xz, yz] = positions[r.z];
                auto [x2, y2] = positions[r.y];
                set_pos(r.x, {2 * xz - x2, 2 * yz - y2});
            }
        }
    }

    if (positions.contains("X")) {
        auto [x, y] = positions["X"];
        cout << "X = " << x << ',' << y << '\n';
        return 0;
    }

    unordered_map<string, vector<string>> unsolved_adj;
    for (auto& r : from_rules) {
        if (!positions.contains(r.x) && !positions.contains(r.y)) {
            unsolved_adj[r.x].push_back(r.y);
            unsolved_adj[r.y].push_back(r.x);
        }
    }
    for (auto& r : between_rules) {
        vector<string> unk;
        if (!positions.contains(r.x)) unk.push_back(r.x);
        if (!positions.contains(r.y)) unk.push_back(r.y);
        if (!positions.contains(r.z)) unk.push_back(r.z);
        for (size_t i = 0; i < unk.size(); ++i) {
            for (size_t j = i + 1; j < unk.size(); ++j) {
                unsolved_adj[unk[i]].push_back(unk[j]);
                unsolved_adj[unk[j]].push_back(unk[i]);
            }
        }
    }

    unordered_map<string, int> var_id;
    queue<string> bq;
    var_id["X"] = 0;
    bq.push("X");
    while (!bq.empty()) {
        auto u = bq.front();
        bq.pop();
        for (auto& v : unsolved_adj[u]) {
            if (!var_id.contains(v)) {
                var_id[v] = var_id.size();
                bq.push(v);
            }
        }
    }

    int n = var_id.size();
    vector<vector<long double>> mat;

    for (auto& r : from_rules) {
        if (var_id.contains(r.x) && var_id.contains(r.y)) {
            vector<long double> row(n + 2, 0.0L);
            row[var_id[r.y]] += 1.0L;
            row[var_id[r.x]] -= 1.0L;
            row[n] = r.dx;
            row[n + 1] = r.dy;
            mat.push_back(std::move(row));
        }
    }
    for (auto& r : between_rules) {
        if (var_id.contains(r.x) || var_id.contains(r.y) || var_id.contains(r.z)) {
            vector<long double> row(n + 2, 0.0L);
            // x + y - 2z = 0
            if (positions.contains(r.x)) {
                row[n] -= positions[r.x].first;
                row[n + 1] -= positions[r.x].second;
            } else {
                row[var_id[r.x]] += 1.0L;
            }
            if (positions.contains(r.y)) {
                row[n] -= positions[r.y].first;
                row[n + 1] -= positions[r.y].second;
            } else {
                row[var_id[r.y]] += 1.0L;
            }
            if (positions.contains(r.z)) {
                row[n] += 2.0L * positions[r.z].first;
                row[n + 1] += 2.0L * positions[r.z].second;
            } else {
                row[var_id[r.z]] -= 2.0L;
            }
            mat.push_back(std::move(row));
        }
    }

    cout << "Unsolved component of X: " << n << " vars, " << mat.size() << " equations\n";

    const long double EPS = 1e-9L;
    int m = mat.size();
    vector<int> pivot_row(n, -1);
    int r = 0;
    for (int col = 0; col < n && r < m; ++col) {
        int sel = r;
        for (int i = r; i < m; ++i) {
            if (fabsl(mat[i][col]) > fabsl(mat[sel][col])) sel = i;
        }
        if (fabsl(mat[sel][col]) < EPS) continue;
        swap(mat[sel], mat[r]);
        long double div = mat[r][col];
        for (int j = col; j < n + 2; ++j) mat[r][j] /= div;
        for (int i = 0; i < m; ++i) {
            if (i != r && fabsl(mat[i][col]) > EPS) {
                long double factor = mat[i][col];
                for (int j = col; j < n + 2; ++j) {
                    mat[i][j] -= factor * mat[r][j];
                }
            }
        }
        pivot_row[col] = r++;
    }

    int pr = pivot_row[var_id["X"]];
    bool unique = (pr != -1);
    if (unique) {
        for (int j = 0; j < n; ++j) {
            if (j != var_id["X"] && fabsl(mat[pr][j]) > EPS) unique = false;
        }
    }

    if (!unique) {
        cout << "X is underdetermined!\n";
    } else {
        cout << "X = " << llround(mat[pr][n]) << ',' << llround(mat[pr][n + 1]) << '\n';
    }
}