import random

max_n = 10
max_a = 20
min_a = -20

n = random.randint(1, max_n)
m = random.randint(1, max_n)
l = random.randint(1, max_n)

print(f"{n} {m} {l}")

for i in range(n):
    print(f"{random.randint(min_a, max_a)} {random.randint(min_a, max_a)}")

for i in range(m):
    print(f"{random.randint(min_a, max_a)} {random.randint(min_a, max_a)}")

for i in range(l):
    print(f"{random.randint(min_a, max_a)} {random.randint(min_a, max_a)}")

