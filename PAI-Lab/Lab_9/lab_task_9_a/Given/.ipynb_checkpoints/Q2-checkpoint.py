# Lab Task 9 - Question 2 (starter code)
# Complete load_readings() and every TODO below. Do not change the given parts.
# Keep the data folder next to this file and run it from this folder.
import os


# ---------------- GIVEN: do not change ----------------
files = ["readings_day1.txt", "readings_day2.txt", "readings_day3.txt", "readings_day4.txt"]


# ---------------- YOUR WORK ----------------
def load_readings(filename):
    """Return (readings, bad_lines) for one file of temperature readings."""
    # TODO: open the file with the with statement (do NOT handle FileNotFoundError here)
    #       skip empty lines; convert every other line to float
    #       if a line is not a number, add its line number to bad_lines and keep reading
    #       if the file has no valid reading, raise ValueError("no valid readings")
    #       return readings, bad_lines
    bad_lines = []
    readings = []
    with open(filename) as f:
        for line_no, line in enumerate(f, start=1):
            line = line.strip()
            if line == "":
                continue
            try:
                readings.append(float(line))
            except ValueError:
                bad_lines.append(line_no)
    if len(readings) == 0:
        raise ValueError("no valid readings")
    return readings, bad_lines 


# TODO 1: for every file in files, build its path with os.path.join("data", name)
#         and call load_readings()

# TODO 2: for a good file print the number of readings, the average (2 decimal places),
#         the highest and the lowest reading, and the bad line numbers

# TODO 3: handle FileNotFoundError and ValueError in separate except blocks,
#         and use finally to print a line of dashes after every file
directory = 'data'
file1 = 'readings_day1.txt'
file2 = 'readings_day2.txt'
file3 = 'readings_day3.txt'
files = [file1, file2, file3]
summary = []
for f in files:
    path = os.path.join(directory, f)
    try:
        reads, bads = load_readings(path)
    except FileNotFoundError:
        print(f, "- file not found")
        summary.append(f"{f},ERROR,file not found")
    except ValueError as e:
        print(f, "-", e)
        summary.append(f"{f},ERROR,file not found")
    else:
        average = sum(reads) / len(reads)
        print(f)
        print("Readings:", len(reads))
        print("Average:", f"{average:.2f}")
        print("Highest:", max(reads))
        print("Lowest:", min(reads))
        print("Bad lines:", bads)
        summary.append(f"{f},{len(reads)},{average:.2f}")
    finally:
        print("-----------------------")
        
# TODO 4: write data/summary.txt with one line per file:
#         name,count,average   for a good file
#         name,ERROR,message   for a file that failed
newpath = os.path.join(directory, 'summary.txt')
with open(newpath, 'w') as f:
    for line in summary:
        f.write(line + '\n')
with open(newpath) as f:
    for line in f:
        print(line.strip())
