with open("./day_02/day_02.txt") as fin:
        lines = fin.read().splitlines()

order = "roygbv"
color_map = {color : i for i, color in enumerate(order)}

for line in lines:
        dist, curr_idx = 0, 0
        for color in list(line):
                next_idx = color_map[color]
                steps = (next_idx - curr_idx) % 6
                dist += steps if steps else 6
                curr_idx = next_idx

        print(dist)