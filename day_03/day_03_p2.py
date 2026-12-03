with open("./day_03/day_03.txt") as fin:
        grid = [list(line) for line in fin.read().splitlines()]

all_points = [(i, j) for i, row in enumerate(grid)
                     for j, char in enumerate(row)
                     if char == '#']
set_all_points = set(all_points)
# squares = set()
total_squares = 0

for i in range(len(all_points)):
        r1, c1 = all_points[i]
        for j in range(i + 1, len(all_points)):
                r2, c2 = all_points[j]
                dr, dc = r2 - r1, c2 - c1
                point_rotation = (
                        ((r2 + dc, c2 - dr), (r1 + dc, c1 - dr)),
                        ((r2 - dc, c2 + dr), (r1 - dc, c1 + dr)))
                for p3, p4 in point_rotation: 
                        if p3 in set_all_points and p4 in set_all_points:
                                # squares.add(tuple(sorted([(r1, c1), (r2, c2), p3, p4])))
                                total_squares += 1

# print(len(squares))
print(total_squares // 4)