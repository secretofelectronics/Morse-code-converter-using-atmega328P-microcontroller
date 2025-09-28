#include <SoftwareSerial.h>

// HC-05 on D2 (RX), D3 (TX)
SoftwareSerial BTSerial(2, 3);

const int ledPin = 4;  // Built-in LED

// Morse code table in PROGMEM to save RAM
struct Morse {
  char letter;
  const char *code;
};

const Morse morseTable[] PROGMEM = {
  {'A', ".-"},   {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, 
  {'E', "."},    {'F', "..-."}, {'G', "--."},  {'H', "...."}, 
  {'I', ".."},   {'J', ".---"}, {'K', "-.-"},  {'L', ".-.."}, 
  {'M', "--"},   {'N', "-."},   {'O', "---"},  {'P', ".--."}, 
  {'Q', "--.-"}, {'R', ".-."},  {'S', "..."},  {'T', "-"}, 
  {'U', "..-"},  {'V', "...-"}, {'W', ".--"},  {'X', "-..-"}, 
  {'Y', "-.--"}, {'Z', "--.."}, 
  {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"}, 
  {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."}, 
  {'8', "---.."}, {'9', "----."}
};

const int tableSize = sizeof(morseTable) / sizeof(morseTable[0]);

// Morse timings
#define DOT 200
#define DASH (DOT * 3)
#define SYMBOL_SPACE DOT
#define LETTER_SPACE (DOT * 3)
#define WORD_SPACE (DOT * 7)

void setup() {
  pinMode(ledPin, OUTPUT);
  BTSerial.begin(9600); // Bluetooth
  Serial.begin(9600);   // Debugging
}

void loop() {
  if (BTSerial.available()) {
    char inputText[64];
    int len = BTSerial.readBytesUntil('\n', inputText, sizeof(inputText) - 1);
    inputText[len] = '\0'; // Null terminate
    
    // Convert to uppercase
    for (int i = 0; i < len; i++) {
      if (inputText[i] >= 'a' && inputText[i] <= 'z') {
        inputText[i] -= 32;
      }
    }

    Serial.print("Received: ");
    Serial.println(inputText);

    BTSerial.print("Morse: ");

    for (int i = 0; i < len; i++) {
      char c = inputText[i];
      if (c == ' ') {
        BTSerial.print("/ ");
        delay(WORD_SPACE);
      } else {
        const char* morseCode = getMorse(c);
        if (morseCode) {
          BTSerial.print(morseCode);
          BTSerial.print(" ");
          blinkMorse(morseCode);
          delay(LETTER_SPACE);
        }
      }
    }
    BTSerial.println();
  }
}

// Lookup function
const char* getMorse(char c) {
  for (int i = 0; i < tableSize; i++) {
    if (pgm_read_byte(&morseTable[i].letter) == c) {
      return (const char*)pgm_read_word(&morseTable[i].code);
    }
  }
  return nullptr;
}

// Blink LED
void blinkMorse(const char *code) {
  for (int i = 0; code[i] != '\0'; i++) {
    if (code[i] == '.') {
      digitalWrite(ledPin, HIGH);
      delay(DOT);
    } else if (code[i] == '-') {
      digitalWrite(ledPin, HIGH);
      delay(DASH);
    }
    digitalWrite(ledPin, LOW);
    delay(SYMBOL_SPACE);
  }
}
