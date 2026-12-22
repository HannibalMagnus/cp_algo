import random

max_n = 10
max_a = 100

n = random.randint(1, max_n)
print(n)
for i in range(n):
    print(random.randint(1, max_a), end=" ")
print()

