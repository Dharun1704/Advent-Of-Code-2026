with open("./day_01/day_01.txt") as fin:
    lines = fin.readlines()

freq = {}
for line in lines:
    freq[int(line)] = freq.get(int(line), 0) + 1

freq = dict(sorted(freq.items(), key=lambda item: item[1], reverse=True))
ans_list = list(freq)[-3:]

print(ans_list[0] * ans_list[1] * ans_list[2])