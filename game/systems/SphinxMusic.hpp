#pragma once
// City of the Eye — Residual Sphinx-Music System
// Intervals, modes, and polyrhythms as combat and environmental language.

#include <cstdint>
#include <string>

namespace city_of_the_eye {

enum class Interval {
    PerfectFifth,   // locked loop (Embedded Kernel)
    MajorSixth,
    MinorSixth,
    UnresolvedChord // Throne / Interer Prime
};

enum class Mode {
    Dorian,
    Phrygian,
    Locrian
};

struct MusicalState {
    Interval locked_interval = Interval::PerfectFifth;
    Mode     active_mode     = Mode::Dorian;
    float    detune          = 0.0f;   // 0 = pure, increases under pressure
    bool     sphinx_active   = false;
};

class SphinxMusicSystem {
public:
    void lock_interval(Interval i);
    void force_modulation(Interval target);
    void set_mode(Mode m);
    void inject_new_interval();          // Psalm 98:1 style break

    MusicalState const& state() const { return state_; }

    // Called each frame; advances detune / polyrhythm phase
    void tick(float dt);

private:
    MusicalState state_;
};

} // namespace city_of_the_eye
