#include <Servo.h>

Servo servos[6]; // Array de servos
int currentAngles[6] = {0, 0, 0, 0, 0, 0}; // Posições iniciais
int movementDirections[6] = {0, 0, 0, 0, 0, 0}; // Direção de cada servo
const int increment = 5; // Velocidade do movimento
unsigned long lastMoveTime = 0;
const int moveInterval = 30; // Intervalo entre movimentos

// Variáveis para a coreografia
bool danceMode = false;
int danceType = 0; // 0 = nenhuma, 1 = coreo1, 2 = coreo2, 3 = coreo3
int danceStep = 0;
unsigned long danceTimer = 0;
const int danceDelay = 1000; // Tempo entre os passos da coreografia

void setup() {
  Serial.begin(9600);
  
  // Atribui os pinos dos servos
  servos[0].attach(3);
  servos[1].attach(5);
  servos[2].attach(6);
  servos[3].attach(9);
  servos[4].attach(10);
  servos[5].attach(11);
  
  // Inicializa todos os servos
  for(int i = 0; i < 6; i++) {
    servos[i].write(currentAngles[i]);
  }
  
  Serial.println("=== CONTROLE DE SERVOS ===");
  Serial.println("Digite 1 para Coreografia 1");
  Serial.println("Digite 2 para Coreografia 2");
  Serial.println("Digite 3 para Pedra, Papel e Tesoura");
  Serial.println("Ou use comandos normais:");
  Serial.println("[servo] [e]squerda, [d]ireita, [o]arar");
  Serial.println("S - status, R - reset");
}

void loop() {
  // Verifica comandos do usuário
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    
    if(cmd == '1') {
      startDance(1);    // Inicia dança tipo 1
    }
    else if(cmd == '2') {
      startDance(2);    // Inicia dança tipo 2
    }
    else if(cmd == '3'){
      startDance(3);    // Inicia dança tipo 3 (Pedra, Papel e Tesoura)
    }
    else if(cmd >= '1' && cmd <= '6') {
      danceMode = false;
      danceType = 0;    // Cancela qualquer dança
      int servoNum = cmd - '1';
      while(!Serial.available());
      char action = Serial.read();
      handleCommand(servoNum, action);
    }
    else if(cmd == 'S' || cmd == 's') {
      showStatus();
    }
    else if(cmd == 'R' || cmd == 'r') {
      resetServos();
    }
  }
  
  // Executa movimentos
  if(millis() - lastMoveTime >= moveInterval) {
    if(danceMode) {
      if(danceType == 1) {
        runcoreo1();
      } else if(danceType == 2) {
        runcoreo2();
      } else if(danceType == 3) {
        runcoreo3();  // Adicionada a chamada para coreografia 3
      }
    } else {
      moveServosContinuous();
    }
    lastMoveTime = millis();
  }
}

void startDance(int tipo) {
  danceMode = true;
  danceType = tipo;      // Armazena qual dança foi selecionada
  danceStep = 0;
  danceTimer = millis();
  
  if(tipo == 1) {
    Serial.println("Coreografia 1 iniciada! 🎵");
  } else if(tipo == 2) {
    Serial.println("Coreografia 2 iniciada! 💃");
  } else if(tipo == 3) {
    Serial.println("Pedra, Papel e Tesoura! ✊✋✌️");
    Serial.println("Aguardando comando: P (pedra), A (papel), T (tesoura)");
  }
  
  resetServos(); // Começa da posição inicial
}

// COREOGRAFIA 1
void runcoreo1() {
  if(millis() - danceTimer >= danceDelay) {
    danceStep++;
    danceTimer = millis();
    
    switch(danceStep) {
      case 1:
        movementDirections[1] = 1;
        movementDirections[4] = 1;
        Serial.println("Coreo1 - Passo 1: Servos 2 e 5 para esquerda");
        break;
      case 2:
        movementDirections[1] = 2;
        movementDirections[4] = 2;
        movementDirections[5] = 1;
        Serial.println("Coreo1 - Passo 2: Servos 2 e 5 para direita, Servo 6 para esquerda");
        break;
      case 3:
        movementDirections[5] = 2;
        Serial.println("Coreo1 - Passo 3: Servo 6 para direita");
        break;
      case 20:
        Serial.println("Coreografia 1 finalizada!");
        danceMode = false;
        danceType = 0;
        resetServos();
        break;
    }
  }
  
  moveServosContinuous();
}

// COREOGRAFIA 2
void runcoreo2() {
  if(millis() - danceTimer >= danceDelay) {
    danceStep++;
    danceTimer = millis();
    
    switch(danceStep) {
      case 1:
        Serial.println("Coreo2 - Passo 1: Servo 1 vai para esquerda");
        movementDirections[0] = 1; // Servo 1 esquerda
        break;
      case 2:
        Serial.println("Coreo2 - Passo 2: Servo 1 vai para direita");
        movementDirections[0] = 2; // Servo 1 direita
        break;
      case 3:
        Serial.println("Coreo2 - Passo 3: Servo 1 para, Servo 2 vai esquerda");
        movementDirections[0] = 0;
        movementDirections[1] = 1;
        break;
      case 4:
        Serial.println("Coreo2 - Passo 4: Servo 2 vai direita");
        movementDirections[1] = 2;
        break;
      case 5:
        Serial.println("Coreo2 - Passo 5: Servo 2 para, Servo 3 vai esquerda");
        movementDirections[1] = 0;
        movementDirections[2] = 1;
        break;
      case 6:
        Serial.println("Coreo2 - Passo 6: Servo 3 vai direita");
        movementDirections[2] = 2;
        break;
      case 7:
        Serial.println("Coreo2 - Passo 7: Servo 3 para, Servo 4 vai esquerda");
        movementDirections[2] = 0;
        movementDirections[3] = 1;
        break;
      case 8:
        Serial.println("Coreo2 - Passo 8: Servo 4 vai direita");
        movementDirections[3] = 2;
        break;
      case 9:
        Serial.println("Coreo2 - Passo 9: Servo 4 para, Servo 5 vai esquerda");
        movementDirections[3] = 0;
        movementDirections[4] = 1;
        break;
      case 10:
        Serial.println("Coreo2 - Passo 10: Servo 5 vai direita");
        movementDirections[4] = 2;
        break;
      case 11:
        Serial.println("Coreo2 - Passo 11: Servo 5 para, Servo 6 vai esquerda");
        movementDirections[4] = 0;
        movementDirections[5] = 1;
        break;
      case 12:
        Serial.println("Coreo2 - Passo 12: Servo 6 vai direita");
        movementDirections[5] = 2;
        break;
      case 13:
        Serial.println("Coreo2 - Passo 13: Servo 6 para, todos juntos para esquerda!");
        movementDirections[5] = 0;
        // Todos servos se movem juntos para esquerda
        for(int i = 0; i < 6; i++) {
          movementDirections[i] = 1;
        }
        break;
      case 14:
        Serial.println("Coreo2 - Passo 14: Todos para direita!");
        for(int i = 0; i < 6; i++) {
          movementDirections[i] = 2;
        }
        break;
      case 15:
        Serial.println("Coreo2 - Passo 15: Parar todos!");
        for(int i = 0; i < 6; i++) {
          movementDirections[i] = 0;
        }
        break;
      case 20:
        Serial.println("Coreografia 2 finalizada!");
        danceMode = false;
        danceType = 0;
        resetServos();
        break;
    }
  }
  
  moveServosContinuous();
}

// COREOGRAFIA 3 - Pedra, Papel e Tesoura
void runcoreo3() {
  if (Serial.available() > 0) {
    char escolha = Serial.read();
    
    if (escolha == 'P' || escolha == 'p') {
      fazerPedra();
      Serial.println("✊ PEDRA!");
    } 
    else if (escolha == 'A' || escolha == 'a') {
      fazerPapel();
      Serial.println("✋ PAPEL!");
    } 
    else if (escolha == 'T' || escolha == 't') {
      fazerTesoura();
      Serial.println("✌️ TESOURA!");
    }
    else {
      Serial.println("Comando inválido! Use P, A ou T");
      return;
    }
    
    // Aguarda um pouco e depois volta à posição inicial
    delay(3000);
    resetServos();
    danceMode = false;
    danceType = 0;
    
    Serial.println("Digite 3 para jogar novamente!");
  }
}

void fazerPedra() {
  // Pedra: todos os servos fechados (0°)
  for(int i = 0; i < 6; i++) {
    movementDirections[i] = 1; // Para o movimento
    currentAngles[i] = 0;
    servos[i].write(0);
  }
}

void fazerPapel() {
  // Papel: todos os servos abertos (180°)
  for(int i = 0; i < 6; i++) {
    movementDirections[i] = 1; // Para o movimento
    currentAngles[i] = 180;
    servos[i].write(180);
  }
}

void fazerTesoura() {
  // Tesoura: alguns abertos, alguns fechados
  movementDirections[1] = 1;
  movementDirections[3] = 1;
  }


void handleCommand(int servoNum, char action) {
  if(action == 'p') {
    movementDirections[servoNum] = 0;
    Serial.print("Servo "); Serial.print(servoNum + 1); Serial.println(" parado");
  }
  else if(action == 'e') {
    movementDirections[servoNum] = 1;
    Serial.print("Servo "); Serial.print(servoNum + 1); Serial.println(" esquerda");
  }
  else if(action == 'd') {
    movementDirections[servoNum] = 2;
    Serial.print("Servo "); Serial.print(servoNum + 1); Serial.println(" direita");
  }
}

void moveServosContinuous() {
  for(int i = 0; i < 6; i++) {
    if(movementDirections[i] != 0) {
      if(movementDirections[i] == 1 && currentAngles[i] > 0) {
        currentAngles[i] -= increment;
      }
      else if(movementDirections[i] == 2 && currentAngles[i] < 180) {
        currentAngles[i] += increment;
      }
      
      currentAngles[i] = constrain(currentAngles[i], 0, 180);
      servos[i].write(currentAngles[i]);
    }
  }
}

void showStatus() {
  Serial.println("Status:");
  for(int i = 0; i < 6; i++) {
    Serial.print("Servo "); Serial.print(i + 1); 
    Serial.print(": "); Serial.print(currentAngles[i]);
    Serial.print("° (");
    if(movementDirections[i] == 0) Serial.print("parado");
    else if(movementDirections[i] == 1) Serial.print("<-");
    else Serial.print("->");
    Serial.println(")");
  }
}

void resetServos() {
  for(int i = 0; i < 6; i++) {
    currentAngles[i] = 90;
    servos[i].write(90);
    movementDirections[i] = 0;
  }
}