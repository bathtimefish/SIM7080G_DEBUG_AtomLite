#include "M5Atom.h"

// SIM7080モジュール用のシリアル通信設定
HardwareSerial sim7080Serial(2);

// Grove接続のピン設定 (ATOM LiteのGroveポート)
// ATOM Lite Grove: GND(黒), 5V(赤), SDA/GPIO26(白), SCL/GPIO32(黄)
#define SIM7080_TX_PIN 32  // ATOM LiteのRX <- SIM7080のTX (白線)
#define SIM7080_RX_PIN 26  // ATOM LiteのTX -> SIM7080のRX (黄線)

void setup() {
  // ATOM Lite初期化
  M5.begin(true, false, true);
  
  // シリアル通信初期化
  Serial.begin(115200);
  sim7080Serial.begin(115200, SERIAL_8N1, SIM7080_TX_PIN, SIM7080_RX_PIN);
  
  delay(3000); // SIM7080の起動待機時間を延長
  
  // 通信テスト
  Serial.println("=== SIM7080 Communication Test ===");
  
  // 基本的なATコマンドテスト
  for (int i = 0; i < 3; i++) {
    Serial.println("Testing AT command... attempt " + String(i + 1));
    sim7080Serial.println("AT");
    delay(1000);
    
    if (sim7080Serial.available()) {
      String response = sim7080Serial.readString();
      Serial.println("Response: " + response);
      break;
    } else {
      Serial.println("No response");
      if (i == 2) {
        Serial.println("ERROR: No communication with SIM7080!");
        Serial.println("Check wiring:");
        Serial.println("- ATOM GPIO26 (白) -> SIM7080 TX");
        Serial.println("- ATOM GPIO32 (黄) -> SIM7080 RX");
        Serial.println("- GND (黒) -> GND");
        Serial.println("- 5V (赤) -> VCC");
      }
    }
  }
  
  Serial.println("=== SIM7080 AT Command Tester ===");
  Serial.println("Available commands:");
  Serial.println("1: Basic Info (ATI, AT+CGMR, AT+GSN)");
  Serial.println("2: Network Settings (AT&V, AT+COPS?, AT+CBANDCFG?)");
  Serial.println("3: Signal Quality (AT+CSQ, AT+CPSI?)");
  Serial.println("4: Registration Status (AT+CEREG?, AT+CREG?, AT+CGREG?)");
  Serial.println("5: APN Settings (AT+CGDCONT?, AT+CNACT?)");
  Serial.println("6: Factory Reset (AT&F, AT&W)");
  Serial.println("7: Custom AT Command");
  Serial.println("8: Full Diagnostic");
  Serial.println("9: Communication Debug");
  Serial.println("0: Data Connection Test (Activation + IP)");
  Serial.println("Enter number (0-9) or type AT command directly:");
  Serial.println();
}

void loop() {
  // シリアルモニタからの入力をチェック
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    
    if (input == "1") {
      basicInfo();
    } else if (input == "2") {
      networkSettings();
    } else if (input == "3") {
      signalQuality();
    } else if (input == "4") {
      registrationStatus();
    } else if (input == "5") {
      apnSettings();
    } else if (input == "6") {
      factoryReset();
    } else if (input == "7") {
      customCommand();
    } else if (input == "8") {
      fullDiagnostic();
    } else if (input == "9") {
      communicationDebug();
    } else if (input == "0") {
      dataConnectionTest();
    } else if (input.startsWith("AT")) {
      // 直接ATコマンドを送信
      sendATCommand(input);
    } else {
      Serial.println("Invalid input. Enter 0-9 or AT command.");
    }
    Serial.println();
  }
  
  // SIM7080からの非同期応答を表示
  if (sim7080Serial.available()) {
    String response = sim7080Serial.readString();
    Serial.print("[SIM7080]: ");
    Serial.print(response);
    if (!response.endsWith("\n")) Serial.println();
  }
  
  delay(100);
}

void basicInfo() {
  Serial.println("=== Basic Information ===");
  sendATCommand("ATI");
  delay(1000);
  sendATCommand("AT+CGMR");
  delay(1000);
  sendATCommand("AT+GSN");
  delay(1000);
  sendATCommand("AT+CPIN?");
  delay(1000);
}

void networkSettings() {
  Serial.println("=== Network Settings ===");
  sendATCommand("AT&V");
  delay(2000);
  sendATCommand("AT+COPS?");
  delay(1000);
  sendATCommand("AT+CBANDCFG?");
  delay(1000);
  sendATCommand("AT+CMNB?");
  delay(1000);
}

void signalQuality() {
  Serial.println("=== Signal Quality ===");
  sendATCommand("AT+CSQ");
  delay(1000);
  sendATCommand("AT+CPSI?");
  delay(1000);
}

void registrationStatus() {
  Serial.println("=== Registration Status ===");
  sendATCommand("AT+CEREG?");
  delay(1000);
  sendATCommand("AT+CREG?");
  delay(1000);
  sendATCommand("AT+CGREG?");
  delay(1000);
}

void apnSettings() {
  Serial.println("=== APN Settings ===");
  sendATCommand("AT+CGDCONT?");
  delay(1000);
  sendATCommand("AT+CNACT?");
  delay(1000);
  sendATCommand("AT+CGNAPN");
  delay(1000);
}

void factoryReset() {
  Serial.println("=== Factory Reset ===");
  Serial.println("WARNING: This will reset all settings!");
  Serial.println("Type 'YES' to confirm or any other key to cancel:");
  
  while (!Serial.available()) {
    delay(100);
  }
  
  String confirm = Serial.readStringUntil('\n');
  confirm.trim();
  
  if (confirm == "YES") {
    Serial.println("Performing factory reset...");
    sendATCommand("AT&F");
    delay(2000);
    sendATCommand("AT&W");
    delay(2000);
    Serial.println("Factory reset completed. Please restart the module.");
  } else {
    Serial.println("Factory reset cancelled.");
  }
}

void customCommand() {
  Serial.println("=== Custom AT Command ===");
  Serial.println("Enter your AT command:");
  
  while (!Serial.available()) {
    delay(100);
  }
  
  String command = Serial.readStringUntil('\n');
  command.trim();
  
  if (command.length() > 0) {
    sendATCommand(command);
  }
}

void fullDiagnostic() {
  Serial.println("=== Full Diagnostic Report ===");
  Serial.println("This may take a few minutes...");
  Serial.println();
  
  basicInfo();
  delay(2000);
  
  networkSettings();
  delay(2000);
  
  signalQuality();
  delay(2000);
  
  registrationStatus();
  delay(2000);
  
  apnSettings();
  delay(2000);
  
  Serial.println("=== Additional Diagnostics ===");
  sendATCommand("AT+CFUN?");
  delay(1000);
  sendATCommand("AT+CLTS?");
  delay(1000);
  sendATCommand("AT+CTZU?");
  delay(1000);
  
  // ネットワーク検索（時間がかかる）
  Serial.println("Scanning available networks (this may take 2-3 minutes)...");
  sendATCommand("AT+COPS=?");
  delay(180000); // 3分待機
  
  Serial.println("=== Diagnostic Complete ===");
}

void communicationDebug() {
  Serial.println("=== Communication Debug ===");
  
  // 異なるボーレートでテスト
  int baudRates[] = {9600, 115200, 57600, 38400, 19200};
  int numRates = sizeof(baudRates) / sizeof(baudRates[0]);
  
  for (int i = 0; i < numRates; i++) {
    Serial.println("Testing baud rate: " + String(baudRates[i]));
    sim7080Serial.end();
    sim7080Serial.begin(baudRates[i], SERIAL_8N1, SIM7080_TX_PIN, SIM7080_RX_PIN);
    delay(500);
    
    // ATコマンドを送信
    sim7080Serial.println("AT");
    delay(1000);
    
    if (sim7080Serial.available()) {
      String response = sim7080Serial.readString();
      Serial.println("SUCCESS at " + String(baudRates[i]) + " bps: " + response);
      return; // 成功したら終了
    } else {
      Serial.println("No response at " + String(baudRates[i]) + " bps");
    }
  }
  
  // 元のボーレートに戻す
  sim7080Serial.end();
  sim7080Serial.begin(115200, SERIAL_8N1, SIM7080_TX_PIN, SIM7080_RX_PIN);
  
  Serial.println("=== Pin Test ===");
  Serial.println("Testing pin connectivity...");
  
  // ピンの状態確認
  pinMode(SIM7080_RX_PIN, OUTPUT);
  digitalWrite(SIM7080_RX_PIN, HIGH);
  delay(100);
  digitalWrite(SIM7080_RX_PIN, LOW);
  delay(100);
  
  Serial.println("Pin test completed. Check SIM7080 module power and connections.");
}

void dataConnectionTest() {
  Serial.println("=== Data Connection Test ===");
  
  // 現在の接続状態を確認
  Serial.println("Checking current connection status...");
  sendATCommand("AT+CEREG?");
  delay(1000);
  sendATCommand("AT+CPSI?");
  delay(1000);
  sendATCommand("AT+CSQ");
  delay(1000);
  
  // 現在のPDPコンテキスト状態を確認
  Serial.println("Checking current PDP context status...");
  sendATCommand("AT+CNACT?");
  delay(1000);
  
  // 既に接続されているかチェック
  String currentStatus = checkConnectionStatus();
  if (currentStatus != "0.0.0.0" && currentStatus != "") {
    Serial.println("Already connected! IP: " + currentStatus);
    return;
  }
  
  // データ接続のアクティベーション（最大10回試行）
  Serial.println("Starting data connection activation...");
  bool connected = false;
  
  for (int attempt = 1; attempt <= 10; attempt++) {
    Serial.println("Activation attempt " + String(attempt) + "/10");
    
    // まず現在の接続を切断
    Serial.println("Deactivating current connection...");
    sendATCommand("AT+CNACT=0,0");
    delay(2000);
    
    // アクティベーション実行
    Serial.println("Activating data connection...");
    sendATCommand("AT+CNACT=0,1");
    delay(5000); // アクティベーション完了を待機
    
    // 結果確認
    String ipAddress = checkConnectionStatus();
    Serial.println("IP check result: " + ipAddress);
    
    if (ipAddress != "0.0.0.0" && ipAddress != "") {
      Serial.println("SUCCESS! Data connection established!");
      Serial.println("Assigned IP Address: " + ipAddress);
      connected = true;
      break;
    } else {
      Serial.println("Attempt " + String(attempt) + " failed. IP still 0.0.0.0");
      
      // 失敗時は無線機能を一度リセット（5回目と8回目）
      if (attempt == 5 || attempt == 8) {
        Serial.println("Performing radio reset...");
        sendATCommand("AT+CFUN=0");
        delay(3000);
        sendATCommand("AT+CFUN=1");
        delay(10000); // ネットワーク再登録待機
        
        // ネットワーク登録確認
        sendATCommand("AT+CEREG?");
        delay(1000);
        sendATCommand("AT+CPSI?");
        delay(1000);
      }
      
      delay(2000); // 次の試行前に少し待機
    }
  }
  
  if (!connected) {
    Serial.println("FAILED: Could not establish data connection after 10 attempts");
    Serial.println("Troubleshooting suggestions:");
    Serial.println("1. Check signal strength (AT+CSQ)");
    Serial.println("2. Verify APN settings (AT+CGDCONT?)");
    Serial.println("3. Check SIM card status");
    Serial.println("4. Try different location for better signal");
  } else {
    // 接続成功時の追加テスト
    Serial.println("=== Connection Success! Running additional tests ===");
    
    // 接続の安定性テスト
    delay(5000);
    String ipCheck = checkConnectionStatus();
    if (ipCheck != "0.0.0.0" && ipCheck != "") {
      Serial.println("Connection stable after 5 seconds: " + ipCheck);
    } else {
      Serial.println("WARNING: Connection lost after 5 seconds!");
    }
    
    // 追加の接続情報
    sendATCommand("AT+CGCONTRDP");
    delay(1000);
  }
}

String checkConnectionStatus() {
  // PDPコンテキストの状態を確認してIPアドレスを返す
  sim7080Serial.println("AT+CNACT?");
  delay(2000);
  
  String response = "";
  unsigned long startTime = millis();
  
  while (millis() - startTime < 3000) {
    if (sim7080Serial.available()) {
      char c = sim7080Serial.read();
      response += c;
      
      if (response.indexOf("OK") != -1) {
        break;
      }
    }
    delay(10);
  }
  
  // IPアドレスを抽出
  int startPos = response.indexOf("+CNACT: 0,1,\"");
  if (startPos != -1) {
    startPos += 14; // "+CNACT: 0,1,\"" の長さ
    int endPos = response.indexOf("\"", startPos);
    if (endPos != -1) {
      String ipAddress = response.substring(startPos, endPos);
      return ipAddress;
    }
  }
  
  return "0.0.0.0"; // 接続されていない場合
}

void sendATCommand(String command) {
  // コマンドをSIM7080に送信
  sim7080Serial.println(command);
  
  // 送信したコマンドを表示
  Serial.println("[SEND]: " + command);
  
  // レスポンスを待機して表示
  unsigned long startTime = millis();
  String response = "";
  
  while (millis() - startTime < 5000) { // 5秒タイムアウト
    if (sim7080Serial.available()) {
      char c = sim7080Serial.read();
      response += c;
      
      // OK または ERROR で終了判定
      if (response.indexOf("OK") != -1 || response.indexOf("ERROR") != -1) {
        break;
      }
    }
    delay(10);
  }
  
  if (response.length() > 0) {
    Serial.println("[RECV]: " + response);
  } else {
    Serial.println("[RECV]: No response (timeout)");
  }
}

// ボタン押下でクイック診断
void buttonPressed() {
  Serial.println("Quick diagnostic triggered by button...");
  signalQuality();
  delay(1000);
  registrationStatus();
}

// M5Atomのボタン処理
void checkButton() {
  M5.update();
  if (M5.Btn.wasPressed()) {
    buttonPressed();
  }
}