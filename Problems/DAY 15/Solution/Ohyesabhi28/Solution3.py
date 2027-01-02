# Finding Periods: p is a period exactly when s[p:] equals s[:n-p].
# Each border of length b gives a period n-b, even for a partial last copy.
# Time: O(n) plus output. Space: O(n).
import sys


def prefix_table(s):
    # table[i] is the longest proper border length of s[:i + 1].
    table = [0] * len(s)
    matched = 0
    for i in range(1, len(s)):
        while matched and s[i] != s[matched]:
            matched = table[matched - 1]
        if s[i] == s[matched]:
            matched += 1
        table[i] = matched
    return table


def periods(s):
    table = prefix_table(s)
    length = table[-1]
    result = []
    while length:
        result.append(len(s) - length)
        length = table[length - 1]
    result.append(len(s))  # The whole string is always a period.
    return result


if __name__ == "__main__":
    print(" ".join(map(str, periods(sys.stdin.buffer.readline().strip()))))
