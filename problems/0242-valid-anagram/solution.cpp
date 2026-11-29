// 0242. Valid Anagram
// https://leetcode.com/problems/valid-anagram/

#include <algorithm>
#include <climits>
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
    bool isAnagram(string s, string t) {
        // some quick return cases
        if (s == t) { 
            return true;
        } else if (s.length() != t.length()) {
            return false;
        }

        std::unordered_map<char, int> ess, tee;

        for (int i = 0; i < s.length(); i++) {
            ess[s[i]]++;
            tee[t[i]]++;
        }

        return (ess == tee);
    }
};

#ifdef LOCAL
#include <iostream>
// Build & run: clang++ -std=c++17 -DLOCAL solution.cpp -o /tmp/sol && /tmp/sol
int main() {
    Solution s;
    // quick checks, e.g.:
    // cout << s.lengthOfLongestSubstring("abcabcbb") << " (expect 3)\n";
    return 0;
}
#endif
