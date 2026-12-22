import random
n = random.randrange(10)
print(n)
for i in range(n):
    a = random.randrange(10)
    b = random.randrange(10)
    type = random.randrange(2)
    if type == 1:
        c = random.randrange(-20, 20)
        print(str(type) + " " + str(a) + " " + str(a + b) + " " + str(c))
    else:
        print(str(type) + " " + str(a) + " " + str(a + b))