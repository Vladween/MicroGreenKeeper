#ifndef MGK_TIME_HPP
#define MGK_TIME_HPP

#include <ArduinoJson.hpp>
#include <cstdint>

template<typename T, T min, T max>
constexpr T clamp(T value)
{
    return max < value ? max : min > value ? min : value;
}

class Time
{
public:
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;

    constexpr Time(uint8_t h, uint8_t m, uint8_t s)
        : hours(h), minutes(m), seconds(s) {}

    Time& operator++()
    {
        if(++seconds >= 60)
        {
            seconds = 0;
            if(++minutes >= 60)
            {
                minutes = 0;
                if(++hours >= 24)
                    hours = 0;
            }
        }
        return *this;
    }

    bool in_range(const Time& left, const Time& right) const
    {
        if(!(hours >= left.hours && hours <= right.hours))
            return false;
    }

    void tick()
    {
        if(++seconds >= 60)
        {
            seconds = 0;
            if(++minutes >= 60)
            {
                minutes = 0;
                if(++hours >= 24)
                    hours = 0;
            }
        }
    }

    int operator!=(Time b) const 
    {
        if (hours != b.hours) {
            return (hours < b.hours) ? -1 : 1;
        }
        if (minutes != b.minutes) {
            return (minutes < b.minutes) ? -1 : 1;
        }
        if (seconds != b.seconds) {
            return (seconds < b.seconds) ? -1 : 1;
        }
        return 0;
    }

    bool in_range(const Time& left, const Time& right)
    {
        if ((left != right) < 0)
        {
            return !in_range(right, left);
        }
        
        return (*this != left) >= 0 || (*this != right) <= 0;
    }
};

#define time_to_json(obj, time) do \
{ \
    obj["hours"] = time.hours; \
    obj["minutes"] = time.minutes; \
    obj["seconds"] = time.seconds; \
} while(0);

#define time_from_json(obj, time) do \
{ \
    if(obj.isNull()) return; \
    time.hours = clamp<uint8_t, 0, 23>(obj["hours"].as<uint8_t>()); \
    time.minutes = clamp<uint8_t, 0, 59>(obj["minutes"].as<uint8_t>()); \
    time.seconds = clamp<uint8_t, 0, 59>(obj["seconds"].as<uint8_t>()); \
} while(0);

#endif