import random
n = random.randrange(1, 8)
h= random.randrange(1, 20)
print(str(n) + " " + str(h))
for i in range(n):
    a = random.randrange(0, h)
    print(str(a) + ' ' + str(random.randrange(a + 1, h + 1)))