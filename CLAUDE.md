# LeetCode Prep Repo — Orchestrator Guide

This repo tracks the user's LeetCode preparation outside the LeetCode app.
Claude is the **orchestrator**: Claude creates folders/files from templates, maintains
metadata, schedules reviews, updates the dashboard, and handles all git commits/pushes.
The **user writes the notes** (approach, insight, mistakes) and the solution code.

- Language: **C++** (compiled locally with `clang++ -std=c++17`)
- Roadmap: **NeetCode 150** (see `neetcode150.md`), no fixed interview date
- Remote: `origin` → github.com/mridg/leetcode, branch `main`

## Layout

```
CLAUDE.md            this file — conventions Claude follows
README.md            dashboard: progress per category, reviews due, recent activity
neetcode150.md       the full roadmap as a checklist, grouped by category
templates/
  problem/notes.md   template for a problem's notes
  problem/solution.cpp
  pattern.md         template for a pattern/category page
problems/
  NNNN-slug/         one folder per problem (4-digit zero-padded LeetCode id)
    notes.md
    solution.cpp
patterns/
  <category-slug>.md one page per NeetCode category, created on first use
reference/
  cpp-containers.md  STL containers: when to use, complexity table, gotchas
```

Category slugs (match the NeetCode categories):
`arrays-hashing, two-pointers, sliding-window, stack, binary-search, linked-list, trees,
heap, backtracking, tries, graphs, advanced-graphs, 1d-dp, 2d-dp, greedy, intervals,
math-geometry, bit-manipulation`

## Workflow: user reports a solved problem

Typical message: "did LC 3, needed a hint, kept forgetting to shrink the window".

1. Create `problems/NNNN-slug/` by copying `templates/problem/`. Slug = kebab-case title.
2. Fill the frontmatter in `notes.md`: id, title, url, difficulty, category, patterns,
   dates, status, confidence, next_review (see Review Schedule). Fill the Problem line.
   Pre-fill anything the user said (e.g. mistakes) **in their words**; leave the rest
   of the reflection sections for the user to write. Never write the insight for them.
3. If `patterns/<category>.md` doesn't exist, create it from `templates/pattern.md`.
   Add the problem to its Problems table.
4. Tick the problem in `neetcode150.md` (if it's on the list) and update README.
   Problems not on the NeetCode 150: pick the closest category, mark them `⁺` on the
   pattern page, and list them under README's "Extra" line (not counted toward 150).
5. Commit and push (see Git).

Infer missing fields sensibly; ask only if status/confidence can't be inferred.

**Post-Accepted routine.** The user likes finding *a* solution on their own and tends
to skip checking for the best one. When they share a solution, compare it with the
problem's stated constraints and the known best complexity, and point out the gap. Give
hints toward the better idea rather than the answer, unless they ask for it. The user
records what they learn in the note's "Optimal vs. Mine" section; don't fill it in for them.

**Review Cues.** Once a problem is accepted, Claude fills the note's "Review Cues" section:
numbered hints that point at the concepts needed (the big idea first, then language/STL
details the user tripped on), **never code or the full solution**. Draw them from where the
user actually got stuck. This is the one reflection section Claude writes.
Status values: `solved-alone`, `solved-with-hint`, `needed-solution`, `mastered`,
plus `in-progress` (attempted, not yet accepted: no review date, shown as `[~]` in the
roadmap and not counted as solved).

The user solves on neetcode.io, so function names may differ from LeetCode's
(e.g. `hasDuplicate` vs `containsDuplicate`). Keep the user's code as-is.
Confidence: `1` shaky, `2` okay, `3` solid.

## Review schedule (flexible, not strict)

Reviews are **suggestions**, not deadlines. Never frame things as "overdue"; say "ready
for review". Prefer showing a review *window* (e.g. "this week") over an exact day.

**First review** after solving:
| status / confidence | next review |
|---|---|
| needed-solution or confidence 1 | ~3 days |
| solved-with-hint or confidence 2 | ~7 days |
| solved-alone and confidence 3 | ~14 days |

**After each review**, append to the `reviews` list in frontmatter and the Review Log, then:
- Went well → roughly double the last interval (3 → 7 → 14 → 30 → 60 days).
- Struggled → back to ~3 days.
- Interval would exceed 60 days and it went well → set `status: mastered`,
  `next_review: null`. It drops out of the rotation.

**When the user asks "what should I review?"**: list problems whose `next_review` is on/before
today, plus those due in the next ~3 days. Cap the suggestion at **3 reviews per day** so
new problems still get attention; prioritize lowest confidence, then oldest due date.
Spread out a backlog rather than dumping it.

## README dashboard

Keep these sections current on every change:
- **Progress**: table per category, `solved / total`, plus overall `x / 150`.
- **Ready for Review**: problems with `next_review` ≤ today + 3 days.
- **Recent Activity**: last ~10 solves/reviews, newest first.

## Git

- Commit after every logical change (one solve, one review, a template edit).
- Message style: `solve: 0003 longest-substring-without-repeating-characters`,
  `review: 0003 (went well)`, `chore: ...` for structure/templates.
- `git pull --rebase` before pushing; push to `origin main`.
- Never commit compiled binaries (see `.gitignore`).

## Compiling a solution locally

`solution.cpp` is LeetCode-style (`class Solution`). To test locally, the user can add a
`main()` under the `#ifdef LOCAL` block and run:
`clang++ -std=c++17 -DLOCAL problems/NNNN-slug/solution.cpp -o /tmp/sol && /tmp/sol`
