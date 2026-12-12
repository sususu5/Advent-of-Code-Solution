#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <unordered_set>
using namespace std;
using pii = pair<int, int>;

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

    auto bfs = [&](int start) {
        unordered_map<int, int> dist;
        queue<int> q;
        dist[start] = 0;
        q.push(start);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (dist.count(v)) continue;
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
        return dist;
    };

    vector<int> corners;
    for (auto& [u, nbrs] : adj) {
        if (nbrs.size() == 2) corners.push_back(u);
    }

    int c0 = corners[0];
    auto d0 = bfs(c0);
    int c1 = corners[1];
    for (int i = 2; i < (int)corners.size(); ++i) {
        if (d0[corners[i]] < d0[c1]) c1 = corners[i];
    }
    int D = d0[c1];
    auto d1 = bfs(c1);

    auto getPos = [&](int u) -> pii {
        int x = (d0[u] - d1[u] + D) / 2;
        int y = d0[u] - x;
        return {x, y};
    };

    auto transform = [](int type, pii p) -> pii {
        auto [x, y] = p;
        switch (type) {
            case 0: return { x,  y};
            case 1: return {-x,  y};
            case 2: return { x, -y};
            case 3: return {-x, -y};
            case 4: return { y,  x};
            case 5: return {-y,  x};
            case 6: return { y, -x};
            case 7: return {-y, -x};
        }
        return {0, 0};
    };

    pii p1 = getPos(1), p2 = getPos(2), p3 = getPos(3), pq = getPos(2026);
    const pii t1 = {47, 30}, t2 = {29, 59}, t3 = {56, 35};

    for (int t = 0; t < 8; ++t) {
        auto [x1, y1] = transform(t, p1);
        int dx = t1.first - x1;
        int dy = t1.second - y1;

        auto [x2, y2] = transform(t, p2);
        auto [x3, y3] = transform(t, p3);
        if (x2 + dx == t2.first && y2 + dy == t2.second &&
            x3 + dx == t3.first && y3 + dy == t3.second) {
            auto [xq, yq] = transform(t, pq);
            cout << (xq + dx) << "," << (yq + dy) << '\n';
            break;
        }
    }
}