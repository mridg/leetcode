---
id: 49
title: "Group Anagrams"
url: https://leetcode.com/problems/group-anagrams/
difficulty: medium            # easy | medium | hard
category: arrays-hashing      # NeetCode category slug, e.g. sliding-window
patterns: [hashmap, counting]   # extra tags, e.g. [hashmap, two-pointers]
first_solved: 2026-11-27
status: solved-with-hint   # solved-alone | solved-with-hint | needed-solution | mastered
confidence: 2               # 1 shaky · 2 okay · 3 solid
time_minutes: null
next_review: 2026-12-06
reviews: []                 # - { date: YYYY-MM-DD, result: good | struggled }
---

# 0049. Group Anagrams

**Problem (one line):** Group the strings that are anagrams of each other.

## Approach

<!-- Walk through the idea in plain words before the code. -->

## Complexity

- Time: O()
- Space: O()

## Key Insight

<!-- The one sentence that unlocks this problem. -->

## Mistakes

- First attempt compared each word against every group with `isAnagram`: "it ran out of time".
- "i can't create a map of maps? or mix these hashable data types like that right?"

<!-- What went wrong, where you got stuck, what you'd do differently. -->

## Optimal vs. Mine

<!-- After Accepted: reread the constraints / follow-up line, then check the NeetCode video or editorial.
     One or two lines: how the best solution differs from yours, and the idea you missed. -->

## Review Cues

<!-- Concepts to reach for on review, ordered from big idea to C++ details.
     Read one at a time, and stop once you can see the solution. -->

**The idea**
1. Comparing each word with every group is O(n²). Ask "*which group does this word belong to?*" instead of "*is it an anagram of that one?*"
2. That means computing one **key per word**: the same for every anagram, different for anything else. Then a single hash lookup finds the group.
3. Two ways to build the key: one sorts, the other counts. Which one is O(k) per word?

**C++ things that tripped me up**
4. `unordered_map` keys need `std::hash`. A `map`, `set`, `vector` or `array` doesn't have one, so turn the key into a `string`.
5. The key must be **canonical**. `unordered_map` iteration order is unspecified, so don't build a key by looping over one.
6. A `string` can be used as a plain byte array. Each `char` is a small integer you can `++`. Watch where the counts start.
7. `vector<int> v(26, 0)` vs `v[26]` vs `{26, 0}`: three different things.
8. `insert` returns `{iterator, bool}`. How many hash lookups does each word actually need?
9. Pass strings you only read as `const string&`.

## Review Log

| Date | Result | Notes |
|------|--------|-------|
