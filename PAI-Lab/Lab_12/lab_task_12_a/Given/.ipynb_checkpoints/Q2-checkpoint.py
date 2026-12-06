# Lab Task 12 - Question 2 (starter code)
# Write the three functions and the rest of the program yourself. Do not change the given parts.
# Do not use for or while loops to calculate: let pandas do the work. A loop is allowed only to print.
# Keep the data folder next to this file and run it from this folder.
import os
import pandas as pd


# ---------------- GIVEN: do not change ----------------
parcels_file = os.path.join("data", "parcels.csv")
clean_file = os.path.join("data", "parcels_clean.csv")

with open(parcels_file, 'r') as f:
    raw = pd.read_csv(f)
print(raw.shape)
print(raw.head())

# ---------------- YOUR WORK ----------------
def missing_report(df):
    """Return the number of missing values of every column that has at least one."""
    counts = df.isna().sum()
    return counts[counts>0]

def clean(df):
    """Return a cleaned copy of the parcels table, with ID as the index."""     
    df = df.rename(columns = {'weight (kg)': 'Weight'}).copy()
    df = df.drop_duplicates()
    df['Customer'] = df['Customer'].str.strip().str.title()
    df['City'] = df['City'].str.strip().str.title()
    df['Status'] = df['Status'].str.strip().str.title()
    
    df['Weight'] = pd.to_numeric(df['Weight'], errors = 'coerce')
    df['City'] = df['City'].fillna('Unknown')  
    df['Charge'] = df['Charge'].fillna(df['Charge'].mean().round())  
    df['Charge'] = df['Charge'].astype(int)
    df = df.dropna(subset=["Weight"])
    df = df.set_index('ID')
    return df

def select(df, city, status):
    """Return the parcels of one city that have the given status."""
    return df[(df['City'] == city) & (df['Status'] == status)]


# Your program starts here: follow parts 1) to 5) of Question 2 in the task file
raw_report = missing_report(raw)
print(raw_report)
print(raw.dtypes)

cleanTable = clean(raw)
print(cleanTable)
print(cleanTable.shape)
print("Rows removed:", raw.shape[0] - cleanTable.shape[0])
clean_report = missing_report(cleanTable)
print(clean_report)

print(cleanTable.loc[['P106'], ['Customer', 'City']])
print(cleanTable.iloc[:3, :2])
print(cleanTable.loc['P106' : 'P107', ['Customer', 'Charge']])

print(select(cleanTable, 'Peshawar' , 'Pending'))
print(select(cleanTable, 'Lahore', 'Delivered'))
mask =  (cleanTable['Weight']>5) & (cleanTable['City'].isin(['Lahore', 'Karachi']))
print(cleanTable.loc[mask, ['Customer', 'City' , 'Weight']])

print(cleanTable.loc[cleanTable['Status']=='Delivered', 'Charge'].sum())
print(cleanTable['Weight'].idxmax())

with open(clean_file, 'w') as c:
    cleanTable.to_csv(c)
    
back = pd.read_csv("data/parcels_clean.csv", index_col="ID")
print(back.dtypes)

