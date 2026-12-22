tp = int(input("Jaka jest szansa na to że dwie osoby w n osobowej grupie będą miały urodziny tego samego dnia[1]\nile osób musi być w grupie, aby szansa na to, że dwie osoby urodzą się tego samego dnia będzie równa x[0]\n"))
prob = 1
if tp == 1:
    n = int(input("Podaj n: "))
    for i in range(365, 365 - n, -1):
        prob *= i / 365
    print(1 - prob)
else:
    x = float(input("Podaj x: "))
    i = 365
    while (1 - prob < x):
        prob *= i / 365
        i -= 1
    print(365 - i)