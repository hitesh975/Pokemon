#pragma once

#include <vector>

enum class TurnEventType {
    RAIN_STARTED,
    RAIN_ENDED,
    SUN_STARTED,
    SUN_ENDED,
    SANDSTORM_STARTED,
    SANDSTORM_ENDED,
    HAIL_STARTED,
    HAIL_ENDED
};

struct TurnEvents {
    std::vector<TurnEventType> weatherEvents;
};
