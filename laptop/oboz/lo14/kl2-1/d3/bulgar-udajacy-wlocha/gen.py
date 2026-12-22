import random

maxn = 10
maxt = 10

def generate_test_case():
    n = random.randint(1, maxn)
    print(n)
    for i in range(n):
        print(random.randint(0, min(i, n - 1 - i)), end=' ')
    print()

t = random.randint(1, maxt)

print(t)
for i in range(t):
    generate_test_case()