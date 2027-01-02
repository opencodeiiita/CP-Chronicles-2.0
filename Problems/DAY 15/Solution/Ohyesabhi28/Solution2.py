# Finding Borders: follow the KMP prefix table from the longest border
# to its own longest border, then reverse to get increasing lengths.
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


def borders(s):
    table = prefix_table(s)
    length = table[-1]
    result = []
    while length:
        result.append(length)
        length = table[length - 1]
    result.reverse()
    return result


if __name__ == "__main__":
    print(" ".join(map(str, borders(sys.stdin.buffer.readline().strip()))))
