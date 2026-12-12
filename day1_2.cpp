#include <iostream>
#include <unordered_map>
#include <string>
#include <fstream>

using namespace std;
using ll = long long;

int main() {
    unordered_map<string, int> cnt;
    ifstream ifs("inputs/day1.txt");
    string id;
    while (getline(ifs, id)) {
        cnt[id]++;
    }

    ll one = LLONG_MAX, two = LLONG_MAX, three = LLONG_MAX;
    string sOne = "1", sTwo = "1", sThree = "1";
    for (auto& [k, v] : cnt) {
        if (v <= one) {
            three = two; two = one; one = v;
            sThree = sTwo, sTwo = sOne; sOne = k;
        } else if (v <= two) {
            three = two; two = v;
            sThree = sTwo, sTwo = k;
        } else if (v <= three) {
            three = v;
            sThree = k;
        }
    }

    cout << stoll(sOne) * stoll(sTwo) * stoll(sThree) << '\n';
}