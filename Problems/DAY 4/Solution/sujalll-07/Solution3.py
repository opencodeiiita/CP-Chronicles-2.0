# Problem: D. Elections

# Thought Process:
# Add all undecided voters to the first candidate.
# Find the original winner, considering the tie-breaking rule.
# The original winner requires zero exclusions.
# For every other candidate, exclude all candidates
# with smaller indices to receive their votes.
# Maintain a prefix sum to calculate the resulting votes.
# If the accumulated votes are at least the maximum
# original votes, no additional exclusion is required.
# Otherwise, exclude one additional strongest candidate.

# Time Complexity: O(n) per test case.
# Space Complexity: O(n).

# Optimizations:
# Use a running prefix sum instead of recalculating votes.
# Find the maximum vote count only once.
# Avoid sorting and simulating every possible exclusion.

# Potential Mistakes:
# Ignoring the lowest-index tie-breaking rule.
# Forgetting to add undecided voters to the first candidate.
# Using > instead of >= when comparing accumulated votes.
# Forgetting that the original winner needs zero exclusions.

# Learnings:
# Prefix sums efficiently calculate accumulated values.
# Greedy observations can eliminate unnecessary simulation.
# Tie-breaking conditions are important for correctness.

import sys

input = sys.stdin.readline

t = int(input())

for _ in range(t):
    n, c = map(int, input().split())
    a = list(map(int, input().split()))

    a[0] += c

    maximum = max(a)
    winner = a.index(maximum)

    prefix = 0
    result = []

    for i in range(n):
        prefix += a[i]

        if i == winner:
            result.append(0)

        elif prefix >= maximum:
            result.append(i)

        else:
            result.append(i + 1)

    print(*result)