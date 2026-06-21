import pandas as pd

df = pd.read_csv("iris.csv")

# STEP 1: check data
print(df.head())

# STEP 2: split input/output
X = df.drop('Species', axis=1)
y = df['Species']

print(X.head())  # optional check
print(y.head())  # optional check
# STEP 2.1: verify split data (ADD THIS PART)
print("X DATA:")
print(X.head())

print("Y DATA:")
print(y.head())
# STEP 3: split data (TRAIN vs TEST)
from sklearn.model_selection import train_test_split

X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.2, random_state=42
)

print("Training data shape:", X_train.shape)
print("Testing data shape:", X_test.shape)
from sklearn.ensemble import RandomForestClassifier

# Create model
model = RandomForestClassifier()

# Step 4 Train model
model.fit(X_train, y_train)

print("Model training completed successfully!")
# STEP 5: Make predictions
y_pred = model.predict(X_test)

print("Predictions:")
print(y_pred)

# STEP 6: Accuracy check
from sklearn.metrics import accuracy_score

accuracy = accuracy_score(y_test, y_pred)

print("Accuracy of model:", accuracy)