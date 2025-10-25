#ifndef MGK_RANGE_HPP
#define MGK_RANGE_HPP

#include <ArduinoJson.hpp>
#include <cstdint>

class Range
{
public:
    uint8_t min;
    uint8_t max;
    
    constexpr Range(uint8_t mn = 0, uint8_t mx = 100)
        : min(mn), max(mx) {}
};

#define range_to_json(obj, range) do \
{ \
    obj["min"] = range.min; \
    obj["max"] = range.max; \
} while(0);

#define range_from_json(obj, range) do \
{ \
    if(obj.isNull()) return; \
    range.min = obj["min"].as<uint8_t>(); \
    range.max = obj["max"].as<uint8_t>(); \
    if(range.max < range.min) { \
        uint8_t temp = range.min; \
        range.min = range.max; \
        range.max = temp; \
    } \
} while(0);

#endif