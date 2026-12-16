
#include <SPI.h>
#include <mcp_can.h>

#define CAN_CS 53
#define BUTTON_PIN 2

#define MY_NODE_ID 0x101
#define TARGET_ID  0x102

MCP_CAN CAN(CAN_CS);

bool lastButtonState = HIGH;
bool buttonState = HIGH;

unsigned long debounceTime = 0;

#define DEBOUNCE_DELAY 30

void setup()
{
  Serial.begin(9600);

  pinMode(CAN_CS, OUTPUT);
  digitalWrite(CAN_CS, HIGH);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  SPI.begin();

  while (CAN.begin(MCP_ANY, CAN_500KBPS,
                   MCP_8MHZ) != CAN_OK)
  {
    Serial.println("CAN INIT FAILED");
    delay(1000);
  }

  CAN.setMode(MCP_NORMAL);

  Serial.println("NODE 1 READY");
  Serial.println("NODE ID: 0x101");
}

void loop()
{
  checkButton();
  receiveMessage();
}

// BUTTON FUNCTION

void checkButton()
{
  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastButtonState)
  {
    debounceTime = millis();
  }

  if (millis() - debounceTime > DEBOUNCE_DELAY)
  {
    if (reading != buttonState)
    {
      buttonState = reading;

      if (buttonState == LOW)
      {
        sendMessage();
      }
    }
  }

  lastButtonState = reading;
}

// SEND MESSAGE
void sendMessage()
{
  char message[] = "Hey N1";

  byte totalLen = strlen(message);

  for (byte offset = 0; offset < totalLen; offset += 7)
  {
    byte data[8] = {0};

    data[0] = TARGET_ID & 0xFF;

    byte chunkLen = min((byte)7, (byte)(totalLen - offset));

    for (byte i = 0; i < chunkLen; i++)
    {
      data[i + 1] = message[offset + i];
    }

    byte result = CAN.sendMsgBuf(
      MY_NODE_ID, 0, chunkLen + 1, data
    );

    if (result != CAN_OK)
    {
      Serial.println("TRANSMISSION FAILED");
      return;
    }
  }

  Serial.print("SENDER ID: 0x");
  Serial.println(MY_NODE_ID, HEX);

  Serial.print("RECEIVER ID: 0x");
  Serial.println(TARGET_ID, HEX);

  Serial.println(message);
}

// RECEIVE MESSAGE

void receiveMessage()
{
  if (CAN.checkReceive() == CAN_MSGAVAIL)
  {
    unsigned long receivedID;
    byte len;
    byte data[8];

    CAN.readMsgBuf(&receivedID, &len, data);

    if (receivedID == TARGET_ID &&
        len >= 1 &&
        data[0] == (MY_NODE_ID & 0xFF))
    {
      Serial.println("--------------------");

      Serial.println("MESSAGE RECEIVED");

      Serial.print("RECEIVER ID: 0x");
      Serial.println(MY_NODE_ID, HEX);

      Serial.print("SENDER ID: 0x");
      Serial.println(receivedID, HEX);

      Serial.print("MESSAGE: ");

      for (byte i = 1; i < len; i++)
      {
        Serial.write(data[i]);
      }

      Serial.println();
    }
  }
}
