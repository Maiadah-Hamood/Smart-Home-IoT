
// Blynk ID , Template Name , Auth Token
#define BLYNK_TEMPLATE_ID "TMPL2w_NAePC9"
#define BLYNK_TEMPLATE_NAME "SmartHomeSys"
#define BLYNK_AUTH_TOKEN "NrvR751CFMNBCadIrdfXtZN5VthQ0-nO"

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// WiFi credentials
char ssid[] = "Wokwi-GUEST";
char pass[] = "";
// connect telegram
#define BOT_TOKEN "8855372607:AAFfvpMN7hxI0AHBtFsAf8lGB5xA3m7poEs"
#define CHAT_ID "284146772"

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

#define DHTTYPE DHT22
#define DHT_PIN 32
DHT dht(DHT_PIN, DHTTYPE);

float temp = 0;
float humidity = 0;

// --------------------------
// Blynk Virtual Pins
// --------------------------
#define VP_PIR V0
#define VP_Gas V1
#define VP_Light V2
#define VP_Led V3
#define VP_Buzzer V4
#define VP_fan V5
#define VP_Temp V6
#define VP_Hum V7
#define BLYNK_Buzzer V4

// Pins
#define PIR_PIN 23
#define MQ2_PIN 34  // analog pin Gas

#define BUZZER_PIN 21
#define FAN_PIN 19

int Rpin = 5;
int Gpin = 4;
int Bpin = 2;

bool GasAlarmSent = false;
bool MotionAlarmSent = false;
bool TempAlarmSent = false;


bool GasAlarm = false;
bool MotionAlarm = false;
bool TempAlarm = false;

bool BuzzerStopped = false;

BlynkTimer timer;

// لما تضغطي الزر في التطبيق
BLYNK_WRITE(BLYNK_Buzzer)
{
  int buttonState = param.asInt();   // قراءة قيمة الزر (0 أو 1)
  if(buttonState == 1){
  //tone(BUZZER_PIN,5000);
  digitalWrite(BUZZER_PIN, HIGH);
}
else{
// noTone(BUZZER_PIN);
  digitalWrite(BUZZER_PIN, LOW);
}
}

void setup() {
Serial.begin(115200);
Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
// DHT11
dht.begin();


Serial.println("Hello, ESP32!");
// Sensor Pins
pinMode(PIR_PIN, INPUT);
pinMode(MQ2_PIN, INPUT);
// Output Pins
pinMode(BUZZER_PIN, OUTPUT);
pinMode(FAN_PIN, OUTPUT);
// RGB Led
pinMode(Rpin, OUTPUT);
pinMode(Gpin, OUTPUT);
pinMode(Bpin, OUTPUT);

  // WiFi.begin(ssid, pass);
  // while (WiFi.status() != WL_CONNECTED) {
     Serial.println("Connect Telegram");
  //   bot.sendMessage(CHAT_ID, "تم تشغيل ESP32 بنجاح!", "");
  //   delay(500);
  // }
  client.setInsecure();
  
  timer.setInterval(500L, ReadSensors);
}  // end setup

void loop()
{
    Blynk.run();
    timer.run();
}
void ReadSensors()
{
    CheckTelegram();

    CheckMotion();
    CheckGas();
    CheckTemperature();

    if(!BuzzerStopped)
    {
        if(MotionAlarm || GasAlarm || TempAlarm)
        {
            tone(BUZZER_PIN,5000);
            RGBColor(255,0,0);
        }
        else
        {
           
            RGBColor(0,0,0);
             noTone(BUZZER_PIN);
        }
    }

    if(!MotionAlarm && !GasAlarm && !TempAlarm)
{
    BuzzerStopped = false;
}
}


void CheckMotion()
{
    int PIRVlue = digitalRead(PIR_PIN);

    Serial.print("PIR Montion = ");
    Serial.println(PIRVlue);

    

    if(PIRVlue == 1)
    {
      Blynk.virtualWrite(V0, "Motion detection");
        MotionAlarm = true;

       if(!MotionAlarmSent)
{
    BuzzerStopped = false;   // السماح للجرس بالعمل مرة أخرى

    bot.sendMessage(CHAT_ID,"🚨 تم اكتشاف حركة!","");
    bot.sendMessage(CHAT_ID,"هل تريد إطفاء الجرس؟ اكتب: نعم","");

    MotionAlarmSent = true;
}
    }
    else
    {
            Blynk.virtualWrite(V0, "NOT Motion detection");

        MotionAlarm = false;
        MotionAlarmSent = false;
    }
}

void CheckGas()
{
    int Gasvalue = analogRead(MQ2_PIN);

    Serial.print("Gasvalue = ");
    Serial.println(Gasvalue);

    Blynk.virtualWrite(V1,Gasvalue);

    if(Gasvalue > 4000)
    {
        GasAlarm = true;

       if(!GasAlarmSent)
{
    BuzzerStopped = false;

    bot.sendMessage(CHAT_ID,"🔥 تحذير! تم اكتشاف دخان أو غاز.","");
    bot.sendMessage(CHAT_ID,"هل تريد إطفاء الجرس؟ اكتب: نعم","");

    GasAlarmSent = true;
}
    }
    else
    {
        GasAlarm = false;
        GasAlarmSent = false;
    }
}

void CheckTemperature()
{
    temp = dht.readTemperature();
    humidity = dht.readHumidity();

    Serial.print("Temperature = ");
    Serial.println(temp);

    Serial.print("Humidity = ");
    Serial.println(humidity);

    Blynk.virtualWrite(V6,temp);
    Blynk.virtualWrite(V7,humidity);

    if(temp > 35)
    {
        TempAlarm = true;

        digitalWrite(FAN_PIN,HIGH);

       if(!TempAlarmSent)
{
    BuzzerStopped = false;

    bot.sendMessage(CHAT_ID,
    "⚠️ درجة الحرارة مرتفعة: " + String(temp),"");
    bot.sendMessage(CHAT_ID,"هل تريد إطفاء الجرس؟ اكتب: نعم","");

    TempAlarmSent = true;

}
    }
    else
    {
        TempAlarm = false;
        TempAlarmSent = false;
        digitalWrite(FAN_PIN,LOW);
    }
}
void CheckTelegram()
{
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);

    while (numNewMessages)
    {
        for (int i = 0; i < numNewMessages; i++)
        {
            String text = bot.messages[i].text;
            String chat_id = bot.messages[i].chat_id;

            if (chat_id != CHAT_ID)
                continue;

            text.trim();

            if (text == "نعم" || text == "yes" || text == "Yes")
            {
                noTone(BUZZER_PIN);
                BuzzerStopped = true;

                bot.sendMessage(CHAT_ID,
                "✅ تم إيقاف الجرس.","");
            }
        }

        numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    }
}


void RGBColor(int R , int G , int B)
{
    analogWrite(Rpin,R);
    analogWrite(Gpin,G);
    analogWrite(Bpin,B);
}

