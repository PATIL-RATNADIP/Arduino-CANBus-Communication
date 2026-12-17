

//communication from node 2

#include <SPI.h>
#include <mcp_can.h>

#define CAN_CS 53

#define MY_NODE_ID 0x102
#define PEER_ID    0x101

#define SEND_DELAY 300

MCP_CAN CAN(CAN_CS);

// Transmit variables
byte txCounter = 0;
unsigned long lastTxTime = 0;

char inputMessage[7];
char pendingMessage[7];

byte inputLen = 0;
byte pendingLen = 0;

bool messagePending = false;

// Receive variables
unsigned long receivedID;
byte rxLen;
byte rxData[8];

void setup()
{
  Serial.begin(9600);

  pinMode(CAN_CS, OUTPUT);
  digitalWrite(CAN_CS, HIGH);

  SPI.begin();

  while (CAN.begin(MCP_ANY, CAN_500KBPS,
                   MCP_8MHZ) != CAN_OK)
  {
    Serial.println("CAN INIT FAILED");
    delay(1000);
  }

  CAN.setMode(MCP_NORMAL);

  lastTxTime = millis();

  Serial.println("NODE 2 READY");
  Serial.println("MY ID: 0x102");
  Serial.println("CONNECTED TO NODE 2: 0x101");
  Serial.println("Enter message (maximum 6 characters):");
}

// ---------------------------------
// RECEIVE FUNCTION
// ---------------------------------

void receiveMessage()
{
  if (CAN_MSGAVAIL == CAN.checkReceive())
  {
    receivedID = 0;
    rxLen = 0;

    CAN.readMsgBuf(&receivedID, &rxLen, rxData);

    if (rxLen >= 2 &&
        receivedID == PEER_ID &&
        rxData[0] == (MY_NODE_ID & 0xFF))
    {
      byte receivedCounter = rxData[1];

      Serial.println();
      Serial.println("----------------------------");

      Serial.print("RECEIVER ID: 0x");
      Serial.println(MY_NODE_ID, HEX);

      Serial.print("SENDER ID: 0x");
      Serial.println(receivedID, HEX);

      Serial.print("MESSAGE COUNTER: ");
      Serial.println(receivedCounter);

      Serial.print("RECEIVED MESSAGE: ");

      for (byte i = 2; i < rxLen; i++)
      {
        Serial.write(rxData[i]);
      }

      Serial.println();
      Serial.println("STATUS: MESSAGE RECEIVED");

      Serial.println("----------------------------");
      Serial.println("Enter next message:");
    }
  }
}

// ---------------------------------
// TRANSMIT FUNCTION
// ---------------------------------

void transmitMessage()
{
  if (messagePending &&
      millis() - lastTxTime >= SEND_DELAY)
  {
    byte txData[8] = {0};

    txCounter++;

    // Receiver ID
    txData[0] = PEER_ID & 0xFF;

    // Message counter
    txData[1] = txCounter;

    // Message data
    for (byte i = 0; i < pendingLen; i++)
    {
      txData[i + 2] = pendingMessage[i];
    }

    byte result = CAN.sendMsgBuf(
      MY_NODE_ID,
      0,
      pendingLen + 2,
      txData
    );

    if (result == CAN_OK)
    {
      Serial.println();
      Serial.println("----------------------------");

      Serial.print("SENDER ID: 0x");
      Serial.println(MY_NODE_ID, HEX);

      Serial.print("RECEIVER ID: 0x");
      Serial.println(PEER_ID, HEX);

      Serial.print("MESSAGE COUNTER: ");
      Serial.println(txCounter);

      Serial.print("SENT MESSAGE: ");

      Serial.write(pendingMessage, pendingLen);
      Serial.println();

      Serial.println("STATUS: MESSAGE SENT");
    }
    else
    {
      Serial.println("CAN TRANSMISSION FAILED");
    }

    lastTxTime = millis();
    messagePending = false;
    pendingLen = 0;

    Serial.println("Enter next message:");
  }
}

// ---------------------------------
// SERIAL INPUT FUNCTION
// ---------------------------------

void readSerialMessage()
{
  if (messagePending)
    return;

  while (Serial.available() > 0)
  {
    char ch = Serial.read();

    if (ch == '\r')
      continue;

    if (ch == '\n')
    {
      if (inputLen > 0)
      {
        for (byte i = 0; i < inputLen; i++)
        {
          pendingMessage[i] = inputMessage[i];
        }

        pendingLen = inputLen;
        messagePending = true;
        inputLen = 0;
      }

      return;
    }

    if (inputLen < 6)
    {
      inputMessage[inputLen++] = ch;
    }
  }
}

// ---------------------------------
// MAIN LOOP
// ---------------------------------

void loop()
{
  receiveMessage();

  transmitMessage();

  readSerialMessage();
}
