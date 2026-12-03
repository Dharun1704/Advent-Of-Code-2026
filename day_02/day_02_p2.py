with open("./day_02/day_02.txt") as fin:
        lines = fin.read().splitlines()

sort_order = "rvbgyo"
custom_order_map = {char: idx for idx, char in enumerate(sort_order)}

order = "roygbv"
color_map = {char : idx for idx, char in enumerate(order)}

for line in lines:
        dist, range, ord_idx = 0, 6, 5
        sorted_line = sorted(line, key=lambda char : custom_order_map.get(char, float('inf')))
        print(sorted_line)

        dist, curr_idx = 0, 0
        for color in sorted_line:
                next_idx = color_map[color]
                steps = (next_idx - curr_idx) % 6
                dist += steps if steps else 6
                curr_idx = next_idx

        print(dist)

                