#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_set>
using namespace std;
using ll = long long;

int main() {
    ifstream ifs("inputs/day5.txt");
    std::string input;
    std::vector<std::string> ops;
    while (ifs >> input) {
        ops.emplace_back(input.substr(1, input.size() - 2));
    }

    std::unordered_set<ll> nums;
    auto dfs = [&](auto&& dfs, ll curr, int cnt) -> void {
        nums.emplace(curr);
        if (cnt >= 3) return;

        for (auto& op : ops) {
            if (op == "oct") {
                ll tmp = curr, octVal = 0, base = 1;
                while (tmp > 0) {
                    octVal += (tmp % 8) * base;
                    tmp /= 8;
                    base *= 10;
                }
                dfs(dfs, octVal, cnt + 1);
            } else if (op == "bksp") {
                dfs(dfs, curr / 10, cnt + 1);
            } else if (op[0] == '*') {
                dfs(dfs, curr * stoll(op.substr(1)), cnt + 1);
            } else if (op[0] == '/') {
                dfs(dfs, curr / stoll(op.substr(1)), cnt + 1);
            } else if (op.size() == 1) {
                if (curr == 0) {
                    dfs(dfs, op[0] - '0', cnt + 1);
                    continue;
                }

                std::string currStr = to_string(curr);
                std::string nxt = currStr + (char)op[0];
                dfs(dfs, stoll(nxt), cnt + 1);
            } else {
                char val1 = op[0], val2 = op[3];
                std::string currStr = to_string(curr);
                for (auto& ch : currStr) {
                    if (ch == val1) ch = val2;
                }
                dfs(dfs, stoll(currStr), cnt + 1);
            }
        }
    };
    dfs(dfs, 0, 0);

    ll res = 0;
    for (auto& num : nums) res += num;
    cout << res << '\n';
}