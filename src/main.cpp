#include <Arduino.h>
#include <msp430.h>
#include "scoreboard.h"

// available pins for assigning HIGH and LOW values
#define PIN1 P1_0  // Red LED
#define PIN1_1 P1_1  // Technically UART
#define PIN1_2 P1_2  // Also UART
#define PIN1_3 P1_3  // Input button
#define PIN2 P1_4  // Pin 2 on the display -> bottom horizontal light
#define PIN4 P1_5  // Pin 4 on the display -> bottom right light
#define PIN6 P1_6  // Pin 6 on the display -> digit on the right
#define PIN7 P1_7  // Pin 7 on the display -> upper right vertical light
#define PIN5 P2_0  // Pin 5 on the display -> middle horizontal light
#define PIN11 P2_1  // Pin 11 on the display -> top horizonontal light
#define PIN10 P2_2  // Pin 10 on the display -> upper left vertical light
#define PIN8 P2_3  // Pin 8 on the display -> third digit from the
#define PIN9 P2_4  // Pin 9 on the display -> second digit from the left
#define PIN12 P2_5  // Pin 12 on the display -> digit on the left

int score;

scoreboard sc;

void setup() {
    // write your initialization code here
    Serial.begin(9600);

    uint8_t pins[13] = { PIN1, PIN2, PIN4, PIN6, PIN7, PIN5, PIN11, PIN10, PIN8, PIN9, PIN12 };

    for (int i = 0; i < 11; i++) {
        pinMode(pins[i], OUTPUT);
    }

    // set most of these pins to output
    pinMode(PIN1_3, INPUT_PULLUP);

    // Initialize scores to 0
    score = 0;

    sc = scoreboard();

}

void display(const uint8_t* digit, int length) {

    const uint8_t pins[7] = { PIN1, PIN2, PIN4, PIN7, PIN5, PIN11, PIN10 };
    for (uint8_t i = 0; i < 7; i++) {
        digitalWrite(pins[i], LOW);
    }

    for (int i = 0; i < length; i++) {
        digitalWrite(digit[i], HIGH);
    }
}

void display(const int number) {

    const uint8_t zero[6] = { PIN11, PIN7, PIN4, PIN2, PIN1, PIN10 };
    const uint8_t one[2] = { PIN7, PIN4 };
    const uint8_t two[5] = { PIN11, PIN7, PIN5, PIN1, PIN2 };
    const uint8_t three[5] = { PIN11, PIN7, PIN5, PIN4, PIN2 };
    const uint8_t four[4] = { PIN10, PIN5, PIN7, PIN4 };
    const uint8_t five[5] = { PIN11, PIN10, PIN5, PIN4, PIN2 };
    const uint8_t six[6] = { PIN11, PIN10, PIN5, PIN4, PIN2, PIN1 };
    const uint8_t seven[3] = { PIN11, PIN7, PIN4 };
    const uint8_t eight[7] = { PIN11, PIN7, PIN5, PIN4, PIN2, PIN1, PIN10 };
    const uint8_t nine[6] = { PIN11, PIN7, PIN5, PIN4, PIN2, PIN10 };

    switch (number) {
        case 0: display(zero, 6); break;
        case 1: display(one, 2); break;
        case 2: display(two, 5); break;
        case 3: display(three, 5); break;
        case 4: display(four, 4); break;
        case 5: display(five, 5); break;
        case 6: display(six, 6); break;
        case 7: display(seven, 3); break;
        case 8: display(eight, 7); break;
        case 9: display(nine, 6); break;
        default: display(zero, 6); break;
    };

}

void multiplex(uint8_t digit) {
    // turn off all digits first and then activate the one you want
    uint8_t multiplexed[4] = { PIN6, PIN8, PIN9, PIN12 };

    // set them all to HIGH to deactivate them
    for (uint8_t i = 0; i < 4; i++) {
        digitalWrite(multiplexed[i], HIGH);
    }

    // set the digit to low to activate it
    digitalWrite(digit, LOW);
}

// void temperature() {
//
//     const int raw = analogRead(TEMPSENSOR); // TODO: double check this is the correct way to use temp sensor
//
//     const double voltage = raw * (1.5 / 1023.0);
//
//     // convert voltage to celsius
//     const double celsius = (voltage - 0.986) / 0.00355;
//     const double fahrenheit = celsius * (9.0 / 5.0) + 32.0;
//
//     display(static_cast<int>(fahrenheit) % 10);
//     multiplex(PIN9);
//     display(static_cast<int>(fahrenheit) / 10);
//     multiplex(PIN12);
//
// }

void loop() {
    // write your code here

    if (Serial.available()) {
        const int c = Serial.read();
        if (c == 1) {
            sc.increment_team_1_score();
        } else if (c == 2) {
            sc.increment_team_2_score();
        }
    }
    // Serial.println("Hello there!!!1");

    digitalWrite(PIN12, HIGH);
    digitalWrite(PIN9, HIGH);
    digitalWrite(PIN8, HIGH);
    digitalWrite(PIN6, HIGH);

    display(sc.get_team_1_score() % 10);
    multiplex(PIN9);

    static bool lastButton = HIGH;

    const bool currentButton = digitalRead(PIN1_3);

    if (lastButton == HIGH && currentButton == LOW) {
        score++;
        sc.increment_team_1_score();
    }
    lastButton = currentButton;

    digitalWrite(PIN12, HIGH);
    digitalWrite(PIN9, HIGH);
    digitalWrite(PIN8, HIGH);
    digitalWrite(PIN6, HIGH);

    display(sc.get_team_1_score() / 10);
    multiplex(PIN12);

}