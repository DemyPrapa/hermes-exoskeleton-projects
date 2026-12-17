# 3. USB Communication

Two-way communication between a computer (Python) and an Arduino over USB.

## First test

[`serial_hello.py`](serial_hello.py) sends a message to the Arduino every second and prints any reply.

```bash
pip install pyserial
python serial_hello.py
```

Change `COM3` in the script to the port of your Arduino.

## Final version

The final version has an Arduino sketch (`ArduinoUSB3_New`) and a Python program (`PythonUSB3_New`). Their code is not in this repository yet. This is how they work.

### Commands

| Command | Reply | Counted as |
|---|---|---|
| `STATUS` | `OK` | sent and OK |
| `ECHO <message>` | the same message | sent |
| `EXIT` | closes the Python program | |
| anything else | `UNKNOWN COMMAND` | sent |

### Arduino

- Prints `Arduino is ready!` when it starts.
- Reads one line at a time, up to 50 characters, so the buffer cannot overflow.
- Uses the watchdog timer to restart by itself if it is stuck for 8 seconds.

### Python

- Finds the USB port of the Arduino automatically.
- Counts the commands sent and the successful `OK` replies.
- If the Arduino is unplugged, it waits for it to reconnect and continues from where it stopped.
