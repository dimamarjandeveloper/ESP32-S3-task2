#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define BUTTON_PIN 0
#define RGB_LED_48 48
#define BUTTON_OUT_PIN 16
#define LED_OUT_15 15

Adafruit_NeoPixel led(1, RGB_LED_48, NEO_GRB + NEO_KHZ800);

uint8_t colorIndex = 0;
uint8_t ledSpeedIndex = 0;
int ledDelay = 100;
bool lastButtonState = HIGH;
bool lastOutButtonState = HIGH;

bool blinkEnabled = false;
bool ledOn = false;
unsigned long lastBlinkTime = 0;

void setup()
{
    Serial.begin(115200);
    delay(1000);

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(LED_OUT_15, OUTPUT_OPEN_DRAIN);
    digitalWrite(LED_OUT_15, HIGH);
    pinMode(BUTTON_OUT_PIN, INPUT_PULLUP);

    led.begin();
    led.setBrightness(30);
    led.clear();
    led.show();
}

void loop()
{
    bool buttonState = digitalRead(BUTTON_PIN);
    bool outButtonState = digitalRead(BUTTON_OUT_PIN);

    if (lastOutButtonState == HIGH && outButtonState == LOW)
    {
        switch (ledSpeedIndex)
        {
        case 0:
            ledDelay = 1000; // перше натискання: повільно
            Serial.println("set to 1000");
            break;

        case 1:
            ledDelay = 300; // друге натискання: швидко
            Serial.println("set to 300");
            break;
        }

        blinkEnabled = true;

        ledSpeedIndex = (ledSpeedIndex + 1) % 2;

        delay(50);
    }

    if (lastButtonState == HIGH && buttonState == LOW)
    {
        switch (colorIndex)
        {
        case 0:
            led.setPixelColor(0, led.Color(0, 255, 0));
            Serial.println("GREEN");
            break;

        case 1:
            led.setPixelColor(0, led.Color(255, 0, 0));
            Serial.println("RED");
            break;

        case 2:
            led.setPixelColor(0, led.Color(0, 0, 255));
            Serial.println("BLUE");
            break;
        }

        led.show();

        colorIndex = (colorIndex + 1) % 3;

        delay(50);
    }

    if (blinkEnabled && millis() - lastBlinkTime >= (unsigned long)ledDelay)
    {
        lastBlinkTime = millis();
        ledOn = !ledOn;
        digitalWrite(LED_OUT_15, ledOn ? LOW : HIGH);
    }

    lastButtonState = buttonState;
    lastOutButtonState = outButtonState;
}