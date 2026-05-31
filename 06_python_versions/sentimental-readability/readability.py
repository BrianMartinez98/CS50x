text = input("Text: ")

words = 0.0
for i in text:
    if i == ' ':
        words += 1

words += 1

letters = 0.0
for i in text:
    if i.isalpha() or i.isdigit():
        letters += 1

L = letters / words * 100

sentences = 0.0
for i in text:
    if i == '.' or i == '?' or i == '!':
        sentences += 1

S = sentences / words * 100

level = round(0.0588 * L - 0.296 * S - 15.8)

if level < 1:
    print("Before Grade 1")
elif level > 16:
    print("Grade 16+")
else:
    print(f"Grade {level}")

