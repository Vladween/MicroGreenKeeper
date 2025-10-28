#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DHT11.h>
#include <ArduinoJson.hpp>

#include "MoistureSensor.hpp"
#include "DHTSensor.hpp"
#include "OutputPin.hpp"
#include "Range.hpp"
#include "Time.hpp"
#include "Pages.hpp"

#define LIGHT_PIN    0
#define DHT_PIN      3
#define MOISTURE_PIN 4
#define DEBUG_PIN    8

#define SSID "MicroGreenKeeper"
#define PASS "mgk12345"





OutputPin light(LIGHT_PIN);
OutputPin debug_led(DEBUG_PIN);
MoistureSensor moisture(MOISTURE_PIN);
DHT11Sensor dht(DHT_PIN);

Time real_time = { 0, 0, 0 };
Time light_on = { 8, 0, 0 };
Time light_off = { 22, 0, 0 };
uint8_t min_moisture = 45;
Range temperature_range = { 18, 22 };
Range humidity_range = { 60, 75 };


WebServer server(80);

ArduinoJson::JsonDocument dataJSON;
ArduinoJson::JsonDocument settingsJSON;
ArduinoJson::JsonDocument statusJSON;

String serializeData()
{
    Serial.print("Reading from sensor, ");
    const DHT11Sensor::Data& dht_data = dht.data();

    dataJSON["moisture"] = moisture.percent();
    dataJSON["temperature"] = dht_data.temperature;
    dataJSON["humidity"] = dht_data.humidity;
    dataJSON["light"] = light.isOn();
    time_to_json(dataJSON["real_time"], real_time);

    String json;
    Serial.print("Serializing JSON... ");
    serializeJson(dataJSON, json);

    return json;
}

String serializeSettings()
{
    time_to_json(settingsJSON["real_time"], real_time);
    time_to_json(settingsJSON["light_on"], light_on);
    time_to_json(settingsJSON["light_off"], light_off);
    settingsJSON["min_moisture"] = min_moisture;
    range_to_json(settingsJSON["temperature_range"], temperature_range);
    range_to_json(settingsJSON["humidity_range"], humidity_range);

    String json;
    serializeJson(settingsJSON, json);

    return json;
}

ArduinoJson::DeserializationError deserializeSettings(const String& data, String& result)
{
    ArduinoJson::DeserializationError error = deserializeJson(settingsJSON, data);
    if(error)
        return error;

    result = "SUCCESS: Updated ";
    bool need_comma = false;
            
    if(settingsJSON["real_time"].is<ArduinoJson::JsonObject>())
    {
        time_from_json(settingsJSON["real_time"], real_time);

        result += String(need_comma ? ", " : "") + "real_time";
        need_comma = true;
    }
    if(settingsJSON["light_on"].is<ArduinoJson::JsonObject>())
    {
        time_from_json(settingsJSON["light_on"], light_on);

        result += String(need_comma ? ", " : "") + "light_on";
        need_comma = true;
    }
    if(settingsJSON["light_off"].is<ArduinoJson::JsonObject>())
    {
        time_from_json(settingsJSON["light_off"], light_off);

        result += String(need_comma ? ", " : "") + "light_off";
        need_comma = true;
    }
    if(settingsJSON["min_moisture"].is<ArduinoJson::JsonInteger>())
    {
        min_moisture = settingsJSON["min_moisture"].as<uint8_t>();

        result += String(need_comma ? ", " : "") + "min_moisture";
        need_comma = true;
    }
    if(settingsJSON["temperature_range"].is<ArduinoJson::JsonObject>())
    {
        range_from_json(settingsJSON["temperature_range"], temperature_range);

        result += String(need_comma ? ", " : "") + "temperature_range";
        need_comma = true;
    }
    if(settingsJSON["humidity_range"].is<ArduinoJson::JsonObject>())
    {
        range_from_json(settingsJSON["humidity_range"], humidity_range);

        result += String(need_comma ? ", " : "") + "humidity_range";
        need_comma = true;
    }
    if(!need_comma)
    {
        result += "nothing";
    }

    return ArduinoJson::DeserializationError::Ok;
}

void handleData()
{
    Serial.print("Processing /api/data request: ");

    if(server.method() != HTTP_GET)
    {
        server.send(405, "text/plain", "ERROR: Method not allowed!");
        Serial.println("ERROR: Method not allowed!");
        return;
    }
    Serial.print("All good here, ");

    server.send(200, "application/json", serializeData());
    Serial.println("SUCCESS");
}
void handleSettings()
{
    Serial.print("Processing /api/settings request: ");

    switch(server.method())
    {
    case HTTP_GET:
        {
            server.send(200, "application/json", serializeSettings());
            Serial.println("SUCCESS");
        }
        break;
    case HTTP_POST:
        {
            String data = server.arg("plain"), result;

            ArduinoJson::DeserializationError error = deserializeSettings(data, result);
            if(error)
            {
                static constexpr const char err[] = "ERROR: Failed parsing received JSON!";
                server.send(400, "text/plain", err);
                Serial.println(err);
                return;
            }
  
            server.send(200, "text/plain", result);
            Serial.println(result);
        }
        break;
    default:
        {
            Serial.println("ERROR: Method not allowed!");
            server.send(405, "text/plain", "ERROR: Method not allowed!");
        }
    }
}

void handleStatus()
{
    Serial.print("Processing /api/status request: ");
 
    if(server.method() != HTTP_GET)
    {
        Serial.println("ERROR: Method not allowed!");
        server.send(405, "text/plain", "ERROR: Method not allowed!");
        return;
    }

    ArduinoJson::JsonDocument doc;

    const DHT11Sensor::Data& dht_data = dht.data();

    doc["moisture"] = moisture.data();
    doc["temperature"] = dht_data.temperature;
    doc["humidity"] = dht_data.humidity;
    doc["light"] = light.isOn();
    time_to_json(doc["real_time"], real_time);
    time_to_json(doc["light_on"], light_on);
    time_to_json( doc["light_off"], light_off);
    doc["min_moisture"] = (int)min_moisture;
    range_to_json(doc["temperature_range"], temperature_range);
    range_to_json(doc["humidity_range"], humidity_range);

    String json;
    serializeJson(doc, json);

    server.send(200, "application/json", json);
    Serial.println("SUCCESS");
}
void handleRoot()
{
    Serial.println("Processing / request: SUCCESS");

    server.send(200, "text/html", ControlPanel);
}

void blink()
{
    for(uint8_t i=0; i<3; i++)
    {
        debug_led.turnOff();
        delay(500);
        debug_led.turnOn();
        delay(500);
    }
}

void updateTime()
{
    static uint32_t timer = millis();

    uint32_t diff = millis() - timer;
    if(diff >= 1000)
    {
        for(uint8_t i=0; i<diff/1000; ++i)
            real_time.tick();
        
        bool in_range = real_time.in_range(light_on, light_off);
        if(in_range && !light.isOn())
        {
            Serial.println("Turned on the lights");
            light.turnOn();
        }
        else if(!in_range && light.isOn())
        {
            Serial.println("Turned off the lights");
            light.turnOff();
        }
        timer = millis() - diff % 1000;
    }
}

void setup()
{
    Serial.begin(115200);

    blink();
	Serial.println("Starting...");

	Serial.print("Starting SSID \"" SSID "\"");   
    WiFi.mode(WIFI_AP);
	WiFi.setTxPower(WIFI_POWER_8_5dBm);
	WiFi.softAP(SSID, PASS);

	Serial.println("\nHosting at IP: " + WiFi.softAPIP().toString());

    server.on("/", handleRoot);
    server.on("/api/data", handleData);
    server.on("/api/status", handleStatus);    
    server.on("/api/settings", handleSettings);

	server.begin();
	Serial.println("Started");
}

void loop()
{
    updateTime();
    server.handleClient();
    delay(50);
}