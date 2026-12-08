#pragma once
// City of the Eye — Algebraic Embedding System
// Embeddings are physical lattice structures that can be
// inverted, factored, or metabolized.

#include <string>
#include <vector>

namespace city_of_the_eye {

enum class EmbeddingOp {
    Invert,
    Factor,
    Metabolize
};

struct Embedding {
    std::string id;
    // Simplified representation; real implementation will use
    // actual matrix / expression trees compatible with the engine math.
    std::vector<float> coefficients;
    bool locked = false;          // cannot be deleted, only re-weighted
    float residual_scar = 0.0f;   // permanent cost after operation
};

class AlgebraicEmbeddingSystem {
public:
    // Attempt an operation. Returns true on success.
    // Failed or costly operations emit ReciprocalEvents.
    bool rewrite(Embedding& e, EmbeddingOp op);

    // Used by Throne Core — cannot be deleted
    void reweight(Embedding& e, float new_weight);
};

} // namespace city_of_the_eye
