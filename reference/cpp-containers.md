# C++ Containers: When to Use What

A quick reference for choosing an STL container on LeetCode-style problems.
`n` = number of elements. Unless noted, costs are worst case. **avg** = average case
for hash containers. **amort.** = amortized (an occasional step is slow, but the cost
averages out over many operations).

## Decision guide

Start from the question you need answered most often:

| I mostly need to… | Reach for | Why |
|---|---|---|
| Index by position, append at the end | `vector` | Contiguous memory, O(1) index, cache-friendly. The default choice. |
| Ask "have I seen x?" | `unordered_set` | O(1) avg lookup |
| Map key → value / count things | `unordered_map` | O(1) avg lookup/insert |
| Count small fixed alphabets (`a`–`z`, ASCII) | `int cnt[26]` / `array<int,26>` / `vector<int>(128)` | Hashing isn't free. Plain arrays are faster and easy to compare with `==`. |
| Keep keys **sorted**, or find nearest / floor / ceiling | `set` / `map` (+ `lower_bound`) | Balanced BST: O(log n) for everything, ordered iteration |
| Allow duplicate keys while staying sorted | `multiset` / `multimap` | Same as above. `erase(value)` removes **all** copies. |
| Repeatedly take the min or max | `priority_queue` | O(1) peek, O(log n) push/pop |
| LIFO: undo, matching brackets, monotonic stack | `stack` (or `vector`) | O(1) push/pop at one end |
| FIFO: BFS | `queue` | O(1) push back / pop front |
| Push/pop at **both** ends: sliding-window max | `deque` | O(1) at both ends, O(1) index |
| O(1) removal from the middle when you hold an iterator | `list` | Iterators stay valid. Classic use: LRU cache (`list` + `unordered_map`) |
| Fixed-size array known at compile time | `array<T,N>` | No heap allocation |
| Dense on/off flags | `vector<bool>` / `bitset<N>` | 1 bit per element |

## Complexity table

| Container | Underlying structure | Access / read | Search (by value) | Insert | Remove | Extra space | Ordered? |
|---|---|---|---|---|---|---|---|
| `array<T,N>` | fixed contiguous block | O(1) by index | O(n); O(log n) if sorted | n/a (fixed size) | n/a | O(n), no overhead | No (keeps your order) |
| `vector<T>` | dynamic contiguous array | O(1) by index | O(n); O(log n) if sorted | back: O(1) amort. · middle: O(n) | back: O(1) · middle: O(n) | O(n); capacity up to ~2× size | No (keeps your order) |
| `string` | like `vector<char>` | O(1) by index | `find`: O(n·m) worst | back: O(1) amort. · middle: O(n) | back: O(1) · middle: O(n) | O(n) | No |
| `deque<T>` | blocks of fixed-size arrays | O(1) by index (slower constant than vector) | O(n) | front/back: O(1) · middle: O(n) | front/back: O(1) · middle: O(n) | O(n) + block table | No |
| `list<T>` | doubly linked list | O(n) (no indexing) | O(n) | O(1) at an iterator | O(1) at an iterator | O(n) + 2 pointers per node | No |
| `forward_list<T>` | singly linked list | O(n) | O(n) | O(1) after an iterator | O(1) after an iterator | O(n) + 1 pointer per node | No |
| `set<T>` / `map<K,V>` | red-black tree | O(log n) `find` | O(log n) (+ `lower_bound`/`upper_bound`) | O(log n) | O(log n) | O(n) + ~3 pointers + color per node | **Yes**, sorted by key |
| `multiset` / `multimap` | red-black tree | O(log n) | O(log n + k) to `count` k copies | O(log n) | O(log n) per element | same as `set` | **Yes** |
| `unordered_set` / `unordered_map` | hash table (buckets + chains) | O(1) avg, O(n) worst | O(1) avg, O(n) worst | O(1) avg (a rehash is O(n), amortized away) | O(1) avg | O(n) + bucket array; heaviest per element | No (order unspecified) |
| `stack<T>` | adapter over `deque` | O(1) `top` only | not supported | O(1) `push` | O(1) `pop` | as the underlying container | n/a |
| `queue<T>` | adapter over `deque` | O(1) `front`/`back` only | not supported | O(1) `push` (back) | O(1) `pop` (front) | as the underlying container | n/a |
| `priority_queue<T>` | binary heap in a `vector` | O(1) `top` only | not supported | O(log n) `push` | O(log n) `pop` (top only) | O(n) | Heap order only |

Other costs worth knowing:

- **Sort a vector:** `sort` is O(n log n) time, O(log n) extra space.
- **Build a heap from n items:** `priority_queue<int> pq(v.begin(), v.end())` is O(n),
  faster than n separate pushes (O(n log n)).
- **Build a `set` from n items:** O(n log n), or O(n) if the input is already sorted.
- **Copying any container** is O(n). Pass `vector<int>&` (or `const&`), not by value.

## Choosing between neighbors

- **`set`/`map` vs `unordered_set`/`unordered_map`.** Use the hash version when all you
  ask is "is it there?" or "what's its value?". Use the tree version when order matters:
  sorted output, "smallest key ≥ x" (`lower_bound`), range queries, or the min/max key
  (`*s.begin()`, `*s.rbegin()`). Trees are O(log n) **guaranteed**. Hashes are O(1)
  **on average**, which is fine on LeetCode.
- **`vector` vs `list`.** Even for "insert in the middle", `vector` often wins in
  practice because contiguous memory is cache-friendly. `list` is worth it only when
  you already hold the iterator and need O(1) removal or splicing, as in LRU cache.
- **`stack` vs `vector`.** Same costs. Use `vector` when you also need to look at
  elements below the top (common in monotonic-stack problems).
- **`priority_queue` vs `set`.** A heap can't remove an arbitrary element or iterate in
  order. If you need "pop the min" *and* "delete this specific item", use a `set`
  (or a `multiset` for duplicates).
- **Hash map vs counting array.** For keys in a small known range (letters, digits,
  ASCII), an array is faster and simpler, and two arrays compare with `==` in O(size).

## Which NeetCode categories use what

| Category | Typical containers |
|---|---|
| Arrays & Hashing | `unordered_map`, `unordered_set`, counting arrays, `vector` |
| Two Pointers / Binary Search | sorted `vector`, `lower_bound` / `upper_bound` |
| Sliding Window | `unordered_map` or count array; `deque` for window max/min |
| Stack | `stack` or `vector` used as a stack |
| Linked List | the problem's own `ListNode*` (not `std::list`) |
| Trees / Tries | the problem's own `TreeNode*`; trie nodes with `array<Node*,26>` |
| Heap / Priority Queue | `priority_queue` (min-heap: `priority_queue<int, vector<int>, greater<int>>`) |
| Graphs | `vector<vector<int>>` adjacency list, `queue` for BFS, `vector<bool>` visited |
| Advanced Graphs | `priority_queue` of `pair<int,int>` (Dijkstra / Prim) |
| Intervals / Greedy | `sort` on `vector<vector<int>>` or `vector<pair<int,int>>` |
| DP | `vector<int>` / `vector<vector<int>>` tables |

## Gotchas

- `m[key]` **inserts** a default value (`0`, `""`) if the key is missing. To check
  without inserting, use `m.count(key)` or `m.find(key) != m.end()`.
  (`contains` is C++20; this repo compiles as C++17.)
- `s.insert(x).second` is `false` when `x` was already present, which lets you check
  and insert in one step.
- `priority_queue` is a **max**-heap by default, and custom comparators read
  "backwards": `greater<int>` gives a **min**-heap.
- `unordered_map<pair<int,int>, …>` doesn't compile without a custom hash. Use
  `map<pair<int,int>, …>`, or encode the pair as one `long long` key.
- Erasing while iterating: `it = m.erase(it);`. Don't `erase(it)` and then `++it`.
- `push_back` can reallocate a vector and **invalidate** all its iterators, pointers
  and references.
- `.size()` is unsigned: `v.size() - 1` on an empty vector wraps around to a huge
  number. Cast to `int` first, or compare with `i + 1 < v.size()`.
- `multiset::erase(value)` removes **every** copy. To remove one copy, use
  `ms.erase(ms.find(value))`.
- Call `reserve(n)` on a `vector` or `unordered_map` when you know the size up front.
  It avoids repeated reallocation or rehashing.

## My takeaways

<!-- Your own words: which of these tripped you up, which you reach for by default. -->
