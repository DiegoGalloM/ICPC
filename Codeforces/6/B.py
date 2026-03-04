# Problem: B. President's Office
# URL: https://codeforces.com/contest/6/problem/B

import sys
read = sys.stdin.readline

n, m, color = list(read().split())
matrix = []

deputies = set()

directions = [(-1,0), (1,0), (0,-1), (0,1)]

for i in range(int(n)):
    row = list(input().strip())

    matrix.append(row)

for i in range(int(n)):
    for j in range(int(m)):
        if matrix[i][j] == color:
            #Search in each of the directions
            for x, y in directions:
                new_r = i + x
                new_c = j + y
                if 0 <= new_r < int(n) and 0 <= new_c < int(m):
                    neighbor = matrix[new_r][new_c]
                    if neighbor != "." and neighbor != color:
                        deputies.add(neighbor)

print(len(deputies))
