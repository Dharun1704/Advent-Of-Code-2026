from collections import deque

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


# Treat each screen value as a state and do a
# breadth-first search: from each value we reach, press every button once
# and remember any new value. When no new values appear, we've found them all.
seen = {0}
stack = [0]

while stack:
    value = stack.pop()
    for p in components:
        new = press(value, p)
        if new <= 9999 and new not in seen:
            seen.add(new)
            stack.append(new)

print(type(seen))
print(sum(seen))
