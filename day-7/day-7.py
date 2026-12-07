import re
from collections import defaultdict, deque
from fractions import Fraction

pos = {}
off = {}
mid = {}
eq_to_name = {}
name_to_eq = defaultdict(list)
equation = {}
row = defaultdict(lambda: defaultdict(int))
rhs = {}

with open("input.txt") as f:
    lines = f.read().splitlines()

cnt = 0

for line in lines:
    m = re.fullmatch(r"([A-Z]+) is between ([A-Z]+) and ([A-Z]+)", line)
    if (m):
        a,b,c = m.groups()
        mid[a] = (b, c)
        eq_to_name[cnt] = (a,b,c)
        name_to_eq[a].append(cnt)
        name_to_eq[b].append(cnt)
        name_to_eq[c].append(cnt)
        equation[cnt] = (2,-1,-1,0,0)
        row[cnt][a] += 2
        row[cnt][b] += -1
        row[cnt][c] += -1
        rhs[cnt] = (0,0)
        
    m = re.fullmatch(r"([A-Z]+) is at ([+-]?\d+),([+-]?\d+)", line)
    if m:
        a,b,c = m.groups()
        b = int(b)
        c = int(c)
        pos[a] = (b, c)
        eq_to_name[cnt] = (a,)
        name_to_eq[a].append(cnt)
        equation[cnt] = (1, b, c)
        row[cnt][a] += 1
        rhs[cnt] = (b,c)
    m = re.fullmatch(r"([A-Z]+) is ([+-]?\d+),([+-]?\d+) from ([A-Z]+)", line)
    if m:
        a,b,c,d = m.groups()
        b = int(b)
        c = int(c)
        eq_to_name[cnt] = (a,d)
        name_to_eq[a].append(cnt)
        name_to_eq[d].append(cnt)
        row[cnt][a] += 1
        row[cnt][d] += -1
        rhs[cnt] = (b,c)
        equation[cnt] = (1,-1,b,c)
        off[(a,d)] = (b,c)
    cnt = cnt + 1

visited = {"X"}
seen_eq = set()
q = deque(["X"])
while q:
    ff = q.popleft()
    for v in name_to_eq[ff]:
        if v in seen_eq:
            continue
        seen_eq.add(v)
        for vv in eq_to_name[v]:
            if vv in visited:
                continue
            visited.add(vv)
            q.append(vv)

used = [False]*cnt
pivot = {}

print(len(seen_eq))
print(len(visited))

for var in visited:
    for eq in seen_eq:
        if (used[eq]):
            continue
        if row[eq].get(var, 0) == 0:
            continue
        used[eq] = True
        for ee in seen_eq:
            if (ee == eq):
                continue
            if row[ee].get(var, 0) == 0: 
                continue
            ratio = Fraction(row[ee][var], row[eq][var])
            for vr in list(row[eq].keys()):
                row[ee][vr] -= ratio*row[eq][vr]
            rhs[ee] = (rhs[ee][0] - ratio*rhs[eq][0], rhs[ee][1] - ratio*rhs[eq][1])
        pivot[var] = eq
        break

ans = ((Fraction(rhs[pivot["X"]][0], row[pivot["X"]]["X"]), Fraction(rhs[pivot["X"]][1], row[pivot["X"]]["X"])))
print(f"{int(ans[0])},{int(ans[1])}")

