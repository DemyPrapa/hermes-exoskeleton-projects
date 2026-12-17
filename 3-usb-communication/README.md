# 3. USB Communication

Two-way communication between a computer (Python) and an Arduino over USB.

| File | What it is |
|---|---|
| [`usb_communication.ino`](usb_communication/usb_communication.ino) | Arduino program |
| [`usb_communication.py`](usb_communication.py) | Python program for the computer |
| [`first_test.py`](first_test.py) | First simple test, which only sends a message every second |

## Running it

1. Upload `usb_communication.ino` to the Arduino and close the Serial Monitor.
2. On the computer:

```bash
pip install pyserial
python usb_communication.py
```

## Commands

| Command | Reply | Counted as |
|---|---|---|
| `STATUS` | `OK` | sent and OK |
| `ECHO <message>` | the same message | sent |
| `EXIT` | closes the Python program | |
| anything else | `UNKNOWN COMMAND` | sent |

## How it works

**Arduino**

- Prints `Arduino is ready!` when it starts.
- Reads one line at a time, up to 50 characters, so the buffer cannot overflow.
- Uses the watchdog timer to restart by itself if it is stuck for 8 seconds.

**Python**

- Finds the USB port of the Arduino automatically.
- Counts the commands sent and the successful `OK` replies.
- If the Arduino is unplugged, it waits for it to reconnect and sends the last command again.
