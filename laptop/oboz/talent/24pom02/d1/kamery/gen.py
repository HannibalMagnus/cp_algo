import random

max_n = 5

n = random.randint(1, max_n)
print(n)
for i in range(1, n):
    print(f"{random.randint(1, i)} {i + 1}")
for i in range(n):
    print(random.randint(0, 1), end=" ")
print()

