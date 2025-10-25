#ifndef MGK_OUTPUT_PIN_HPP
#define MGK_OUTPUT_PIN_HPP

#include <Arduino.h>
#include <cstdint>

class OutputPin
{
public:
    OutputPin(uint8_t pin)
        : m_pin(pin), m_state(false)
    {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, LOW);
    }

    uint8_t pin()
    {
        return m_pin;
    }

    void turnOn()
    {
        digitalWrite(pin(), HIGH);
        m_state = true;
    }
    void turnOff()
    {
        digitalWrite(pin(), LOW);
        m_state = false;
    }
    void turn(bool turn_on)
    {
        if(turn_on)
            turnOn();
        else
            turnOff();
    }
    bool isOn() const
    {
        return m_state;
    }
private:
    uint8_t m_pin;
    bool m_state;
};

#endif 