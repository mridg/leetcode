// 0136. Single Number
// https://leetcode.com/problems/single-number/

#include <algorithm>
#include <climits>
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

using namespace std;
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        unordered_set<int> seen;
        for (int i = 0; i < nums.size(); i++) {
            auto [wtv, tf] = seen.insert(nums[i]);
            if (!tf) {
                seen.erase(nums[i]);
                cout << nums[i] << endl;
            }
        }
        cout << *seen.begin() << endl;
        return *seen.begin();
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
