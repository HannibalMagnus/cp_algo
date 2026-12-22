import random

max_n = 20

n = random.randint(10, 12)

print(1)

fact = 1
for i in range(1, n + 1):
    fact *= i

s = list(str(fact))

for i in range(9):
    s[random.randint(0, len(s) - 1)] = '?'

for c in s:
    print(c, end="")
print()
