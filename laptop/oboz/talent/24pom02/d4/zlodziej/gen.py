import random

max_n = 10
max_a = 1000

n = random.randint(1, max_n)
print(n)
for i in range(n):
    a = random.randint(1, max_a)
    b = random.randint(1, max_a)
    print(f"{a} {b}")