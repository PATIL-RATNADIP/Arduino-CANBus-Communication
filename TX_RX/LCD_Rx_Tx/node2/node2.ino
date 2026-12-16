
#include <SPI.h>
#include <mcp_can.h>
#include <LiquidCrystal.h>

// CAN CONFIGURATION
#define CAN_CS 53

#define MY_NODE_ID 0x102
#define PEER_ID    0x101

// BUTTON
#define BUTTON_PIN 2
#define DEBOUNCE_DELAY 40

// LCD: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(22, 23, 24, 25, 26, 27);

MCP_CAN CAN(CAN_CS);

// BUTTON VARIABLES
bool lastReading = HIGH;
bool buttonState = HIGH;
unsigned long debounceTime = 0;

// COUNTER
byte pushCounter = 0;

// RECEIVE VARIABLES
unsigned long receivedID;
byte rxLen;
byte rxData[8];

void setup()
{
  pinMode(CAN_CS, OUTPUT);
  digitalWrite(CAN_CS, HIGH);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  lcd.begin(16, 2);
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("NODE 2 STARTING");

  SPI.begin();

  while (CAN.begin(MCP_ANY, CAN_500KBPS,
                   MCP_8MHZ) != CAN_OK)
  {
    lcd.clear();
    lcd.print("CAN INIT FAILED");
    delay(1000);
  }

  CAN.setMode(MCP_NORMAL);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("NODE 2 READY");

  lcd.setCursor(0, 1);
  lcd.print("ID: 0x102");
}

void loop()
{
  checkButton();
  receiveMessage();
}

// BUTTON DETECTION

void checkButton()
{
  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading)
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
        pushCounter++;
        sendMessage();
      }
    }
  }

  lastReading = reading;
}

// SEND MESSAGE

void sendMessage()
{
  byte data[3];

  // RECEIVER ID
  data[0] = PEER_ID & 0xFF;

  // MESSAGE COUNTER
  data[1] = pushCounter;

  // MESSAGE TYPE: NODE 1
  data[2] = 1;

  byte result = CAN.sendMsgBuf(
    MY_NODE_ID,
    0,
    3,
    data
  );

  if (result == CAN_OK)
  {
    displayMessage(
      MY_NODE_ID,
      PEER_ID,
      pushCounter,
      "Hey N1"
    );
  }
  else
  {
    lcd.clear();
    lcd.print("SEND FAILED");
    lcd.setCursor(0, 1);
    lcd.print("CHECK CAN BUS");
  }
}

// RECEIVE MESSAGE

void receiveMessage()
{
  if (CAN.checkReceive() == CAN_MSGAVAIL)
  {
    receivedID = 0;
    rxLen = 0;

    CAN.readMsgBuf(&receivedID, &rxLen, rxData);

    if (receivedID == PEER_ID &&
        rxLen == 3 &&
        rxData[0] == (MY_NODE_ID & 0xFF))
    {
      byte counter = rxData[1];

      if (rxData[2] == 2)
      {
        displayMessage(
          receivedID,
          MY_NODE_ID,
          counter,
          "Hey N2"
        );
      }
    }
  }
}

// LCD DISPLAY

void displayMessage(
  unsigned long sender,
  unsigned long receiver,
  byte counter,
  const char *message
)
{
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("S:");
  lcd.print(sender, HEX);

  lcd.print(" R:");
  lcd.print(receiver, HEX);

  lcd.setCursor(0, 1);
  lcd.print("#");
  lcd.print(counter);
  lcd.print(" ");
  lcd.print(message);
}
