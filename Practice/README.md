# C++17 interview practice

Each program contains an explanation, a complexity estimate, and a small set of assertions. Run each file separately because each defines its own `main`. Leave assertions enabled.

## Run the examples

From the repository root, run one exercise with GCC.

```sh
g++ -std=c++17 -Wall -Wextra Practice/Grid/shortest_bridge.cpp -o /tmp/bridge-check && /tmp/bridge-check
```

To run the whole collection with Bash and GCC on Linux, use a temporary build directory. The loop stops at the first failure.

```bash
(
  set -eu
  build=$(mktemp -d)
  trap 'rm -rf "$build"' EXIT
  for source in Practice/*/*.cpp; do
    echo "$source"
    g++ -std=c++17 -Wall -Wextra -Werror -D_GLIBCXX_ASSERTIONS \
      -fsanitize=undefined -fno-sanitize-recover=all "$source" -o "$build/check"
    "$build/check"
  done
)
```

## Choosing a queue for graph problems

| Problem | Initial queue | When to enqueue |
| --- | --- | --- |
| Nearest gate | All gates | First visit to an empty room |
| Shortest bridge | All cells of just one island | First visit to each water cell |
| Safe vertices | All terminal vertices | When every outgoing neighbor is safe |
| Course order | Courses without prerequisites | When the final prerequisite is completed |
| Minimum obstacles | Top-left cell | Whenever the removal cost improves, push zero-cost moves to the front and unit-cost moves to the back |

## Exercise index

### Grid traversal and matrix problems

- [Find the nearest gate for every room](Grid/gate_distances.cpp)
- [Connect two islands with the fewest water flips](Grid/shortest_bridge.cpp)
- [Count land cells trapped away from the boundary](Grid/enclaves.cpp)
- [Measure all exposed edges in a binary grid](Grid/island_perimeter.cpp)
- [Find the shortest eight-direction path through open cells](Grid/binary_maze.cpp)
- [Minimize obstacle removals with zero-one BFS](Grid/minimum_obstacles.cpp)
- [Find the area of the largest all-one square](Grid/largest_square.cpp)

### Graph algorithms

- [Identify vertices that cannot reach a directed cycle](Graphs/safe_vertices.cpp)
- [Find the lexicographically first valid course schedule](Graphs/course_order.cpp)
- [Check whether an undirected graph admits two colors](Graphs/bipartite.cpp)
- [Reconstruct a shortest route in an unweighted graph](Graphs/unweighted_route.cpp)
- [Compute the time for a signal to reach every vertex](Graphs/network_delay.cpp)
- [Find the first undirected edge that closes a cycle](Graphs/redundant_edge.cpp)
- [Find all minimum-height roots of an undirected tree](Graphs/tree_centers.cpp)

### Sliding windows and prefix sums

- [Find the shortest nonempty subarray reaching a target sum](Windows/shortest_target.cpp)
- [Return the maximum of every fixed-length window](Windows/window_maximum.cpp)
- [Find the shortest substring covering all required bytes](Windows/cover_pattern.cpp)
- [Count subarrays with exactly k distinct integers](Windows/exactly_k_distinct.cpp)
- [Measure the longest substring without repeated bytes](Windows/unique_span.cpp)
- [Maximize consecutive ones after flipping at most k zeros](Windows/longest_ones.cpp)
- [Maximize the frequency attainable with unit increments](Windows/equalize_frequency.cpp)

### Dynamic programming

- [Compute the minimum number of single-character edits](DynamicProgramming/edit_distance.cpp)
- [Minimize the number of coins for an exact amount](DynamicProgramming/coin_change.cpp)
- [Measure the longest strictly increasing subsequence](DynamicProgramming/increasing_subsequence.cpp)
- [Choose nonadjacent houses on a circular street](DynamicProgramming/circular_houses.cpp)
- [Decide whether a string can be segmented into dictionary words](DynamicProgramming/word_break.cpp)
- [Maximize trading profit with a one-day cooldown after each sale](DynamicProgramming/stock_cooldown.cpp)
- [Maximize value under a weight limit with each item available once](DynamicProgramming/knapsack.cpp)

### Binary search

- [Minimize ship capacity under a delivery deadline](Search/shipping_capacity.cpp)
- [Maximize minimum separation when placing k items](Search/placement_distance.cpp)
- [Select the kth smallest entry in a row- and column-sorted matrix](Search/sorted_matrix_rank.cpp)
- [Find the median of two sorted arrays without merging](Search/median_two_arrays.cpp)
- [Locate the only unpaired value in a sorted array](Search/singleton_pairing.cpp)
- [Find the kth missing positive integer](Search/missing_positive.cpp)
- [Compute the floor square root without floating point](Search/integer_root.cpp)

### Stacks

- [Find the largest rectangle under a histogram](Stacks/histogram_rectangle.cpp)
- [Count the days until a strictly warmer reading](Stacks/warmer_days.cpp)
- [Compute trapped rainwater by closing basins](Stacks/rainwater.cpp)
- [Remove k digits to obtain the smallest decimal number](Stacks/remove_digits.cpp)
- [Simulate collisions between oppositely moving asteroids](Stacks/asteroid_collisions.cpp)
- [Measure the longest balanced parentheses substring](Stacks/valid_parentheses_span.cpp)
- [Sum the minimum values of all contiguous subarrays](Stacks/subarray_minimums.cpp)
