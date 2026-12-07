
# Lab Task 10 - Question 1 (starter code)
# Complete load_books() and every TODO below. Do not change the given parts.
# Keep the data folder next to this file and run it from this folder.
import os
import csv

# ---------------- GIVEN: do not change ----------------
books_file = os.path.join("data", "books.csv")
available_file = os.path.join("data", "available.csv")


# ---------------- YOUR WORK ----------------
def load_books(filename):
    """Return (books, skipped) for the books in a CSV file."""
    # TODO: open the file with the with statement and newline=""
    #       read it with csv.DictReader
    #       convert Copies and Issued of every row to int
    #       if a row cannot be converted, add its ID to skipped and keep reading
    #       return books, skipped
    skipped = []
    books = []
    with open(filename, 'r', newline = "") as f:
        reader = csv.DictReader(f)
        for row in reader:
            try:
                row['Copies'] = int(row['Copies'])
                row['Issued'] = int(row['Issued'])
                books.append(row)
            except ValueError:
                skipped.append(row['ID'])
    return books, skipped


# TODO 1: call load_books(books_file)
books, skipped = load_books(books_file)

# TODO 2: for every book print the ID, the title and the available copies (Copies - Issued),
#         then print the skipped IDs
for b in books:
    b['available'] = b['Copies'] - b['Issued']
    print("Book ID:", b['ID'])
    print("Book Title:", b['Title'])
    print("Available Copies:", b['available'] )
    print("-----------------------")
print("Skipped IDs:", skipped)

# TODO 3: build a list out_of_stock with the titles of the books that have 0 copies available
out_of_stock = [b["Title"] for b in books if b["available"] == 0]
print("Out of stock Books:", out_of_stock)

# TODO 4: write available_file with csv.writer: header ID,Title,Available and one row
#         for every book that has at least 1 copy available.
#         Read it back with csv.reader and print every row and its number of values.
inStock = [b for b in books if b['available'] >=1]
    
with open(available_file, 'w', newline = "") as f:
    writer = csv.writer(f)
    writer.writerow(['ID', 'Title', 'Available'])
    for s in inStock:
        writer.writerow((s['ID'], s['Title'], s['available']))

with open(available_file, 'r', newline = "") as f:
    reader = csv.reader(f)
    for row in reader:
        print(row, "->", len(row), "values")
# TODO 5: answer in a comment: which rows would break if you used line.split(",") instead, and why?

# TODO 5:
# Rows whose Title contains a comma, e.g. "Learning Python, 5th Edition",
# would break with line.strip().split(","). split(",") does not know about
# the double quotes, so it cuts the title into two pieces and the row gets
# 6 values instead of 5. Everything after the title shifts one place to the
# right: Author becomes part of the title, Copies gets the author's name, and
# Issued gets the copies number. int() on the author's name then fails (or
# the numbers are wrong), and the title keeps stray quote characters.
# csv.reader / DictReader treat a quoted field as one value, so these rows
# are read correctly. The two rows with a wrongly typed Issued value
# (two / empty) would fail int() with either method, which is why they
# go to skipped.