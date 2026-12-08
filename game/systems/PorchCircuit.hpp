#pragma once
// City of the Eye — Porch Circuit Vitality
// Collective warmth / information / ending-gate system.

#include <cstdint>
#include <vector>
#include <string>

namespace city_of_the_eye {

struct CircuitPersonality {
    std::string id;
    bool        quiet = false;   // permanent once set
    float       warmth = 1.0f;  // 0..1
};

class PorchCircuitSystem {
public:
    void add(CircuitPersonality p);
    void silence(std::string const& id);   // permanent

    int  alive_count() const;
    float total_warmth() const;

    // Amplifies scriptural resonance when circuits gather
    float resonance_multiplier() const;

    // Final judgment: influences which endings are available
    int  judgment_weight() const;

private:
    std::vector<CircuitPersonality> personalities_;
};

} // namespace city_of_the_eye
