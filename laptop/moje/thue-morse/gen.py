import random

max_n = int(1e8)
max_a = int(1e18)

n = random.randrange(1, max_n)
print(n)
for i in range(n):
    print(random.randrange(1, max_a))
