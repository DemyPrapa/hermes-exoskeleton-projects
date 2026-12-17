import serial
import time
import serial.tools.list_ports

BAUD_RATE = 9600
TIMEOUT = 2  # Gives the Arduino time to answer

def find_arduino_port():
    """ Finds the Arduino port automatically """
    while True:
        ports = list(serial.tools.list_ports.comports())
        for port in ports:
            if port.vid and port.pid:
                if (port.vid == 0x2341) or ("Arduino" in port.description):
                    print(f"✅ Found Arduino at: {port.device}")
                    return port.device

        print("⏳ Waiting for Arduino to be reconnected...")
        time.sleep(2)  # Wait 2 seconds before trying again

def initialize_serial(port):
    """ Connects to the Arduino """
    while True:
        try:
            ser = serial.Serial(port, BAUD_RATE, timeout=TIMEOUT)
            time.sleep(2)  # Wait for the connection to settle
            print(f"✅ Connected to {port}")
            return ser
        except serial.SerialException:
            print(f"⚠ Arduino not found on {port}. Retrying...")
            time.sleep(2)  # Wait before trying again
            port = find_arduino_port()  # Look for the Arduino again

def send_command(ser, command):
    """ Sends a command to the Arduino and returns the answer """
    try:
        ser.reset_input_buffer()
        ser.write((command + "\n").encode())

        response = ser.readline().decode().strip()
        print(f"Raw response: {response}")  # Show what Python receives

        return response if response else "No response received"
    except serial.SerialException:
        print("Connection lost. Waiting for reconnection...")
        return None  # None means the connection was lost

def main():
    port = find_arduino_port()
    ser = initialize_serial(port)

    total_sent = 1  # Start from 1
    total_ok = 0

    while True:
        print("\nAvailable commands: STATUS, ECHO <message>, EXIT")
        command = input("Enter command: ").strip()

        if command.upper() == "EXIT":
            print("Exiting...")
            ser.close()
            break

        response = send_command(ser, command)

        while response is None:  # Connection lost
            ser.close()
            print("Reconnecting to Arduino...")
            port = find_arduino_port()
            ser = initialize_serial(port)
            response = send_command(ser, command)  # Send the last command again

        if response == "OK":
            total_ok += 1
            print(f"OK received. Sent: {total_sent}, OK: {total_ok}")
        elif response.startswith("ECHO") or response:  # Any other answer
            print(f"Response: {response}")
            print(f"Sent: {total_sent}, OK: {total_ok}")  # Show the counters
        else:
            print(f"No valid response. Sent: {total_sent}, OK: {total_ok}")

        total_sent += 1  # Count the command
        time.sleep(1)  # Wait 1 second before the next command

if __name__ == "__main__":
    main()
