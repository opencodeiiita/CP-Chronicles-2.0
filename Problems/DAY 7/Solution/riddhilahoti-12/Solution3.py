
import heapq

# Approach:
# Work backwards from array b to array a.
# Split the largest number x into x//2 and (x+1)//2.
# If the largest number in b matches the largest number
# in a, remove both.
# If the largest number in b is smaller than the largest
# number in a, the transformation is impossible.

t = int(input())

for _ in range(t):
    n, m = map(int, input().split())

    a = list(map(int, input().split()))
    b = list(map(int, input().split()))

    # Python heapq is a min-heap.
    # Negative values allow us to simulate a max-heap.
    heap_a = [-x for x in a]
    heap_b = [-x for x in b]

    heapq.heapify(heap_a)
    heapq.heapify(heap_b)

    possible = True

    while heap_b:
        if not heap_a:
            possible = False
            break

        largest_b = -heap_b[0]
        largest_a = -heap_a[0]

        if largest_b < largest_a:
            possible = False
            break

        elif largest_b == largest_a:
            heapq.heappop(heap_a)
            heapq.heappop(heap_b)

        else:
            heapq.heappop(heap_b)

            x = largest_b

            left = x // 2
            right = (x + 1) // 2

            heapq.heappush(heap_b, -left)
            heapq.heappush(heap_b, -right)

    if heap_a:
        possible = False

    print("Yes" if possible else "No")


# Time Complexity: O((n + m) log(n + m)).
# Space Complexity: O(n + m).
