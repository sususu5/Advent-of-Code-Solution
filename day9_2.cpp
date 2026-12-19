#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <numeric>
#include <unordered_map>
using namespace std;
using ll = long long;

struct UnionFind {
    vector<int> fa, sz;

    UnionFind(int n) : fa(n), sz(n, 1) {
        iota(fa.begin(), fa.end(), 0);
    }

    int find(int x) {
        if (fa[x] != x) {
            fa[x] = find(fa[x]);
        }
        return fa[x];
    }

    void merge(int x, int y) {
        int px = find(x), py = find(y);
        if (px == py) return;
        if (sz[px] < sz[py]) swap(px, py);
        fa[py] = px;
        sz[px] += sz[py];
    }

    bool same(int x, int y) {
        return find(x) == find(y);
    }
};

int main() {
    unordered_map<int, char> dirChar = {
        {0b1010, '|'}, {0b0101, '-'},
        {0b1100, 'L'}, {0b0110, 'F'},
        {0b0011, '7'}, {0b1001, 'J'}
    };
    unordered_map<char, int> charDir = {
        {'|', 0b1010}, {'-', 0b0101},
        {'L', 0b1100}, {'F', 0b0110},
        {'7', 0b0011}, {'J', 0b1001}
    };
    vector<int> bitOf = {1, 3, 2, 0};
    unordered_map<char, int> ms = {
        {'|', 2}, {'-', 3}, {'F', 5},
        {'7', 7}, {'L', 11}, {'J', 13}
    };

    ifstream ifs("inputs/day9.txt");
    vector<string> grid;
    string row;
    while (ifs >> row) grid.emplace_back(row);

    int m = grid.size(), n = grid[0].size(), cc = 0;
    UnionFind uf(m * n);
    vector<vector<int>> vEdges(m - 1, vector<int>(n, 0));
    vector<vector<int>> hEdges(m, vector<int>(n - 1, 0));

    auto id = [&](int i, int j) -> int {
        return i * n + j;
    };
    auto getEdge = [&](int i, int j, int d) -> int {
        if (d == 0) {return (i == m - 1) ? -1 : vEdges[i][j];}
        if (d == 1) {return (i == 0) ? -1 : vEdges[i - 1][j];}
        if (d == 2) {return (j == n - 1) ? -1 : hEdges[i][j];}
        return (j == 0) ? -1 : hEdges[i][j - 1];
    };
    auto setEdge = [&](int i, int j, int d, int val) -> bool {
        int* e = nullptr;
        int u = id(i, j), v = -1;
        if (d == 0 && i < m - 1) {e = &vEdges[i][j]; v = id(i + 1, j);}
        else if (d == 1 && 0 < i) {e = &vEdges[i - 1][j]; v = id(i - 1, j);}
        else if (d == 2 && j < n - 1) {e = &hEdges[i][j]; v = id(i, j + 1);}
        else if (d == 3 && 0 < j) {e = &hEdges[i][j - 1]; v = id(i, j - 1);}
        if (!e || *e == val) return false;
        *e = val;
        if (val == 1) uf.merge(u, v);
        return true;
    };

    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (grid[i][j] == '#') {
                for (int d = 0; d < 4; ++d) {
                    setEdge(i, j, d, -1);
                }
                continue;
            }
            ++cc;
            if (charDir.contains(grid[i][j])) {
                int mask = charDir[grid[i][j]];
                for (int d = 0; d < 4; ++d) {
                    setEdge(i, j, d, (mask >> bitOf[d] & 1) ? 1 : -1);
                }
            }
        }
    }

    while (true) {
        bool changed = false;

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == '#') continue;
                int onCnt = 0, unkCnt = 0;
                for (int d = 0; d < 4; ++d) {
                    int e = getEdge(i, j, d);
                    if (e == 1) ++onCnt;
                    else if (e == 0) ++unkCnt;
                }

                if (unkCnt == 0) continue;
                if (onCnt == 2) {
                    for (int d = 0; d < 4; ++d) {
                        if (getEdge(i, j, d) == 0) {
                            changed |= setEdge(i, j, d, -1);
                        }
                    }
                } else if (onCnt + unkCnt == 2) {
                    for (int d = 0; d < 4; ++d) {
                        if (getEdge(i, j, d) == 0) {
                            changed |= setEdge(i, j, d, 1);
                        }
                    }
                }
            }
        }

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n - 1; ++j) {
                if (hEdges[i][j] == 0) {
                    int ru = uf.find(id(i, j)), rv = uf.find(id(i, j + 1));
                    if (ru == rv && uf.sz[ru] < cc) {
                        hEdges[i][j] = -1;
                        changed = true;
                    }
                }
            }
        }
        for (int i = 0; i < m - 1; ++i) {
            for (int j = 0; j < n; ++j) {
                if (vEdges[i][j] == 0) {
                    int ru = uf.find(id(i, j)), rv = uf.find(id(i + 1, j));
                    if (ru == rv && uf.sz[ru] < cc) {
                        vEdges[i][j] = -1;
                        changed = true;
                    }
                }
            }
        }
        if (!changed) break;
    }

    ll res = 0;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (grid[i][j] == '#') continue;
            int mask = 0;
            for (int d = 0; d < 4; ++d) {
                if (getEdge(i, j, d) == 1) {
                    mask |= (1 << bitOf[d]);
                }
            }
            grid[i][j] = dirChar[mask];
            ll factor = 1LL + i + j * 1000LL;
            res += ms[grid[i][j]] * factor;
        }
    }
    cout << res << '\n';
}