import random
n = 1000
a = random.randrange(0, n + 1)
b = random.randrange(0, n + 1)
c = abs(n - a - b)
print(str(n) + " " + str(a) + " " + str(b) + " " + str(c))