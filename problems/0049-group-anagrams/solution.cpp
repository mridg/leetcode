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

// IN PROGRESS: does not compile yet (work-in-progress attempt, kept as-is)
using namespace std;
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        // set of sets
        std::unordered_set<std::unordered_set<char>> words;
        std::unordered_map<unordered_set<char>, int> orderer;
        std::unordered_set<char> letters;
        std::vector<std::vector<string>> output;
        for (int i = 0; i < strs.length(); i++) {
            letters.insert(strs[i]); 
            auto [wtv, inserted] = words.insert(letters); // insert copies by default
            if (inserted) {
                orderer[letters] = output.end()
                output.insert(output.end(), [strs[i]]);
            } else {
                ouptut[letters].insert(output[letters].end(), strs[i])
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
