# import random

# max_n = 10
# max_a = 100

# n = random.randrange(1, max_n)
# print(n)
# for i in range(n):
#     print(random.randrange(1, max_a), end=" ")
# print()

k = 13

def to_binary(x):
    s = ""
    for i in range(k):
        s += str(x % 2)
        x //= 2
    return s


n = int(2.5e5)

print(str(n) + " " + str(k))

for i in range(n):
    print(to_binary(int(i % (2 ** k))))