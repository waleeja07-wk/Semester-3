import os
directory = 'data'
file = 'marks.csv'
filePath = os.path.join(directory, file)
rows = []
with open(filePath) as f:
    for line in f:
        rows.append(line.strip().split(','))
        
for r in rows[1:]:
    for c in range(2, len(r)):
        r[c] = int(r[c])

def grade(total):
    if total >= 85:
        return 'A'
    elif total >= 70:
        return 'B'
    elif total >= 50:
        return 'C'
    else:
        return 'F'

rows[0].append('Total')
rows[0].append('Grade')
for r in rows[1:]:
    s = 0
    for c in range(2, len(r)):
        s += r[c]
    r.append(s)
    r.append(grade(s))

for r in rows[1:]:
    print(r[0], r[1], r[6], r[7])

s = 0
highest_score = 0
topper =  []
for r in rows[1:]:
    if r[6] > highest_score:
        highest_score = r[6]
    s += r[6]
for r in rows[1:]:
    if r[6] == highest_score:
        topper.append(r[1])
average = s / len(rows)-1
print("Class average:", average)
print(topper, "topped with", highest_score, "marks")

newfile = os.path.join(directory, 'result.csv')
with open(newfile, 'w') as f:
    f.write("Roll No,Name,Total,Grade\n")
    for r in rows[1:]:
        f.write(','.join([r[0], r[1], str(r[6]), r[7]]) + '\n')

with open(newfile, 'r') as f:
    print(f.read())