# Lab Task 11 - Question 2 (starter code)
# Write the three functions and the rest of the program yourself. Do not change the given parts.
# Do not use for or while loops to calculate: let NumPy do the work. A loop is allowed only to print.
import numpy as np


# ---------------- GIVEN: do not change ----------------
products = ["Pen", "Notebook", "Marker", "Stapler"]
days = ["Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"]

prices = [30, 120, 80, 250]   # price of one unit of every product

sales = [                     # units sold: one row per day, one column per product
    [40, 12, 15, 3],
    [35, 10, 20, 2],
    [50, 18, 12, 5],
    [20, 8, 10, 1],
    [60, 25, 30, 6],
    [80, 30, 35, 8],
    [25, 5, 8, 0],
]


# ---------------- YOUR WORK ----------------
def revenue_table(sales, prices):
    """Return the revenue of every product on every day (same shape as sales)."""
    return sales * prices
    

def above(names, values, limit):
    """Return the names whose value is more than limit."""
    return names[values > limit]

def share(revenue):
    """Return the percentage of every day's revenue that came from each product."""
    daily_total = revenue.sum(axis=1)               
    return revenue / daily_total.reshape(-1, 1) * 100

# revenue has shape (7, 4) and daily_total has shape (7,). NumPy lines shapes up
# from the right so (7, 4) with (7,) would compare 4 with 7 and fail (or divide
# the wrong way). reshape(-1, 1) turns daily_total into shape (7, 1), a column.
# Then (7, 4) and (7, 1) are broadcast together, the single column is stretched
# across the 4 products, so every product's revenue in a day is divided by that
# day's total.


# Your program starts here: follow parts 1) to 5) of Question 2 in the task file.
products = np.array(products)
days = np.array(days)
prices = np.array(prices)
sales = np.array(sales)
print(sales.shape)
print(prices.shape)

table = revenue_table(sales,prices)
print(table)
SalePerDay = table.sum(axis=1)
SalePerProduct = table.sum(axis=0)
TotalRevenue = table.sum()
print("Total Revenue Per Day:", SalePerDay)
print("Total Revenue Per Product:", SalePerProduct)
print("Total Revenue of the Week:", TotalRevenue)
print("Best Day:", days[SalePerDay.argmax()])
print("Best Product:", products[SalePerProduct.argmax()])
print("Total Revenue Per Day usng @:", sales @ prices)
print(sales @ prices == SalePerDay)

AverageDailyRevenue = table.sum(axis=1).mean()
print(AverageDailyRevenue)
aboveDays = above(days, SalePerDay, AverageDailyRevenue)
print("Days with revenue more than average:", aboveDays)
print("Number of those days:", aboveDays.size)
unitsPerProduct = sales.sum(axis=0)
productSold = above(products, unitsPerProduct, 60)
print(productSold)

result = share(table)
print(result.round(1))
print(result.sum(axis=1).round(1))

