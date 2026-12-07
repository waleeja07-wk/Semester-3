# Lab Task 10 - Question 2 (starter code)
# Write the two functions and the rest of the program yourself. Do not change the given parts.
# Keep the data folder next to this file and run it from this folder.
import os
import json

# ---------------- GIVEN: do not change ----------------
files = ["members.json", "members_old.json", "members_2025.json"]

new_member = {"id": "M05", "name": "Omar", "borrowed": [{"book": "B08", "days": 2}]}


# ---------------- YOUR WORK ----------------
def load_json(filename):
    """Return the Python object stored in a JSON file."""
    with open(filename, 'r') as f:
        result = json.load(f)
    return result


def fine(days, max_days, fine_per_day):
    """Return the fine for one book kept for the given number of days."""
    if days > max_days:
        return (days - max_days) *fine_per_day
    return 0


# Your program starts here: follow parts 1) to 5) of Question 2 in the task file.
for x in files:
    path = os.path.join('data', x)
    try:
        js = load_json(path)
        print(len(js['members']))
    except FileNotFoundError:
        print("File not present")
    except json.JSONDecodeError:
        print("Not valid content in json")

newPath = os.path.join('data', 'members.json')
with open(newPath, 'r') as f:
    data = json.load(f)
max_days = data['max_days']
fine_per_day = data['fine_per_day']
fines = {}
for m in data['members']:
    total = 0
    for b in m['borrowed']:
        total += fine(b['days'], max_days, fine_per_day)
    if total > 0:                      # only members who have to pay
        fines[m['name']] = total
    print("name:", m['name'], "books:", len(m['borrowed']), "Fine:", total)

fine_path = os.path.join('data', 'fines.json')
with open(fine_path, 'w') as f:
    json.dump(fines, f, indent = 4)


with open(fine_path, 'r') as f:
    back = json.load(f)
print(back)

data['members'].append(new_member)
newPath = os.path.join('data', 'members_updated.json')
with open(newPath, 'w') as f:
    json.dump(data, f, indent = 4)

with open(newPath, 'r') as f:
    new = json.load(f)

for m in new['members']:
    print(m['id'], m['name'])
