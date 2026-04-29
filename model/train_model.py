import os
os.environ['TF_ENABLE_ONEDNN_OPTS'] = '0'
os.environ['TF_USE_LEGACY_KERAS'] = '1'

import numpy as np
import pandas as pd
import tensorflow as tf
from tensorflow.keras import layers, models

print("Loading CSV files...")
df_normal = pd.read_csv('normal_data.csv', header=None)
df_anomaly = pd.read_csv('anomaly_data.csv', header=None)

df_normal[0] = df_normal[0].astype(str).str.extract(r'([-+]?\d*\.\d+|\d+)').astype(float)
df_anomaly[0] = df_anomaly[0].astype(str).str.extract(r'([-+]?\d*\.\d+|\d+)').astype(float)

df_normal = df_normal.dropna()
df_anomaly = df_anomaly.dropna()

raw_normal_data = df_normal[0].values
raw_anomaly_data = df_anomaly[0].values

WINDOW_SIZE = 20
STEP_SIZE = 1

def create_sliding_windows(data, label):
    x, y = [], []
    for i in range(0, len(data) - WINDOW_SIZE, STEP_SIZE):
        window = data[i : i + WINDOW_SIZE]
        x.append(window)
        y.append(label)
    return np.array(x), np.array(y)

print("Applying")
x_normal, y_normal = create_sliding_windows(raw_normal_data, 0)
x_anomaly, y_anomaly = create_sliding_windows(raw_anomaly_data, 1)

x = np.concatenate((x_normal, x_anomaly))
y = np.concatenate((y_normal, y_anomaly))

x = x.astype(np.float32)
y = y.astype(np.float32)

print(f"Total training samples: {x.shape[0]}")
print(f"Shape of x: {x.shape}")

model = models.Sequential([
    layers.Dense(16, activation='relu', input_shape=(WINDOW_SIZE, )),
    layers.Dense(8, activation='relu'),
    layers.Dense(1, activation='sigmoid') 
])

model.compile(optimizer='adam', loss='binary_crossentropy', metrics=['accuracy'])
model.fit(x, y, epochs=20, batch_size=32, validation_split=0.2)

print("Bypassing Keras save bug using Concrete Function...")

run_model = tf.function(lambda x: model(x))
concrete_func = run_model.get_concrete_function(
    tf.TensorSpec([1, WINDOW_SIZE, 1], tf.float32)
)

converter = tf.lite.TFLiteConverter.from_concrete_functions([concrete_func])
tflite_model = converter.convert()

with open('model.tflite', 'wb') as f:
    f.write(tflite_model)
    
print("Converted to model.tflite successfully")

