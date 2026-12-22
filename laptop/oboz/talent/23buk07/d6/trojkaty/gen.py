import random

max_n = 50
max_a = 100
min_a = -100

n = random.randrange(1, max_n)
print(n)
for i in range(n):
    a = random.randrange(min_a, max_a)
    b = random.randrange(min_a, max_a)
    c = random.randrange(min_a, max_a)
    if a == 0 and b == 0:
        a += 1
    print(str(a) + " " + str(b) + " " + str(c))
print()

