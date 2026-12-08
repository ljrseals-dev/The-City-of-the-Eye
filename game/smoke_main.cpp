// Minimal smoke test — proves headers compile
#include "systems/ReciprocalDamage.hpp"
#include "systems/AlgebraicEmbedding.hpp"
#include "systems/ScripturalResonance.hpp"
#include "systems/SphinxMusic.hpp"
#include "systems/PorchCircuit.hpp"

#include <iostream>

int main() {
    city_of_the_eye::ReciprocalDamageSystem dmg;
    city_of_the_eye::AlgebraicEmbeddingSystem alg;
    city_of_the_eye::ScripturalResonanceSystem script;
    city_of_the_eye::SphinxMusicSystem music;
    city_of_the_eye::PorchCircuitSystem porch;

    std::cout << "City of the Eye systems compiled successfully.\n";
    std::cout << "Player integrity: " << dmg.pools().player << "\n";
    std::cout << "Host integrity:   " << dmg.pools().host << "\n";
    return 0;
}
