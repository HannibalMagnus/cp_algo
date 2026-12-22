import random

max_n = 100
# max_a = 100

n = random.randrange(1, max_n)
print(n)
# for i in range(n):
#     print(random.randrange(1, max_a), end=" ")
# print()

# print(8)
for i in range(n - 1):
    type = random.randrange(2)
    if type == 0:
        print('<', end='')
    else:
        print('>', end='')
print()