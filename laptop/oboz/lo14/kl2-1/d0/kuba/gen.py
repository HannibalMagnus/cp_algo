import random

max_n = 100

n = random.randrange(3, max_n)
print(n)

arr = []
for i in range(n):
    arr.append(i + 1)
random.shuffle(arr)

for i in arr:
    print(i, end=" ")
print()