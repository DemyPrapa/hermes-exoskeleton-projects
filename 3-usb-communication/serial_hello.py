import serial
import time

ser = serial.Serial('COM3', 9600, timeout=1)
time.sleep(2)

try:
    while True:

        ser.write(b'Hello, microcontroller!\n')
        time.sleep(1)

        if ser.in_waiting > 0:
            response = ser.readline().decode('utf-8').strip()
            print(f"Received: {response}")

except KeyboardInterrupt:

    print("Communication terminated.")
    ser.close()
