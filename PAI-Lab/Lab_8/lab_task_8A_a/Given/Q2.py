import os
expenses = [("01-Oct", "food", 450), ("01-Oct", "transport", 120),
            ("02-Oct", "books", 900), ("03-Oct", "food", 380),
            ("04-Oct", "transport", 150), ("05-Oct", "food", 520)]

def add_expense(filename, date, category, amount):
    with open(filename, 'a') as f:
        f.write(','.join([date, category, str(amount)]) + '\n')


def read_expenses(filename):
    res = []
    with open(filename) as f:
        for line in f:
            date, category, amount = line.strip().split(',')
            res.append((date, category, int(amount)))
    return res

directory  = 'data'
file = 'expenses.txt'
path = os.path.join(directory, file)

# Part 5: Running the program twice doubles the total, because add_expense
# opens the file in append mode ('a'), so every run adds the same six
# expenses again (12 lines on the second run, 18 on the third, and so on).
# Fix: open the file once in 'w' mode at the start, which empties it.
open(path, 'w').close()

for d, c, a in expenses:
    add_expense(path, d, c, a)

expenses_table = read_expenses(path)
print(expenses_table)

total = 0
de = {}
for d, c, a in expenses_table:
    de[c] = de.get(c, 0) + a     
    total += a

highestCategory = ""
highestAmount = 0
for c in de:
    if de[c] > highestAmount:
        highestAmount = de[c]
        highestCategory = c

print("Total amount spent:", total)
print("Total per category:", de)
print("Category with highest spending:", highestCategory)