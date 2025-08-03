#include <WiFi.h>        
#include <WebServer.h>   
#include <ESP32Servo.h> 
int i = 1;  

const char* ssid = "sora"; 
const char* password = "11111111"; 

#define SERVO_PIN 4  
#define PUMP_PIN 2  
#define sound 13

Servo myservo;          
WebServer server(80);  

void setup() {
  Serial.begin(115200);    
  Serial.println("\n--- ESP32 Web Server Setup ---");
  pinMode(sound,OUTPUT);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) { 
    delay(500);         
    Serial.print(".");   
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected successfully!"); 
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nFailed to connect to WiFi. Please check SSID/Password.");
    Serial.println("Restarting ESP32 in 5 seconds...");
    delay(5000);
    ESP.restart(); 
  }

  myservo.attach(SERVO_PIN); 
  pinMode(PUMP_PIN, OUTPUT); 
  digitalWrite(sound, LOW);
  digitalWrite(PUMP_PIN, LOW); 
  Serial.println("Pump initialized to OFF.");


  server.on("/pump", []() { 
    Serial.println("Received /pump request.");
    if (server.hasArg("state")) { 
      String state = server.arg("state");
      state.toLowerCase(); 
      if (state == "true") {
          digitalWrite(PUMP_PIN,LOW);
          delay(1000);
          i = 0;
        digitalWrite(sound,LOW);
          delay(1500);
        digitalWrite(sound,HIGH);
          delay(1000);
          digitalWrite(sound,LOW);
          delay(200);
          digitalWrite(sound,HIGH);
          delay(500);
          digitalWrite(sound,LOW);
          delay(200);
          digitalWrite(sound,HIGH);
          delay(500);
          digitalWrite(sound,LOW);
        do{       
       
          digitalWrite(PUMP_PIN, HIGH);
          myservo.write(0);
          delay(800); 
          myservo.write(105); 
          delay(800); 
          myservo.write(0); 
          delay(800); 
          myservo.write(105); 
          delay(800);
          myservo.write(0); 
          delay(800); 
          myservo.write(105); 
          delay(800);
          myservo.write(0); 
          delay(800); 

          
          
          i++;
        }while(i < 3);
          digitalWrite(PUMP_PIN,LOW);
          delay(1000);
          digitalWrite(sound,HIGH);
          delay(1000);
          digitalWrite(sound,LOW);
          delay(200);
          digitalWrite(sound,HIGH);
          delay(500);
          digitalWrite(sound,LOW);
          delay(200);
          digitalWrite(sound,HIGH);
          delay(500);
          digitalWrite(sound,LOW);
        server.send(200, "text/plain", "Pump ON");
        myservo.write(0); 
        Serial.println("Pump turned ON.");
      } else if (state == "false") {
        digitalWrite(PUMP_PIN, LOW); 
        server.send(200, "text/plain", "Pump OFF"); 
        Serial.println("Pump turned OFF.");
      } 
      // else {
      //   // ถ้าค่า "state" ไม่ใช่ "true" หรือ "false"
      //   server.send(400, "text/plain", "Invalid state value (must be true or false)"); // ส่งการตอบกลับ HTTP 400 (Bad Request)
      //   Serial.println("Invalid state value received for pump.");
      // }
    } else {
      // ถ้าไม่มีพารามิเตอร์ "state" ใน URL
      server.send(400, "text/plain", "Missing 'state' parameter"); 
      Serial.println("Missing 'state' parameter for pump.");
    }
  });

  
  server.on("/servo/angle", []() { 
    Serial.println("Received /servo/angle request.");
    if (server.hasArg("val")) { 
      int angle = server.arg("val").toInt(); 
      angle = constrain(angle, 0, 180); 
      myservo.write(angle); 
      server.send(200, "text/plain", "Servo moved to " + String(angle)); 
      Serial.println("Servo moved to " + String(angle) + " degrees.");
    } else {
      server.send(400, "text/plain", "Missing 'val' parameter"); 
      Serial.println("Missing 'val' parameter for servo.");
    }
  });

  server.on("/", []() {
    Serial.println("Received / request.");
    String html = "<h1>ESP32 Control Panel</h1>";
    html += "<p>Use /pump?state=true or /pump?state=false to control the pump.</p>";
    html += "<p>Use /servo/angle?val=0-180 to control the servo.</p>";
    html += "<p>Current IP: " + WiFi.localIP().toString() + "</p>";
    server.send(200, "text/html", html);
  });

  server.onNotFound([]() {
    Serial.println("Received unknown request: " + server.uri());
    server.send(404, "text/plain", "Not Found");
  });

  server.begin();
  Serial.println("Web server started.");
}

void loop() {
  server.handleClient();
}
