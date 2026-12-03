with open("./day_03/day_03.txt") as fin:
        grid = [list(line) for line in fin.read().splitlines()]

m, n = len(grid), len(grid[0])
print(grid)
ans = 0
for k in range(1, min(m, n)):
        for i in range(m):
                for j in range(n):
                        if grid[i][j] == '#':
                                if (i + k < m and j + k < n and
                                    grid[i + k][j] == '#' and 
                                    grid[i][j + k] == '#' and
                                    grid[i + k][j + k] == '#'):
                                        ans += 1
print(ans)