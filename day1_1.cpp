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

    ll one = 1, two = 1, three = 1;
    string sOne, sTwo, sThree;
    for (auto& [k, v] : cnt) {
        if (v >= one) {
            three = two; two = one; one = v;
            sThree = sTwo, sTwo = sOne; sOne = k;
        } else if (v >= two) {
            three = two; two = v;
            sThree = sTwo, sTwo = k;
        } else if (v >= three) {
            three = v;
            sThree = k;
        }
    }

    cout << stoi(sOne) * stoi(sTwo) * stoi(sThree) << '\n';
}