#pragma once

namespace AllyMelee
{
    constexpr float Reach = 1.65f;
    constexpr bool CanStrike(float distanceSq, float height, float turn)
    {
        return distanceSq <= Reach * Reach &&
               height >= -1.0f && height <= 1.0f && turn >= -0.40f && turn <= 0.40f;
    }
}
