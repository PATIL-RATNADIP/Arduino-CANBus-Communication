
#include <SPI.h>
#include <mcp_can.h>

#define CAN_CS 53

#define MY_NODE_ID 0x102
#define SENDER_ID  0x101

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

  Serial.println("NODE 2 RECEIVER READY");
  Serial.println("Waiting for NODE 1 messages...");
}

void loop()
{
  if (CAN_MSGAVAIL == CAN.checkReceive())
  {
    unsigned long receivedID;
    byte len;
    byte data[8];

    CAN.readMsgBuf(&receivedID, &len, data);

    if (receivedID == SENDER_ID)
    {
      Serial.println("------------------------");

      Serial.print("RECEIVER NODE ID: 0x");
      Serial.println(MY_NODE_ID, HEX);

      Serial.print("SENDER NODE ID: 0x");
      Serial.println(receivedID, HEX);

      Serial.print("RECEIVED MESSAGE: ");

      for (byte i = 0; i < len; i++)
      {
        Serial.write(data[i]);
      }

      Serial.println();
      Serial.println("STATUS: MESSAGE RECEIVED");
    }
  }
}
