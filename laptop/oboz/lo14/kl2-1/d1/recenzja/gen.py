import random

max_n = 100
max_a = 30

n = random.randint(1, max_n)
print(n)
for i in range(n):
    type = random.randint(1, 2)
    if type == 1:
        print('T', end=' ')
    else:
        print('W', end=' ')
    print(random.randint(1, max_a))

m = random.randint(1, max_n)
print(m)
for i in range(m):
    type = random.randint(1, 2)
    if type == 1:
        print('T', end=' ')
    else:
        print('W', end=' ')
    print(random.randint(1, max_a))
