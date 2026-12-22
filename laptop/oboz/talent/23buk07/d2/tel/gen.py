import random

# n = random.randrange(6, 100000)
n = int(1e6)
m = n - 1

arr = []

for i in range(3, n + 1):
    arr.append(i)

random.shuffle(arr)

print(str(n) + " " + str(m))
print("1 " + str(arr[0]))
for i in range(n - 3):
    print(str(arr[i]) + " " + str(arr[i + 1]))
print("2 " + str(arr[n - 3]))