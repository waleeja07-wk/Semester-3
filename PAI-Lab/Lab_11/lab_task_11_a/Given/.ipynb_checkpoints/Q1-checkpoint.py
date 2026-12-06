# Lab Task 11 - Question 1 (starter code)
# Complete every TODO below. Do not change the given parts.
# Do not use for or while loops: use NumPy indexing and slicing.
import numpy as np


# ---------------- GIVEN: do not change ----------------
ROWS = 5     # rows in the cinema hall
SEATS = 8    # seats in every row
# in hall: 0 = free seat, 1 = booked seat, -1 = broken seat


# ---------------- YOUR WORK ----------------
# TODO 1: create hall with np.zeros: shape (ROWS, SEATS), dtype int.
#         Print its ndim, shape, size and dtype.
hall = np.zeros((ROWS, SEATS), dtype = int)
print(hall.ndim)
print(hall.shape)
print(hall.size)
print(hall.type)
# Lab Task 11 - Question 1 (starter code)
# Complete every TODO below. Do not change the given parts.
# Do not use for or while loops: use NumPy indexing and slicing.
import numpy as np
# ---------------- GIVEN: do not change ----------------
ROWS = 5     # rows in the cinema hall
SEATS = 8    # seats in every row
# in hall: 0 = free seat, 1 = booked seat, -1 = broken seat


# ---------------- YOUR WORK ----------------
# TODO 1: create hall with np.zeros: shape (ROWS, SEATS), dtype int.
#         Print its ndim, shape, size and dtype.
hall = np.zeros((ROWS, SEATS), dtype = int)
print(hall.ndim)
print(hall.shape)
print(hall.size)
print(hall.dtype)

# TODO 2: create numbers: the ticket numbers 1 to ROWS*SEATS, row by row, with shape (ROWS, SEATS).
#         Use np.arange and reshape (do not type the numbers).
#         Print numbers, the ticket number at index [2, 5], the last row and the first column.

numbers = np.arange(1, ROWS*SEATS+1)
numbers = numbers.reshape((ROWS, SEATS))
print(numbers)
print(numbers[2,5])
print(numbers[-1])
print(numbers[:,0])

# TODO 3: update hall with indexing and slicing only:
#         - the whole first row is booked
#         - seats at indexes 2 to 5 of the last row are booked
#         - the seat at index [2, 4] is booked
#         - the first seat of every row is broken
#         Print hall.
hall[0] = 1
hall[-1, 2:5] = 1
hall[2,5] = 1
hall[:, 0] = -1
print(hall)

# TODO 4: print the middle block of hall (rows at indexes 1 to 3, seats at indexes 2 to 5) and its shape.
#         Make trial, a copy of row index 3 of hall, and set every seat of trial to 1.
#         Print hall and trial: hall must not change.
#         Answer in a comment: what would happen to hall without copy(), and why?
print(hall[1:4, 2:6])
print(hall[1:4, 2:6].shape)
trial = hall[3].copy()
trial[:] = 1
print(trial)
print(hall)
# Answer: Without copy() hall[3] would be a view, not a new array. A basic slice
# or index like hall[3] shares the same memory as hall, so trial and hall[3]
# would be the same data.

# TODO 5: reshape numbers to 4 seats per row (use -1 for the rows). Print it and its shape.
#         Answer in a comment: why can numbers not be reshaped to (6, 7)?
numbers = numbers.reshape(-1, 4)
print(numbers)
print(numbers.shape)
# Answer: reshape only rearranges the existing values, so the new shape must hold
# exactly the same number of elements. (6, 7) needs 6 * 7 = 42 elements, but
# numbers has ROWS * SEATS elements, which is not 42, so NumPy raises an error