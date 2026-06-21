import pandas as pd
import numpy as np
from sklearn.model_selection import train_test_split
from sklearn.linear_model import LogisticRegression
from sklearn.ensemble import RandomForestClassifier
from sklearn.metrics import accuracy_score, classification_report

# Load dataset
df = pd.read_csv("german_credit_data.csv")

# Clean data
df.drop("Unnamed: 0", axis=1, inplace=True)
df.fillna(df.mode().iloc[0], inplace=True)

# Encode categorical data
df = pd.get_dummies(df)

# Create target
df["target"] = np.where(
    (df["Credit amount"] > 5000) & (df["Duration"] > 24),
    1,
    0
)

# Split data
X = df.drop("target", axis=1)
y = df["target"]

X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.2, random_state=42
)

print("Training data ready!")
print(X_train.shape, X_test.shape)

# Logistic Regression
log_model = LogisticRegression(max_iter=1000)
log_model.fit(X_train, y_train)
y_pred_log = log_model.predict(X_test)

# Random Forest
rf_model = RandomForestClassifier()
rf_model.fit(X_train, y_train)
y_pred_rf = rf_model.predict(X_test)

# Accuracy
print("\n--- MODEL RESULTS ---")
print("Logistic Regression Accuracy:", accuracy_score(y_test, y_pred_log))
print("Random Forest Accuracy:", accuracy_score(y_test, y_pred_rf))

# Detailed evaluation (IMPORTANT FOR FYP)
print("\n--- LOGISTIC REPORT ---")
print(classification_report(y_test, y_pred_log))

print("\n--- RANDOM FOREST REPORT ---")
print(classification_report(y_test, y_pred_rf))
from sklearn.metrics import (
    precision_score, recall_score, f1_score,
    confusion_matrix, roc_auc_score, classification_report
)
import matplotlib.pyplot as plt
import seaborn as sns
cm_log = confusion_matrix(y_test, y_pred_log)
cm_rf = confusion_matrix(y_test, y_pred_rf)

print("\nConfusion Matrix - Logistic Regression:\n", cm_log)
print("\nConfusion Matrix - Random Forest:\n", cm_rf)
log_roc = roc_auc_score(y_test, log_model.predict_proba(X_test)[:, 1])
rf_roc = roc_auc_score(y_test, rf_model.predict_proba(X_test)[:, 1])

print("\nROC-AUC Scores:")
print("Logistic Regression:", log_roc)
print("Random Forest:", rf_roc)
print("\n--- LOGISTIC METRICS ---")
print("Precision:", precision_score(y_test, y_pred_log))
print("Recall:", recall_score(y_test, y_pred_log))
print("F1 Score:", f1_score(y_test, y_pred_log))

print("\n--- RANDOM FOREST METRICS ---")
print("Precision:", precision_score(y_test, y_pred_rf))
print("Recall:", recall_score(y_test, y_pred_rf))
print("F1 Score:", f1_score(y_test, y_pred_rf))
plt.figure(figsize=(5,4))
sns.heatmap(cm_log, annot=True, fmt="d", cmap="Blues")
plt.title("Logistic Regression Confusion Matrix")
plt.xlabel("Predicted")
plt.ylabel("Actual")
plt.show()

plt.figure(figsize=(5,4))
sns.heatmap(cm_rf, annot=True, fmt="d", cmap="Greens")
plt.title("Random Forest Confusion Matrix")
plt.xlabel("Predicted")
plt.ylabel("Actual")
plt.show()
import joblib

joblib.dump(rf_model, "credit_model.pkl")

print("Model saved successfully!")