import random
n = 4
k = random.randrange(0, 11)
print(str(n) + " " + str(k))
for i in range(n):
    for j in range(1 << (i + 1)):
        print(str(random.randrange(-10, 10)), end=" ")
    print("")