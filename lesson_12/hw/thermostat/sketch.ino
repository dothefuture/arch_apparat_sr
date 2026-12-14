const int N = 8;
int buffer[N] = {}, idx = 0, used = 0;
long sum = 0;
bool heater = false;
unsigned long last = 0;
void setup()
{
    pinMode(9, OUTPUT);
    pinMode(8, OUTPUT);
    Serial.begin(115200);
    Serial.println("time_ms,raw,voltage,temp_c,heater,sensor_ok");
}
void loop()
{
    unsigned long now = millis();
    if (now - last < 250)
        return;
    last += 250;
    int raw = analogRead(A0);
    bool ok = raw > 0 && raw < 1023;
    if (!ok)
    {
        sum = 0;
        idx = 0;
        used = 0;
        heater = false;
    }
    else
    {
        if (used == N)
            sum -= buffer[idx];
        else
            used++;
        buffer[idx] = raw;
        sum += raw;
        idx = (idx + 1) % N;
    }
    float voltage = ok ? sum * 5.0 / (used * 1023.0) : 0;
    float temp = (voltage - 1) * 100 / 3;
    if (ok)
    {
        if (temp < 40)
            heater = true;
        else if (temp > 45)
            heater = false;
    }
    digitalWrite(9, heater ? HIGH : LOW);
    if (heater)
        tone(8, 1000);
    else
        noTone(8);
    Serial.print(now);
    Serial.print(",");
    Serial.print(raw);
    Serial.print(",");
    if (ok)
        Serial.print(voltage, 3);
    Serial.print(",");
    if (ok)
        Serial.print(temp, 2);
    Serial.print(",");
    Serial.print(heater ? 1 : 0);
    Serial.print(",");
    Serial.println(ok ? 1 : 0);
}