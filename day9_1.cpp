#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <bit>
using namespace std;
using pii = pair<int, int>;
using ll = long long;

int main() {
    unordered_map<unsigned, char> dirChar = {
        {0b1010, '|'}, {0b0101, '-'},
        {0b1100, 'L'}, {0b0110, 'F'},
        {0b0011, '7'}, {0b1001, 'J'}
    };
    vector<pii> dirs = {
        {1, 0}, {-1, 0}, 
        {0, 1}, {0, -1}
    };
    unordered_map<char, int> ms = {
        {'|', 2}, {'-', 3}, {'F', 5},
        {'7', 7}, {'L', 11}, {'J', 13}
    };
    int bitOf[4] = {1, 3, 2, 0};

    ifstream ifs("inputs/day9.txt");
    vector<string> grid;
    string row;
    while (ifs >> row) {
        grid.emplace_back(row);
    }
    int m = grid.size(), n = grid[0].size();
    if (grid[0][0] == '.') grid[0][0] = 'F';
    if (grid[0][n - 1] == '.') grid[0][n - 1] = '7';
    if (grid[m - 1][0] == '.') grid[m - 1][0] = 'L';
    if (grid[m - 1][n - 1] == '.') grid[m - 1][n - 1] = 'J';

    bool flag;
    while (1) {
        flag = false;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] != '.') continue;
                unsigned state = 0, blocked = 0;
                for (int k = 0; k < 4; ++k) {
                    int dx = i + dirs[k].first, dy = j + dirs[k].second;
                    if (dx < 0 || m <= dx || dy < 0 || n <= dy || grid[dx][dy] == '#') {
                        blocked |= (1 << bitOf[k]);
                        continue;
                    }
                    if (grid[dx][dy] == '.') continue;

                    unsigned before = state;
                    if (k == 0 && (grid[dx][dy] == '|' || grid[dx][dy] == 'L' || grid[dx][dy] == 'J')) state |= (1 << 1);
                    if (k == 1 && (grid[dx][dy] == '|' || grid[dx][dy] == 'F' || grid[dx][dy] == '7')) state |= (1 << 3);
                    if (k == 2 && (grid[dx][dy] == '-' || grid[dx][dy] == '7' || grid[dx][dy] == 'J')) state |= (1 << 2);
                    if (k == 3 && (grid[dx][dy] == '-' || grid[dx][dy] == 'F' || grid[dx][dy] == 'L')) state |= (1 << 0);
                    if (state == before) blocked |= (1 << bitOf[k]);
                }

                if (popcount(state) == 2) {
                    grid[i][j] = dirChar[state];
                    flag = true;
                } else if (popcount(blocked) == 2) {
                    grid[i][j] = dirChar[0b1111 ^ blocked];
                    flag = true;
                }
            }
        }
        if (!flag) break;
    }

    ll res = 0;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (!ms.contains(grid[i][j])) continue;
            ll factor = 1LL + i + j * 1000LL;
            res += ms[grid[i][j]] * factor;
        }
    }
    cout << res << '\n';
}