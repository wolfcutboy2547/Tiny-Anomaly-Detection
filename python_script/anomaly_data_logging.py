import serial
import csv

ser = serial.Serial('/dev/ttyUSB2', 115200) 
filename = "/home/wolfcutboy/PlatformIO/TinyML/model/anomaly_data.csv"

print(f"Recording to {filename}... Press Ctrl+C to stop.")

with open(filename, mode="w", newline='') as file:
    writer = csv.writer(file)
    try:
        while True:
            line = ser.readline().decode('utf-8').strip()
            if line:
                writer.writerow([line])
    except KeyboardInterrupt:
        print("\nDone recording!")