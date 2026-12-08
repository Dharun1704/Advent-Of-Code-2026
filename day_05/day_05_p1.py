from itertools import product

with open("./day_05/day_05.txt") as fin:
    lines = fin.readlines()

components = [ele[1:-1] for ele in lines[0].strip().split(" ")]
print(components)

def press(value, p):
    display = str(value)  
    if p.isdigit():
        return int(display + p)
    elif p.startswith('*'):
        return value * int(p[1:])
    elif p.startswith('/'):
        return value // int(p[1:])
    elif "->" in p:
        old, new = p.split("->")
        return int(display.replace(old, new))
    elif p == "oct":
        return int(format(value, 'o'))
    elif p == "bksp":
        return int(display[:-1] or "0")
    return value

answers = set()  
for n in range(4):
    for sequence in product(components, repeat=n):
        value = 0
        for p in sequence:
            value = press(value, p)
        answers.add(value)

print(sum(answers))
