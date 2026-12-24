#pragma once

// Times are in seconds. Named clip markers take priority over the default window.
namespace CombatTiming
{
    constexpr float ConnectAt(float marker, float duration, bool expansion)
    {
        return marker <= 0.01f || (expansion && marker >= duration)
            ? duration * 0.42f : marker;
    }

    constexpr float ComboConnect(float marker,float duration)
    {
        return marker<duration*0.62f ? duration*0.62f : marker;
    }

    constexpr bool RunningStrike(float elapsed, float displacementSq)
    {
        return elapsed >= 0.30f && displacementSq >= 2.0f * 2.0f;
    }

    constexpr float MovingConnect(float marker, float duration)
    {
        return marker < duration * 0.80f ? duration * 0.80f : marker;
    }

    constexpr bool RushTarget(float distanceSq, float forward, float height)
    {
        return distanceSq > 0.0001f && forward > 0.0f &&
               forward * forward >= 0.35f * 0.35f * distanceSq &&
               height >= -1.0f && height <= 1.0f;
    }

    constexpr float RushTime(float distance, float stop, float speed)
    {
        return distance <= stop || speed <= 0.f ? 0.f :
               (distance - stop) / speed > 0.65f ? 0.65f : (distance - stop) / speed;
    }

    constexpr float RecoveryDuration(float length)
    {
        return length > 0.01f ? length : 0.30f;
    }

    constexpr bool RecoveryExpired(float elapsed, float length)
    {
        return elapsed >= RecoveryDuration(length) + 0.20f;
    }

    constexpr float AirTimeout(float duration, float speed)
    {
        return duration > 0.0f && speed > 0.0f ? duration / speed + 0.20f : 0.75f;
    }

    constexpr bool AirHitActive(float elapsed,float playback,float duration,bool descent)
    {
        const float t=descent || duration<=0.15f ? elapsed : playback;
        return t>=0.05f && t<=(duration>0.15f ? duration*0.85f : 0.45f);
    }

    constexpr bool Landed(bool contact, float verticalSpeed, float elapsed)
    {
        return contact && verticalSpeed <= 0.0f && elapsed > 0.04f;
    }

    constexpr bool AirFinished(bool paused, float time, float duration, float speed, bool untilLanding = false)
    {
        return !untilLanding && ((paused && time > 0.08f) || time >= AirTimeout(duration, speed));
    }
}
