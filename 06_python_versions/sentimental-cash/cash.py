from cs50 import get_float

def main():
    while True:
        change = get_float("Change: ") * 100
        if change < 0:
            pass
        else:
            break
    counter = 0
    while True:
        if change >= 25:
            counter += change // 25
            change = change % 25

        elif change >= 10 and change < 25:
            counter += change // 10
            change = change % 10

        elif change >= 5 and change < 10:
            counter += change // 5
            change = change % 5

        elif change >= 1 and change < 5:
            counter += change // 1
            change = change % 1
        else:
            break
    print(round(counter))


main()
