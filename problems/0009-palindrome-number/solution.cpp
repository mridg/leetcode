// 0009. Palindrome Number
// https://leetcode.com/problems/palindrome-number/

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
    bool isPalindrome(int x) {
        if (x < 0) {
            return 0;
        } else if (x < 10) {
            return 1;
        }

        std::string str = std::to_string(x);
        int front, back;
        int sizer = std::pow(10, (str.size() - 1));
        while (x > 1) {
            front = x / sizer;
            back = x % 10;
            if (front != back) {
                return 0;
            }
            x -= (sizer * front);
            x /= 10;
            sizer /= 100;
        }
        return 1;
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
