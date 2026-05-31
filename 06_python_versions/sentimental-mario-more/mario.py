import cs50

while True:
    n = int(cs50.get_int("Height: "))
    if 1 <= n and n <= 8:
        for i in range(n):
            i += 1
            print(' ' * (n - i) + '#' * i + '  ' + '#' * i)
        break
