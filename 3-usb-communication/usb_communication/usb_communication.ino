#include <avr/wdt.h>  // Watchdog timer

String receivedData = ""; // Received text

void setup() {
  Serial.begin(9600);
  while (!Serial) {;}  // Wait for the connection

  Serial.println("Arduino is ready!");

  wdt_enable(WDTO_8S);  // Restart if the program is stuck for 8 seconds
}

void loop() {
  wdt_reset();  // The program is running, so do not restart

  while (Serial.available() > 0) {
    char c = Serial.read();

    if (c == '\n') { // End of the command
      processCommand(receivedData);
      receivedData = "";  // Clear the buffer
    }
    else if (receivedData.length() < 50) {  // Avoid buffer overflow
      receivedData += c;
    }
    else {  // Too long, so discard it
      receivedData = "";
    }
  }
}

void processCommand(String command) {
  command.trim(); // Remove spaces

  if (command == "STATUS") {
    Serial.println("OK");
  }
  else if (command.startsWith("ECHO ")) {  // Starts with "ECHO "
    String message = command.substring(5); // Keep the rest of the message
    Serial.println(message);  // Send it back
  }
  else {
    Serial.println("UNKNOWN COMMAND");
  }
}
