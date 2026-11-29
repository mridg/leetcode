// 0217. Contains Duplicate
// https://leetcode.com/problems/contains-duplicate/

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
    bool hasDuplicate(vector<int>& nums) {
        std::set<int> unique(nums.begin(), nums.end());

        if (nums.size() > unique.size()) {
            return true;
        } 
        return false;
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
