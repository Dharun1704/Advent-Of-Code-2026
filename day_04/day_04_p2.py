with open("./day_04/day_04.txt") as fin:
    line = fin.read().replace('\n', '')

ans = 0
total = 0
for repeat_interval in range(1, len(line) + 1):
    is_possible = True
    for offset in range(repeat_interval):
        # print(line[offset::repeat_interval], set(line[offset::repeat_interval]) - {'?'}, len(set(line[offset::repeat_interval]) - {'?'}))
        if len(set(line[offset::repeat_interval]) - {'?'}) > 1: 
            is_possible = False
            # print(is_possible)
            break
    if is_possible : 
        ans = repeat_interval
        break
# print(ans)
total += ans

print(total)