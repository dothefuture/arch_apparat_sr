unsigned long timeA = 0, timeB = 0;
int raw = 0;
bool alarm = false;
void setup()
{
    pinMode(2, INPUT);
    pinMode(8, OUTPUT);
    Serial.begin(115200);
    Serial.println("time_ms,raw_a,voltage_a,alarm_b,sensor_a_ok");
}
void loop()
{
    unsigned long now = millis();
    if (now - timeB >= 50)
    {
        timeB += 50;
        alarm = digitalRead(2) == HIGH;
        if (alarm)
            tone(8, 1000);
        else
            noTone(8);
    }
    if (now - timeA >= 500)
    {
        timeA += 500;
        raw = analogRead(A0);
        bool ok = raw > 0 && raw < 1023;
        Serial.print(now);
        Serial.print(",");
        Serial.print(raw);
        Serial.print(",");
        Serial.print(raw * 5.0 / 1023, 3);
        Serial.print(",");
        Serial.print(alarm ? 1 : 0);
        Serial.print(",");
        Serial.println(ok ? 1 : 0);
    }
}