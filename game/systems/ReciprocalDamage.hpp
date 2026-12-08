#pragma once
// City of the Eye — Reciprocal Damage System
// Built for the Fight-Game / game-engine-docs ECS

#include <cstdint>

namespace city_of_the_eye {

struct IntegrityPools {
    float player = 1.0f;   // 0..1
    float host   = 1.0f;   // 0..1  (Eye integrity)
};

// Damage is never symmetrical.
// Applying damage to one pool can (and usually does) affect the other
// according to current algebraic embedding state and active conduits.
struct ReciprocalEvent {
    float player_delta = 0.0f;
    float host_delta   = 0.0f;
    bool  permanent_scar = false;   // locks a function or district
};

class ReciprocalDamageSystem {
public:
    void apply(ReciprocalEvent e);
    IntegrityPools const& pools() const { return pools_; }

    // Returns true if either pool has reached zero (game-over or hard failure)
    bool is_collapsed() const;

    // Used by Throne / Interer Prime final phase
    void force_shared_tilt(float toward_host /* -1..+1 */);

private:
    IntegrityPools pools_;
};

} // namespace city_of_the_eye
