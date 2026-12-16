
#include <SPI.h>
#include <mcp_can.h>

#define CAN_CS 53

#define NODE_ID 0x101
#define TARGET_ID 0x102

MCP_CAN CAN(CAN_CS);

void setup()
{
  Serial.begin(9600);

  pinMode(53, OUTPUT);
  digitalWrite(53, HIGH);

  SPI.begin();

  while (CAN.begin(MCP_ANY, CAN_500KBPS,
                   MCP_8MHZ) != CAN_OK)
  {
    Serial.println("CAN INIT FAILED");
    delay(1000);
  }

  CAN.setMode(MCP_NORMAL);

  Serial.println("NODE 1 READY");
  Serial.println("Enter message and press SEND:");
}

void loop()
{
  if (Serial.available() > 0)
  {
    char message[8] = {0};

    // Read up to 8 characters
    byte len = Serial.readBytesUntil(
      '\n', message, 8
    );

    if (len > 0)
    {
      byte result = CAN.sendMsgBuf(
        NODE_ID, 0, len, (byte*)message
      );

      if (result == CAN_OK)
      {
        Serial.print("SENT TO NODE 2 | ID: 0x");
        Serial.println(NODE_ID, HEX);

        Serial.print("MESSAGE: ");
        Serial.println(message);
      }
      else
      {
        Serial.println("CAN TRANSMISSION FAILED");
      }
    }
  }
}
