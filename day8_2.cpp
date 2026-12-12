#include <cmath>
#include <iostream>
#include <string>
using namespace std;

using ll = long long;

char get_char(const string& seed, ll p) {
    ll L0 = seed.size();
    while (p > L0) {
        ll rem = p - L0;
        ll N = static_cast<ll>(sqrt(static_cast<long double>(2 * rem)));
        while (N * (N + 1) / 2 < rem) ++N;
        while ((N - 1) * N / 2 >= rem) --N;

        ll L_prev = L0 + (N - 1) * N / 2;
        p = L_prev + 2 * N - p;
    }
    return seed[p - 1];
}

int main() {
    string seed = "smqnhbjc";
    ll start = 1531 + 100000000000000LL;
    int len = 16;

    string ans;
    for (int i = 0; i < len; ++i) {
        ans += get_char(seed, start + i);
    }
    cout << ans << '\n';
}