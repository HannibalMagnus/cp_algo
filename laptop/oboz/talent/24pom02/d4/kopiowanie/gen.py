import random

max_n = 10

n = random.randint(2, max_n)
a = random.randint(1, n - 1)
b = random.randint(a + 1, n)
print(f"{n} {a} {b}")
for i in range(1, n):
    print(f"{random.randint(1, i)} {i + 1}")
