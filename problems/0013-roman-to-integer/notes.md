---
id: 13
title: "Roman to Integer"
url: https://leetcode.com/problems/roman-to-integer/
difficulty: easy            # easy | medium | hard
category: math-geometry     # NeetCode category slug, e.g. sliding-window
patterns: [string, hashmap] # extra tags, e.g. [hashmap, two-pointers]
first_solved: 2026-12-05
status: solved-alone        # solved-alone | solved-with-hint | needed-solution | mastered
confidence: 2               # 1 shaky · 2 okay · 3 solid
time_minutes: null
next_review: 2026-12-12
reviews: []                 # - { date: YYYY-MM-DD, result: good | struggled }
---

# 0013. Roman to Integer

**Problem (one line):** Convert a Roman numeral string to its integer value.

## Approach

<!-- Walk through the idea in plain words before the code. -->

## Complexity

- Time: O()
- Space: O()

## Key Insight

<!-- The one sentence that unlocks this problem. -->

## Mistakes

<!-- What went wrong, where you got stuck, what you'd do differently. -->

## Optimal vs. Mine

<!-- After Accepted: reread the constraints / follow-up line, then check the NeetCode video or editorial.
     One or two lines: how the best solution differs from yours, and the idea you missed. -->

## Review Cues

<!-- Concepts to reach for on review: hints only, no code. Ordered from the big idea
     down to the details; read one at a time and stop once the solution comes back. -->

1. The six subtractive pairs (IV, IX, XL, XC, CD, CM) aren't six special cases. What do they have in common?
2. If you compare each symbol's value with the *next* symbol's value, one rule decides whether to add or subtract. No skipping with `i++` needed.
3. Symbol → value is a lookup. Which container (or a plain `switch`) gives that cleanly?
4. Looking at `i + 1`? The guard has to stop *before* the last index. `std::string` hides an off-by-one here because `s[s.size()]` is `'\0'`.
5. Remove debug `cout`s before submitting. `endl` flushes the output on every call.

## Review Log

| Date | Result | Notes |
|------|--------|-------|
