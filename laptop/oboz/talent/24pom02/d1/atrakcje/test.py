n=input()

for c in n:
    if c == ' ':
        c = '|'
s = n + "||"
print(n)
m = 3
for i in range(m):
    a = input()
    for c in n:
        if c == ' ':
            c = '|'
    s += "|"

g = int(input())

s += str(g) + "||"
for i in range (g):
    for j in range(3):
        a = int(input())
        s += str(a) + "|"
    s += "|"
    
print(s)