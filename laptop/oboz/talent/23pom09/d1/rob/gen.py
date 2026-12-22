import random

max_n = 1000
# max_a = 100

# n = random.randrange(1, max_n)
n = 1000
print(n)
arr = []
for i in range(n):
    arr.append(i + 1)
random.shuffle(arr)
for i in arr:
    print(i)
