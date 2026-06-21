import pandas as pd

# Load dataset (IMPORTANT: correct filename)
df = pd.read_csv("german_credit_data.csv")
# Show first 5 rows
print(df.head())