# LRU Cache Engine (from scratch, C++)

A generic in-memory Least Recently Used (LRU) cache implemented from scratch
in C++ — no `std::list`, no `unordered_map`-based shortcuts beyond the hash
map itself, no external libraries. Includes an interactive CLI for manual
testing plus hit/miss tracking.

## Problem

A hash map alone gives O(1) lookup but no way to know what's "least
recently used" without scanning every entry. A linked list alone gives you
ordering but O(n) lookup. This project combines both — a hash map for O(1)
key lookup, and a doubly linked list for O(1) reordering — so that **both
`get` and `put` run in O(1) time**, including eviction.

## Features

- O(1) `get`, `put`, and eviction — verified, not just claimed (see Testing below)
- Doubly linked list with dummy head/tail sentinel nodes, removing all
  empty-list / single-node edge cases from the insert/remove logic
- Hit/miss tracking with a live hit-rate stat
- Interactive CLI for manual testing and demonstration
- Input validation (rejects non-numeric or non-positive capacity, malformed commands)

## Build & Run

```bash
g++ -std=c++17 -O2 -Wall -o lru_cache lru_cache.cpp
./lru_cache [capacity]     # capacity defaults to 3 if omitted
```

## Commands

```
put <key> <value>   Insert or update a key (single-word key/value)
get <key>           Look up a key (counts as a hit or a miss)
view                Show current cache contents, MRU -> LRU
stats               Show hit/miss counts and hit rate
help                Show available commands
exit                Quit
```

## Sample run

```
$ ./lru_cache 2
LRU Cache CLI (capacity = 2). Type 'help' for commands.

> put 1 A
Cache [MRU -> LRU], capacity 2/1 used: [1:A]

> put 2 B
Cache [MRU -> LRU], capacity 2/2 used: [2:B] [1:A]

> get 1
HIT: A
Cache [MRU -> LRU], capacity 2/2 used: [1:A] [2:B]

> put 3 C
  (evicted "2" -- least recently used)
Cache [MRU -> LRU], capacity 2/2 used: [3:C] [1:A]

> get 2
MISS
Cache [MRU -> LRU], capacity 2/2 used: [3:C] [1:A]

> stats
Hits: 1  Misses: 1  Hit rate: 50.0%
```

Note how `get 1` bumped key `1` to most-recently-used, so when the cache hit
capacity on `put 3`, key `2` was evicted instead of key `1`.

## Design notes

- **Why dummy sentinel nodes?** Without them, insert/remove logic needs
  explicit checks for "is the list empty" and "is this the only node."
  Sentinels make every node (real or dummy) always have a valid `prev` and
  `next`, so the same code path handles every case.
- **Why not `std::list`?** The goal was to actually implement the pointer
  manipulation myself rather than rely on a built-in container — that's
  the part of this project that demonstrates understanding, not just usage.

## Testing

Verified manually against:
- A classic multi-eviction sequence (capacity 2, 4 keys) with hand-traced
  expected hits/misses/evictions
- Updating an existing key (must bump recency, must NOT trigger eviction)
- Capacity 1 (every `put` evicts the previous item)
- `get` on a key never inserted (clean miss, no crash)
- Malformed input (missing value on `put`)
- Capacity 0 / negative capacity (rejected with a message, falls back to default)

## Possible extensions

- TTL-based expiry (time-based eviction, Redis-style)
- Thread-safety for concurrent access
- Alternative eviction policies (LFU, FIFO) for comparison
