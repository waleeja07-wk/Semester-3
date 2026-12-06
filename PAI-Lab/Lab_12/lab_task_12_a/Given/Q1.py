# Lab Task 12 - Question 1 (starter code)
# Complete every TODO below. Do not change the given parts.
# Do not use for or while loops: let pandas do the work.
import pandas as pd


# ---------------- GIVEN: do not change ----------------
items = ["Rice", "Sugar", "Milk", "Tea", "Eggs", "Bread"]
prices = [320, 160, 220, 1100, 360, 150]     # price of one unit, in the order of items

# units delivered this morning (the Eggs were not delivered)
delivered = {"Sugar": 40, "Bread": 20, "Rice": 25, "Milk": 30, "Tea": 10}

shop = {                                     # one key per column of the table
    "Item": items,
    "Category": ["Grain", "Grain", "Dairy", "Drinks", "Dairy", "Bakery"],
    "Price": prices,
    "Stock": [25, 40, 30, 12, 15, 18],
    "Sold": [20, 35, 28, 5, 15, 18],
}


# ---------------- YOUR WORK ----------------
# TODO 1: create the Series price from prices, with items as its labels (index).
#         Print price, its index, values and dtype.
#         Print the price of "Tea" by label, and the price of the 3rd item by position (iloc).
price = pd.Series(prices, index = items)
print(price)
print(price.index)
print(price.values)
print(price.dtype)
print("Price of tea using label:", price['Tea'])
print("Price of 3rd item using iloc:", price.iloc[2])

# TODO 2: print the items that cost more than 300 (use a mask),
#         and the name of the most expensive item (idxmax).
print(price[price> 300])
print(price.idxmax())

# TODO 3: create the Series received from the dictionary delivered.
#         Multiply price by received to get the cost of every delivered item, and print it.
#         Answer in a comment: delivered is in a different order, so how were the values matched?
#         Why is the result for Eggs NaN, and why is the dtype float64?
received = pd.Series(delivered)
CostOfItemsDelivered = price * received
print(CostOfItemsDelivered)
# Answer: pandas aligns Series by index label, not by position. For every label
# in price, it looks up the same label in received, so the different order of
# delivered does not matter. Eggs is in price but not in received, so there is
# no value to multiply with and the result is NaN. NaN is a float, so the whole
# result becomes float64 instead of int64.

# TODO 4: create the DataFrame products from shop. Print its shape, columns, dtypes and the first 3 rows.
products = pd.DataFrame(shop)
print(products.shape)
print(products.columns)
print(products.dtypes)
print(products.head(3))

#         Add the columns Revenue (Price x Sold) and Left (Stock - Sold).
products['Revenue'] = products['Price'] * products['Sold']
products['Left'] = products['Stock'] - products['Sold']

#         Print only the columns Item, Revenue and Left.
print(products[['Item', 'Revenue', 'Left']])

#         Print how many items are sold out (Left is 0), and how many items there are in every Category.
print("Items Sold Out:", (products['Left']==0).sum())
print(products['Category'].value_counts())

# TODO 5: print products sorted by Revenue, highest first.
#         Call products.drop(columns=["Stock"]) WITHOUT assigning it, then print products.columns.
#         Answer in a comment: why is Stock still there?
#         Now remove Stock for real and print products.columns again.
print(products.sort_values('Revenue', ascending = False))
products.drop(columns=["Stock"])
print(products.columns)
# Answer: drop() does not change products. It returns a new DataFrame without
# the column, and since that result was not assigned to anything, it was thrown
# away. The original products is unchanged, so Stock is still there.

products = products.drop(columns=["Stock"])
print(products.columns)
