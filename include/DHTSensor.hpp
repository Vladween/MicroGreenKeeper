#ifndef MGK_DHT_SENSOR_HPP
#define MGK_DHT_SENSOR_HPP

#include <DHT11.h>

class DHT11Sensor
{
public:
    struct Data
    {
        uint8_t temperature, humidity;

        constexpr Data(int temp = 0, int humd = 0)
            : temperature(temp), humidity(humd) {}
    };

    DHT11Sensor(uint8_t pin)
        : m_dht(pin),m_timer(0)
    {
        m_dht.setDelay(1);
    }

    const Data& data()
    {
        uint32_t diff = millis() - m_timer;
        if(diff >= 5000)
        {
            Serial.print("The time (to read) has come, ");
            int temp = 0, humd = 0;
            int s = m_dht.readTemperatureHumidity(temp, humd);
            if(s != 0)
                Serial.print("Reading failed with code " + String(s));
            else
                m_data = Data(temp, humd);

                m_timer = millis() - diff % 1000;
        }
        return m_data;
    }
private:
    DHT11 m_dht;
    Data m_data;
    uint32_t m_timer;
};

#endif