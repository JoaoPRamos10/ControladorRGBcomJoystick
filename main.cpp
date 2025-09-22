/*
 * CÓDIGO COM DUPLO MODO DE OPERAÇÃO
 *
 * MODO 1: SELEÇÃO DIRETA (Padrão)
 * - 4 Botões: Selecionam a cor base (Vermelho, Verde, Azul, Desligado).
 * - Analógico Y: Controla a intensidade.
 *
 * MODO 2: MISTURA DE CORES
 * - Analógico X: Percorre um espectro de cores (mistura).
 * - Analógico Y: Controla a intensidade.
 *
 * TROCA DE MODO: Pressione o botão do próprio joystick (pino 8).
 */

// --- Definição dos Pinos ---

// Pinos do LED RGB (PWM)
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

// Pinos dos 4 Botões Externos
const int blueButtonPin = 2;
const int greenButtonPin = 3;
const int redButtonPin = 4;
const int offButtonPin = 5;

// Pinos do Módulo Joystick
const int joyXPin = A0; // Eixo X para misturar cores
const int joyYPin = A1; // Eixo Y para controlar intensidade
const int joySWPin = 8; // Botão do joystick para alternar o modo

// --- Variáveis de Estado Globais ---

// Guarda a cor base selecionada pelos botões no Modo 1
int activeRed = 0;
int activeGreen = 0;
int activeBlue = 0;

// Guarda o modo de operação atual
// false = Modo de Seleção Direta, true = Modo de Mistura de Cores
bool mixingMode = false;

// Variáveis para controle do clique do botão de modo
bool modeButtonPressed = false;

void setup() {
  Serial.begin(9600);

  // Configuração dos pinos de saída e entrada
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  pinMode(redButtonPin, INPUT_PULLUP);
  pinMode(greenButtonPin, INPUT_PULLUP);
  pinMode(blueButtonPin, INPUT_PULLUP);
  pinMode(offButtonPin, INPUT_PULLUP);
  
  pinMode(joySWPin, INPUT_PULLUP); // Botão de modo
  
  setColor(0, 0, 0); 
  Serial.println(">>> MODO DE SELECAO DIRETA ATIVADO <<<");
  Serial.println("Pressione um botao para escolher a cor.");
  Serial.println("Pressione o botao do joystick para trocar de modo.");
}

void loop() {
  // A primeira coisa a fazer é verificar se o usuário quer trocar de modo
  handleModeSwitch();

  if (mixingMode == false) {
    // --- LÓGICA DO MODO DE SELEÇÃO DIRETA (SEU CÓDIGO ORIGINAL) ---
    
    // Leitura dos botões para definir a cor ativa
    if (digitalRead(redButtonPin) == LOW) {
      activeRed = 255; activeGreen = 0; activeBlue = 0;
    }
    if (digitalRead(greenButtonPin) == LOW) {
      activeRed = 0; activeGreen = 255; activeBlue = 0;
    }
    if (digitalRead(blueButtonPin) == LOW) {
      activeRed = 0; activeGreen = 0; activeBlue = 255;
    }
    if (digitalRead(offButtonPin) == LOW) {
      activeRed = 0; activeGreen = 0; activeBlue = 0;
    }
  } else {
    // --- LÓGICA DO MODO DE MISTURA DE CORES (NOVA FUNÇÃO) ---
    
    // Lê a posição do eixo X para definir a cor base
    int joyXValue = analogRead(joyXPin);
    calculateSpectrumColor(joyXValue, activeRed, activeGreen, activeBlue);
  }

  // --- CONTROLE DE INTENSIDADE (COMUM AOS DOIS MODOS) ---
  int joyYValue = analogRead(joyYPin);
  int intensity = map(joyYValue, 0, 1023, 0, 255);

  // Aplica a intensidade à cor ativa (seja ela do botão ou da mistura)
  int finalRed = map(intensity, 0, 255, 0, activeRed);
  int finalGreen = map(intensity, 0, 255, 0, activeGreen);
  int finalBlue = map(intensity, 0, 255, 0, activeBlue);

  // Envia a cor final para o LED
  setColor(finalRed, finalGreen, finalBlue);
  
  delay(20); // Delay um pouco menor para a mistura de cores ser mais fluida
}

// Função que gerencia o clique do botão de troca de modo
void handleModeSwitch() {
  if (digitalRead(joySWPin) == LOW && !modeButtonPressed) {
    modeButtonPressed = true;
    mixingMode = !mixingMode; // Inverte o modo (de true para false, ou de false para true)

    if (mixingMode) {
      Serial.println("\n>>> MODO DE MISTURA DE CORES ATIVADO <<<");
      Serial.println("Mova o analogico (esquerda/direita) para misturar as cores.");
    } else {
      Serial.println("\n>>> MODO DE SELECAO DIRETA ATIVADO <<<");
      Serial.println("Use os 4 botoes para escolher a cor.");
    }
  }
  if (digitalRead(joySWPin) == HIGH) {
    modeButtonPressed = false;
  }
}

// Função que calcula a cor do "arco-íris" com base na posição X do analógico
void calculateSpectrumColor(int xValue, int &r, int &g, int &b) {
  // O valor de x vai de 0 a 1023. Dividimos em 3 seções.
  if (xValue < 341) { // De Vermelho para Verde
    r = map(xValue, 0, 341, 255, 0);
    g = map(xValue, 0, 341, 0, 255);
    b = 0;
  } else if (xValue < 682) { // De Verde para Azul
    r = 0;
    g = map(xValue, 341, 682, 255, 0);
    b = map(xValue, 341, 682, 0, 255);
  } else { // De Azul de volta para Vermelho
    r = map(xValue, 682, 1023, 0, 255);
    g = 0;
    b = map(xValue, 682, 1023, 255, 0);
  }
}

// Função auxiliar para definir a cor do LED RGB
void setColor(int red, int green, int blue) {
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);
}
