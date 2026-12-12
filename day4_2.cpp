#include <iostream>
#include <fstream>
using namespace std;
using ll = long long;

int main() {
    ifstream ifs("inputs/day4.txt");
    string line, input;
    while (ifs >> line) {
        input += line;
    }

    for (int step = 6; step <= input.size(); ++step) {
        bool flag = true;
        for (int j = 0; j < step; ++j) {
            char curr = '?';
            for (int k = j; k < input.size(); k += step) {
                if (input[k] == '?') continue;
                if (input[k] != curr) {
                    if (curr == '?') curr = input[k];
                    else {flag = false; break;}
                }
            }
            if (!flag) break;
        }

        if (flag) {
            cout << step << '\n';
            break;
        }
    }
}