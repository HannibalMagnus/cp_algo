import random 
n = 5
q = 5
arr = []
for i in range(n - 1):
    arr.append([i + 1, random.randrange(i + 1, n) + 1])
    random.shuffle(arr[i])
random.shuffle(arr)
print(str(n) + " " + str(q))
for i in arr:
    print(str(i[0]) + " " + str(i[1]))
for i in range(q):
    type = random.randrange(0, 2)
    a = random.randrange(1, n + 1)
    b = random.randrange(1, n + 1)
    print(str(type) + " " + str(a) + " " + str(b), end=" ")
    if (type == 0):
        print(random.randrange(1, 20))
    else:
        print()
