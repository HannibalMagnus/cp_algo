import random

n = random.randrange(1, 50)
t = random.randrange(1, 50)
print(str(n) + " " + str(t))
for i in range(n - 1):
    print(random.randrange(1, 100), end=" ")
print()
for i in range(n - 1):
    print(random.randrange(1, 100), end=" ")
print()
for i in range(n):
    print(random.randrange(1, 100), end=" ")
print()
for i in range(t):
    type = random.randrange(0, 2)
    if type == 0:
        a = random.randrange(1, 2 * n)
        b = random.randrange(a + 1, 2 * n + 1)
        print("P " + str(a) + " " + str(b))
    else:
        a = random.randrange(0, n) * 2 + 1
        b = a + random.randrange(1, 3)
        print("Z " + str(a) + " " + str(b) + " " + str(random.randrange(1, 100)))