import random

max_n = 10
max_a = 10

n = random.randint(3, max_n)
print(n)
for i in range(n):
    print(random.randint(1, max_a), end=" ")
print()

