// 0013. Roman to Integer
// https://leetcode.com/problems/roman-to-integer/

#include <algorithm>
#include <climits>
#include <cmath>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

class Solution {
public:
    int romanToInt(string s) {
        int num = 0;
        char next;
        for (int i = 0; i < s.size(); i++) {
            next = (i > s.size()) ? ' ' : s[i + 1];
            std::cout << s[i] << endl;
            std::cout << next << endl;
            switch (s[i]) {
                case 'M': 
                    num += 1000;
                    break;
                case 'D':
                    num += 500;
                    break;
                case 'C': {
                    if (next == 'D') {
                        num += 400;
                        i++;
                    } else if (next == 'M') {
                        num += 900;
                        i++;
                    } else {
                        num += 100;
                    }
                    break;
                }
                case 'L':
                    num += 50;
                    break;
                case 'X': {
                    if (next == 'L') {
                        num += 40;
                        i++;
                    } else if (next == 'C') {
                        num += 90;
                        i++;
                    } else {
                        num += 10;
                    }
                    break;
                }
                case 'V':
                    num += 5;
                    break;
                case 'I': {
                    if (next == 'V') {
                        num += 4;
                        i++;
                    } else if (next == 'X') {
                        num += 9;
                        i++;
                    } else {
                        num += 1;
                    }
                    break;
                }
            }
        }
        return num;
    }
};

#ifdef LOCAL
// Build & run: clang++ -std=c++17 -DLOCAL solution.cpp -o /tmp/sol && /tmp/sol
int main() {
    Solution s;
    // quick checks, e.g.:
    // cout << s.lengthOfLongestSubstring("abcabcbb") << " (expect 3)\n";
    return 0;
}
#endif
