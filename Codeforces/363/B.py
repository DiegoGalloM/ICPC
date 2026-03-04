# Problem: B. Fence
# URL: https://codeforces.com/contest/363/problem/B

import sys
read = sys.stdin.readline

n, k = map(int, read().split())
heights = list(map(int, read().split()))

window_sum = sum(heights[:k])
min_sum = window_sum
min_index = 0

for i in range(k, n):
    window_sum += heights[i] - heights[i - k]
    if window_sum < min_sum:
        min_sum = window_sum
        min_index = i - k + 1

print(min_index + 1)