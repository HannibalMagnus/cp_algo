import random

max_t = 10
max_n = 100
max_m = 100

def generate_test_case():
    n = random.randint(2, max_n)
    c = random.randint(1, n)
    # n = 7
    print(f"{n} {c}")

    g = []
    for i in range(n + 1):
        g.append([])

    edges = []
    for i in range(2, n + 1):
        a = random.randint(1, i - 1)
        g[a].append(i)
        g[i].append(a)
        edges.append(f"{a} {i}")

    random.shuffle(edges)
    for e in edges:
        print(e)

    m = random.randint(1, max_m)

    v = random.randint(1, n)
    if v == c:
        if v == n:
            v -= 1
        else:
            v += 1

    print(m)

    for i in range(m):
        print(v)
        random.shuffle(g[v])
        v = g[v][0]

t = random.randint(1, max_t)
print(t)

for i in range(t):
    generate_test_case()