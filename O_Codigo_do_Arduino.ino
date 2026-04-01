#include "HX711.h"
#include <LiquidCrystal_I2C.h>

// Pinos do seu setup
const int DOUT_PIN = 3;             // HX711 DT
const int SCK_PIN = 2;              // HX711 SCK
const int RELE_PIN = 8;             // Pino do relé (bomba)
const int BOTAO_UNICO = 5;          // Pino do botão único

// LCD I2C - endereço 0x27 (troque para 0x3F se não acender)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Calibração e limites
const float FATOR_CALIBRACAO = 742.38;  // Seu fator
const float PESO_MINIMO_PARA_ENCHER = 80.0;   // Liga bomba abaixo disso
const float PESO_CHEIO_200ML = 280.0;         // Desliga acima disso
const float PESO_VAZIO_ABSOLUTO = 30.0;       // Abaixo disso: "sem nada"

HX711 scale;

bool bombaLigada = false;  // Controle do estado da bomba

// Variáveis para detecção de clique
unsigned long tempoApertado = 0;
const unsigned long TEMPO_CLIQUE_LONGO = 1000;  // 1 segundo para desligar (emergência)

void setup() {
  Serial.begin(9600);
  Serial.println("=== ENCHIMENTO AUTOMÁTICO 200ML + LCD ===");

  // Inicializa LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Iniciando...");
  lcd.setCursor(0, 1);
  lcd.print("Aguarde 5s");
  delay(2000);

  pinMode(RELE_PIN, OUTPUT);
  digitalWrite(RELE_PIN, HIGH);  // Desligado

  pinMode(BOTAO_UNICO, INPUT_PULLUP);

  scale.begin(DOUT_PIN, SCK_PIN);
  scale.set_scale(FATOR_CALIBRACAO);

  // Tara automática inicial
  lcd.clear();
  lcd.print("Tara em 5s...");
  lcd.setCursor(0, 1);
  lcd.print("Remova tudo!");
  Serial.println("Tara automática em 5s... remova peso");
  delay(5000);
  scale.tare(50);
  lcd.clear();
  lcd.print("Tara OK!");
  lcd.setCursor(0, 1);
  lcd.print("Coloque garrafa");
  Serial.println("Tara OK! Coloque garrafa vazia.");
  delay(2000);
  lcd.clear();
}

void loop() {
  float peso = scale.get_units(10);
  if (peso < 0) peso = 0;

  // Atualiza LCD com peso
  lcd.setCursor(0, 0);
  lcd.print("Peso: ");
  lcd.print(peso, 1);
  lcd.print(" g   ");  // Limpa o resto da linha

  // Atualiza status na linha 2
  lcd.setCursor(0, 1);
  lcd.print("                ");  // Limpa linha 2

  // Detecção do botão (pino 5)
  if (digitalRead(BOTAO_UNICO) == LOW) {  // Botão apertado
    if (tempoApertado == 0) {
      tempoApertado = millis();  // Marca o início
    }

    unsigned long tempoDecorrido = millis() - tempoApertado;

    if (tempoDecorrido >= TEMPO_CLIQUE_LONGO) {
      // Clique longo: desliga bomba (emergência)
      digitalWrite(RELE_PIN, HIGH);
      bombaLigada = false;
      lcd.setCursor(0, 1);
      lcd.print("Emergencia!");
      Serial.println(" → CLIQUE LONGO: EMERGÊNCIA! Bomba desligada");
      delay(1500);  // Evita repetição
      tempoApertado = 0;
    }
  } else {  // Botão solto
    if (tempoApertado != 0) {
      // Foi solto após aperto
      unsigned long tempoDecorrido = millis() - tempoApertado;

      if (tempoDecorrido < TEMPO_CLIQUE_LONGO) {
        // Clique rápido: liga bomba
        digitalWrite(RELE_PIN, LOW);
        bombaLigada = true;
        lcd.setCursor(0, 1);
        lcd.print("Bomba ligada!");
        Serial.println(" → CLIQUE RÁPIDO: Bomba LIGADA");
      }

      tempoApertado = 0;
    }
  }

  // Mensagem se sem nada
  if (peso < PESO_VAZIO_ABSOLUTO) {
    lcd.setCursor(0, 1);
    lcd.print("Sem nada/vazia");
    Serial.print("SEM NADA / VAZIA");
  }

  // Controle automático (se bomba ligada)
  if (bombaLigada) {
    if (peso >= PESO_CHEIO_200ML) {
      digitalWrite(RELE_PIN, HIGH);
      bombaLigada = false;
      lcd.setCursor(0, 1);
      lcd.print("Esta cheia! :)");
      Serial.print(" → 200ML CHEIO! Bomba desligada");
    } else if (peso > 200) {
      lcd.setCursor(0, 1);
      lcd.print("Quase cheia!");
      Serial.print(" → Enchendo... (quase cheia)");
    } else if (peso > 100) {
      lcd.setCursor(0, 1);
      lcd.print("Falta pouco!");
      Serial.print(" → Enchendo... (falta pouco)");
    } else {
      lcd.setCursor(0, 1);
      lcd.print("Enchendo 200ml");
      Serial.print(" → Enchendo...");
    }
  }

  Serial.println();
  delay(100);  // Resposta rápida ao botão
}