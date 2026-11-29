// 0049. Group Anagrams
// https://leetcode.com/problems/group-anagrams/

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

using namespace std;
class Solution {
public:
    string vectorer(string s) {
        string out (26, '0');
        for (int i = 0; i < s.length(); i++) {
            out[s[i] - 'a']++;
        }
        return out;
    }

    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        vector<vector<string>> output;
        unordered_map<string, int> mapper;
        string uniqued;
        int index = 0;

        for (int i = 0; i < strs.size(); i++) {
            uniqued = vectorer(strs[i]);
            auto [wtv, tf] = mapper.insert({uniqued, 0});
            if (tf) {
                output.push_back({strs[i]});
                mapper[uniqued] = index;
                index++;
            } else {
                output[mapper[uniqued]].push_back(strs[i]);
            }
        }

        return output;   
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
