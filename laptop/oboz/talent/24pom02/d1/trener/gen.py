import random

max_n = 5
max_k = 5

def random_string(length):
    s = ""
    return s

n = random.randint(1, max_n)
k = random.randint(1, max_k)
print(f"{n} {k}")
for i in range(n):
    for j in range(k):
        print(random_string(i), end=" ")
    print()