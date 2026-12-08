#pragma once
// City of the Eye — 6 Endless Module Definitions
// Compatible with ParallaxForge-V2 layer contracts

#include <string>
#include <array>

namespace city_of_the_eye {

enum class ModuleId {
    OuterCircuitGate = 0,
    SolomonsPorch,
    EmbeddedKernelFields,
    OpticalCanal,
    IntererArchitectDistrict,
    FractureZone,
    COUNT
};

struct ModuleInfo {
    ModuleId    id;
    const char* name;
    float       early_weight;
    float       mid_weight;
    float       late_weight;
    bool        teaches_reciprocal_damage;
    bool        has_porch_warmth;
    bool        high_algebraic_pressure;
};

inline constexpr std::array<ModuleInfo, static_cast<size_t>(ModuleId::COUNT)> kModules = {{
    { ModuleId::OuterCircuitGate,        "Outer Circuit Gate",         0.9f, 0.5f, 0.2f, true,  false, false },
    { ModuleId::SolomonsPorch,           "Solomon's Porch Segment",     1.0f, 0.8f, 0.4f, false, true,  false },
    { ModuleId::EmbeddedKernelFields,    "Embedded Kernel Fields",      0.5f, 0.9f, 0.8f, true,  false, true  },
    { ModuleId::OpticalCanal,            "Optical Canal / Brain-House", 0.2f, 0.8f, 0.8f, false, false, false },
    { ModuleId::IntererArchitectDistrict,"Interer Architect District",  0.1f, 0.5f, 1.0f, true,  false, true  },
    { ModuleId::FractureZone,            "Fracture Zone",               0.05f,0.3f, 1.0f, true,  false, true  },
}};

} // namespace city_of_the_eye
