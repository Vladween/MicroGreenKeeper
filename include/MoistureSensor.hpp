#ifndef MGK_MOISTURE_SENSOR_HPP
#define MGK_MOISTURE_SENSOR_HPP

#include <Arduino.h>
#include <cstdint>

class MoistureSensor
{
public:
    MoistureSensor(uint8_t pin)
        : m_pin(pin)
    {
        pinMode(m_pin, INPUT);
    }
    
    uint8_t pin() const
    {
        return m_pin;
    }
    uint16_t data() const
    {
        return analogRead(m_pin);
    }
    uint8_t percent() const
    {
        return map(data(), 4095, 1200, 0, 100);
    }
private:
    uint8_t m_pin;
};

#endif