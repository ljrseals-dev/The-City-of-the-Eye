#pragma once
// City of the Eye — Scriptural Resonance (Living Biblical Codex)
// Verses are structural / optical weapons. Over-use freezes pages permanently.

#include <string>
#include <vector>

namespace city_of_the_eye {

struct Verse {
    std::string reference;   // e.g. "Matthew 6:22"
    std::string category;    // Vision, Wisdom, Judgment, Protection, Musical
    int remaining_charges = 3;
    bool frozen = false;
};

class ScripturalResonanceSystem {
public:
    // Attempt to read a verse. Returns false if frozen or no charges left.
    // Successful reads can inject warmth into the cold palette and
    // apply effects against algebraic / optical enemies.
    bool read(Verse& v);

    // Porch Circuit personalities amplify effect when gathered
    void amplify_with_porch(int circuit_count);
};

} // namespace city_of_the_eye
