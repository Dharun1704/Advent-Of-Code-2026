with open("./day_04/day_04.txt") as fin:
    lines = fin.read().splitlines()

ans = 0
total = 0
for line in lines:
    for repeat_interval in range(1, len(line) + 1):
        is_possible = True
        for group in range(repeat_interval):
            print(line[group::repeat_interval], set(line[group::repeat_interval]) - {'?'}, len(set(line[group::repeat_interval]) - {'?'}))
            if len(set(line[group::repeat_interval]) - {'?'}) > 1: 
                is_possible = False
                print(is_possible)
                break
        if is_possible : 
            ans = repeat_interval
            break
    print(ans)
    total += ans


print(total)