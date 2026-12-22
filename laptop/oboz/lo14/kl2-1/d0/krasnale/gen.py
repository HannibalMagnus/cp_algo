import random

max_n = 5
max_q = 10

n = random.randrange(1, max_n) + 1
q = random.randrange(n, max_q) + 1
print(f"{n} {q}")

graph = []

def create_tree(a, b):
    for i in range(a + 1, b + 1):
        graph.append([random.randrange(a, i), i])

# for i in range(edges):
#     print(f"1 {random.randrange(n) + 1} {random.randrange(n) + 1}")
create_tree(1, n)
for i in graph:
    print(f"1 {i[1]} {i[0]}")

child_count = 0
for i in range(q - n + 1):
    t = random.randrange(2)
    if t == 1 or child_count == 0:
        print(f"2 {random.randrange(n) + 1}")
        child_count += 1
    else:
        print(f"3 {random.randrange(n) + 1} {random.randrange(child_count) + 1}")