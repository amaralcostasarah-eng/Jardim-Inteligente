#include <LiquidCrystal.h>

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

const int pinoSensorUmidade = A0;
const int pinoSensorPh = A1; // Pino para o sensor de pH
const int limiarSeco = 20;
const int tempoRega = 10; // Tempo de rega em segundos
int umidadeSolo = 0;
int V = 7;
float phValue = 0;

void setup() {
    pinMode(V, OUTPUT);
    lcd.begin(16, 2); // Inicializa o LCD no modo padrão
    lcd.print("Rega Inteligente ");
    Serial.begin(9600); // Ajuste para 9600 ou 115200
}

void loop() {
    // Leitura da umidade
    umidadeSolo = analogRead(pinoSensorUmidade);
    umidadeSolo = map(umidadeSolo, 1023, 0, 0, 100); 

    lcd.setCursor(0, 0); // Exibe a umidade na linha 1
    lcd.print("Umidade: ");
    lcd.print(umidadeSolo);
    lcd.print(" % ");

    delay(2500);

    // Verifica se é necessário regar
    if (umidadeSolo < limiarSeco) {
        lcd.setCursor(0, 1); // Exibe status de rega na linha 2
        lcd.print("    Regando     ");
        digitalWrite(V, HIGH);
        delay(tempoRega * 1000);
        digitalWrite(V, LOW);
    } else {
        lcd.setCursor(0, 1); // Exibe status de solo encharcado na linha 2
        lcd.print("Solo Encharcado ");
    }

    // Leitura do pH
    int sensorValue = analogRead(pinoSensorPh);
    float voltage = sensorValue * (5.0 / 1023.0);
    phValue = 3.5 * voltage + 0.5;

    // Imprime o valor do pH no monitor serial
    Serial.print("Valor do pH: ");
    Serial.println(phValue);

    // Exibe o valor do pH no LCD
    lcd.setCursor(0, 1); // Exibe o pH na linha 2
    lcd.print("pH: ");
    lcd.print(phValue);
    delay(2500); // Tempo para exibir o valor do pH no LCD
}