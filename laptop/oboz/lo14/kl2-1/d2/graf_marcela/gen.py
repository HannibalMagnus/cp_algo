import random

max_n = 5
max_a = 5

n = random.randint(2, max_n)
# n = 7
print(n)
for i in range(n):
    print(random.randint(1, max_a), end=" ")
print()

for i in range(2, n + 1):
    print(f"{random.randint(1, i - 1)} {i}")
