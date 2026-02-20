# Problem: B. Sum of Digits
# URL: https://codeforces.com/contest/102/problem/B

n = (input())

nArr = list(n)
counter = 0
while len(nArr) != 1:
    acc = 0
    for digit in nArr:
        acc += int(digit)
    nArr = list(str(acc))
    counter +=1

print(counter)
