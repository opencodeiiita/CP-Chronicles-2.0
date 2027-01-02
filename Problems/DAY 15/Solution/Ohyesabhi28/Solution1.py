# String Matching: KMP keeps the longest matching prefix after each match
# so that overlapping occurrences are counted too.
# Time: O(n + m). Auxiliary space: O(m) for the pattern table.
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


def count_matches(text, pattern):
    if len(pattern) > len(text):
        return 0
    table = prefix_table(pattern)
    matched = count = 0
    for ch in text:
        while matched and ch != pattern[matched]:
            matched = table[matched - 1]
        if ch == pattern[matched]:
            matched += 1
            if matched == len(pattern):
                count += 1
                matched = table[matched - 1]
    return count


if __name__ == "__main__":
    read = sys.stdin.buffer.readline
    print(count_matches(read().strip(), read().strip()))
