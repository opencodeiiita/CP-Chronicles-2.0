# Approach:
# 1. Work backwards from array b to array a by reversing the merging operation.
# 2. Sort array a in ascending order so its largest remaining element is at the end.
# 3. Convert array b into a max-heap using negative values.
# 4. Repeatedly extract the largest element x from b and compare it with
#    the largest remaining element of a.
# 5. If x == top_a, match the elements and remove the element from a.
# 6. If x < top_a, the transformation is impossible, so mark the answer "No".
# 7. If x > top_a, split x into floor(x/2) and ceil(x/2), then push
#    both elements back into the heap.
# 8. Stop if the heap contains more elements than the remaining elements
#    in a, because no valid matching is possible.
# 9. If both arrays are completely matched, output "Yes"; otherwise, output "No".
#
# Time Complexity: O(n log n) per test case.
# Space Complexity: O(n) per test case.


import sys
from heapq import heapify, heappop, heappush


def solve():
    data = iter(map(int, sys.stdin.buffer.read().split()))
    t = next(data)
    results = []

    for _ in range(t):
        n = next(data)
        m = next(data)

        a = [next(data) for _ in range(n)]
        b = [-next(data) for _ in range(m)]

        if m > n:
            results.append("No")
            continue

        a.sort()
        heapify(b)

        remaining = n
        possible = True

        while b:
            if len(b) > remaining:
                possible = False
                break

            x = -heappop(b)
            top_a = a[remaining - 1]

            if x == top_a:
                remaining -= 1
            elif x < top_a:
                possible = False
                break
            else:
                half = x // 2
                heappush(b, -half)
                heappush(b, -(x - half))

        if remaining != 0:
            possible = False

        results.append("Yes" if possible else "No")

    sys.stdout.write("\n".join(results))


if __name__ == "__main__":
    solve()


# Time Complexity: O(n log n) per test case.
# Space Complexity: O(n).
