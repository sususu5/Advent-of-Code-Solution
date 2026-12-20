#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
using namespace std;
using ll = long long;
using pii = pair<int, int>;

int main() {
    vector<pii> dirs = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };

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
    for (auto& grid : grids) {
        int m = grid.size(), n = grid[0].size(), curr = 0;
        queue<pii> q;
        vector<vector<int>> dist(m, vector<int>(n, INT_MAX));
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == '@') {
                    q.emplace(i, j);
                    dist[i][j] = 0;
                }
            }
        }

        while (!q.empty()) {
            auto [x, y] = q.front();
            q.pop();
            if (grid[x][y] == 'S') {
                curr += dist[x][y];
                grid[x][y] = '#';
                continue;
            }

            for (auto [dx, dy] : dirs) {
                int nx = x + dx, ny = y + dy;
                if (0 <= nx && nx < m && 0 <= ny && ny < n && 
                    grid[nx][ny] != '#' && dist[x][y] + 1 < dist[nx][ny]) {
                    q.emplace(nx, ny);
                    dist[nx][ny] = dist[x][y] + 1;
                }
            }
        }
        res *= curr;
    }
    cout << res << '\n';
}