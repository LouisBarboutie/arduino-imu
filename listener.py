import serial
import time

ser = serial.Serial("/dev/ttyACM0", 115200)
print("Opened serial device")

while True:
    lines = ser.read_all().decode().split("\n")
    for line in lines:
        if "Gyr" in line:
            print(line, end="\r")

    time.sleep(0.1)
