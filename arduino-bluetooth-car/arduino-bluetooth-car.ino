#include <SoftwareSerial.h>

#define PIN_IN1_1 7
#define PIN_IN2_1 6
#define PIN_IN3_1 5
#define PIN_IN4_1 4

SoftwareSerial BTSerial(12, 13);

char lastCommand = 0; // Запоминаем последнюю выполненную команду

void setup() {
    pinMode(PIN_IN1_1, OUTPUT);
    pinMode(PIN_IN2_1, OUTPUT);
    pinMode(PIN_IN3_1, OUTPUT);
    pinMode(PIN_IN4_1, OUTPUT);

    stopMotors();

    BTSerial.begin(9600);
    Serial.begin(9600);
    Serial.println("=== СТАРТ / ПЕРЕЗАГРУЗКА ПЛАТЫ ===");
}

void stopMotors() {
    digitalWrite(PIN_IN1_1, LOW);
    digitalWrite(PIN_IN2_1, LOW);
    digitalWrite(PIN_IN3_1, LOW);
    digitalWrite(PIN_IN4_1, LOW);
}

void loop() {
    if (BTSerial.available()) {
        char command = BTSerial.read();

        // Игнорируем пробелы, переносы строк и повтор той же команды при удержании кнопки
        if (command == '\r' || command == '\n' || command == lastCommand) {
            return;
        }

        lastCommand = command;
        Serial.print("Новая команда: ");
        Serial.println(command);

        switch(command) {
            case 'F': // ВПЕРЁД (70) — разносим старт бортов на 80 мс
                digitalWrite(PIN_IN1_1, HIGH);
                digitalWrite(PIN_IN2_1, LOW);
                delay(80);
                digitalWrite(PIN_IN3_1, LOW);
                digitalWrite(PIN_IN4_1, HIGH);
                break;

            case 'B': // НАЗАД (66)
                digitalWrite(PIN_IN1_1, LOW);
                digitalWrite(PIN_IN2_1, HIGH);
                delay(80);
                digitalWrite(PIN_IN3_1, HIGH);
                digitalWrite(PIN_IN4_1, LOW);
                break;

            case 'R': // ПОВОРОТ (82)
                digitalWrite(PIN_IN1_1, HIGH);
                digitalWrite(PIN_IN2_1, LOW);
                delay(80);
                digitalWrite(PIN_IN3_1, HIGH);
                digitalWrite(PIN_IN4_1, LOW);
                break;

            case 'L': // ПОВОРОТ (76)
                digitalWrite(PIN_IN1_1, LOW);
                digitalWrite(PIN_IN2_1, HIGH);
                delay(80);
                digitalWrite(PIN_IN3_1, LOW);
                digitalWrite(PIN_IN4_1, HIGH);
                break;

            case '0': // СТОП (48)
                stopMotors();
                break;
        }
    }
}

