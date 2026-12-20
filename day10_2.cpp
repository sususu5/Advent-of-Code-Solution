#include <algorithm>
#include <array>
#include <climits>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;
using ll = long long;
using pii = pair<int, int>;

static constexpr array<pii, 4> DIRS = {{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}};

struct Node {
    int f;          // f = g + h
    int g;          // Current number of steps
    uint64_t state; // State of compressing the position of all robots
};

// Function object
struct NodeCmp {
    bool operator()(const Node& a, const Node& b) const {
        if (a.f != b.f) return a.f > b.f;   // Prioritize smaller f
        return a.g < b.g;                   // If having the same f, prioritize larger g
    }
};

int solveGrid(const vector<string>& grid) {
    int m = grid.size(), n = grid[0].size();
    vector<pii> starts;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (grid[i][j] == '@') {
                starts.emplace_back(i, j);
            }
        }
    }

    int k = starts.size();
    vector<vector<array<int, 4>>> nextPos(k);
    vector<vector<int>> distToS(k);
    vector<int> startId(k, 0), goalId(k, -1);
    int maxCells = 0;

    // 1. Precompute local cell IDs, transitions, and shortest distances to S for each robot's enclosed room
    for (int r = 0; r < k; ++r) {
        vector<vector<int>> id(m, vector<int>(n, -1));
        vector<pii> cells;
        queue<pii> q;

        auto [si, sj] = starts[r];
        id[si][sj] = 0;
        cells.emplace_back(si, sj);
        q.emplace(si, sj);

        while (!q.empty()) {
            auto [x, y] = q.front();
            q.pop();
            if (grid[x][y] == 'S') {
                goalId[r] = id[x][y];
            }
            for (auto [dx, dy] : DIRS) {
                int nx = x + dx, ny = y + dy;
                if (0 <= nx && nx < m && 0 <= ny && ny < n &&
                    grid[nx][ny] != '#' && id[nx][ny] == -1) {
                    id[nx][ny] = cells.size();
                    cells.emplace_back(nx, ny);
                    q.emplace(nx, ny);
                }
            }
        }

        int sz = cells.size();
        maxCells = max(maxCells, sz);

        // Precompute 4-directional transitions (stay in place if blocked by a wall)
        nextPos[r].resize(sz);
        for (int u = 0; u < sz; ++u) {
            auto [x, y] = cells[u];
            for (int d = 0; d < 4; ++d) {
                int nx = x + DIRS[d].first;
                int ny = y + DIRS[d].second;
                if (0 <= nx && nx < m && 0 <= ny && ny < n && grid[nx][ny] != '#') {
                    nextPos[r][u][d] = id[nx][ny];
                } else {
                    nextPos[r][u][d] = u;
                }
            }
        }

        // Reverse BFS from S to compute shortest distance to S from every cell as the heuristic
        distToS[r].assign(sz, INT_MAX);
        queue<int> bq;
        distToS[r][goalId[r]] = 0;
        bq.push(goalId[r]);
        while (!bq.empty()) {
            int u = bq.front();
            bq.pop();
            for (int d = 0; d < 4; ++d) {
                int v = nextPos[r][u][d];
                if (distToS[r][v] > distToS[r][u] + 1) {
                    distToS[r][v] = distToS[r][u] + 1;
                    bq.push(v);
                }
            }
        }
    }

    // 2. Bit-pack the initial and goal states
    int bits = 1;
    while ((1 << bits) < maxCells) {
        ++bits;
    }
    uint64_t mask = (1ULL << bits) - 1;

    uint64_t initState = 0, goalState = 0;
    int initH = 0;
    for (int r = 0; r < k; ++r) {
        initState |= (uint64_t(startId[r]) << (r * bits));
        goalState |= (uint64_t(goalId[r]) << (r * bits));
        initH = max(initH, distToS[r][startId[r]]);
    }

    // 3. A* search with heuristic h(state) = max_r distToS[r][u_r]
    priority_queue<Node, vector<Node>, NodeCmp> pq;
    pq.push({initH, 0, initState});
    unordered_map<uint64_t, int> best;
    best.reserve(1 << 16);
    best[initState] = 0;
    while (!pq.empty()) {
        auto [f, g, st] = pq.top();
        pq.pop();

        if (g > best[st]) continue;
        if (st == goalState) return g;

        for (int d = 0; d < 4; ++d) {
            uint64_t nst = 0;
            int nh = 0;
            for (int r = 0; r < k; ++r) {
                int u = (st >> (r * bits)) & mask;
                int nu = nextPos[r][u][d];
                nst |= (uint64_t(nu) << (r * bits));
                nh = max(nh, distToS[r][nu]);
            }

            auto it = best.find(nst);
            if (it == best.end() || g + 1 < it->second) {
                best[nst] = g + 1;
                pq.push({g + 1 + nh, g + 1, nst});
            }
        }
    }

    return -1;
}

int main() {
    ifstream ifs("inputs/day10.txt");
    string row;
    vector<vector<string>> grids;
    vector<string> grid;
    while (getline(ifs, row)) {
        if (row.empty()) {
            grids.emplace_back(std::move(grid));
            grid.clear();
        } else {
            grid.emplace_back(std::move(row));
        }
    }
    if (!grid.empty()) {
        grids.emplace_back(std::move(grid));
    }

    ll res = 1;
    for (const auto& g : grids) {
        int steps = solveGrid(g);
        res *= steps;
    }
    cout << res << '\n';
    return 0;
}
