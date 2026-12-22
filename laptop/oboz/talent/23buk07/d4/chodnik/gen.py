import random

max_n = 10
max_t = 10
max_a = 10

n = random.randrange(1, max_n)
print(n)

arr = []
for i in range(max_a):
    arr.append([0] * max_a)
j = 0
while j < n:
    x = random.randrange(1, max_a)
    y = random.randrange(1, max_a)
    if arr[x][y] == 0:
        print(str(x) + " " + str(y))
        arr[x][y] = 1
        j += 1

t = random.randrange(1, max_t)
print(t)
for i in range(t):
    x1 = random.randrange(1, max_a - 1)
    y1 = random.randrange(1, max_a - 1)
    x2 = random.randrange(x1 + 1, max_a)
    y2 = random.randrange(y1 + 1, max_a)
    print(str(x1) + " " + str(y1) + " " + str(x2) + " " + str(y2))
