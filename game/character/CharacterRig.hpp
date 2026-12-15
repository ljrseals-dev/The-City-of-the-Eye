#pragma once

// City of the Eye — renderer-independent Calibrator character rig.
// This defines authored part/joint structure and deterministic pose transforms.
// Mesh skinning, inverse kinematics, animation clips, and renderer bindings are
// intentionally separate follow-on systems.

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <span>

namespace city_of_the_eye::character {

enum class PartId : std::uint8_t {
    Root,
    Pelvis,
    SpineLower,
    SpineUpper,
    Neck,
    Head,
    Jaw,
    LeftLensImplant,
    LeftClavicle,
    LeftUpperArm,
    LeftForearm,
    LeftHand,
    RightClavicle,
    RightUpperArm,
    RightForearm,
    RightHand,
    LeftThigh,
    LeftShin,
    LeftFoot,
    RightThigh,
    RightShin,
    RightFoot,
    Count
};

inline constexpr std::size_t kPartCount = static_cast<std::size_t>(PartId::Count);

struct Vec3 {
    float x = 0.0F;
    float y = 0.0F;
    float z = 0.0F;
};

struct Quaternion {
    float w = 1.0F;
    float x = 0.0F;
    float y = 0.0F;
    float z = 0.0F;
};

struct Transform {
    Vec3 translation{};
    Quaternion rotation{};
    Vec3 scale{1.0F, 1.0F, 1.0F};
};

enum class JointKind : std::uint8_t {
    Root,
    Fixed,
    Hinge,
    Ball
};

struct JointLimit {
    bool enabled = false;
    float minimum_radians = 0.0F;
    float maximum_radians = 0.0F;
};

struct JointDefinition {
    PartId id;
    PartId parent;
    std::string_view name;
    JointKind kind;
    Transform bind_local;
    JointLimit primary_axis_limit;
};

inline constexpr float kPi = 3.14159265358979323846F;
inline constexpr PartId kNoParent = PartId::Count;

// Parent joints precede children. This ordering is stable and is also the
// evaluation order used by evaluate_world_pose().
inline constexpr std::array<JointDefinition, kPartCount> kCalibratorRig{{
    {PartId::Root, kNoParent, "root", JointKind::Root, {}, {}},
    {PartId::Pelvis, PartId::Root, "pelvis", JointKind::Ball,
     {{0.0F, 0.92F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {}},
    {PartId::SpineLower, PartId::Pelvis, "spine_lower", JointKind::Hinge,
     {{0.0F, 0.17F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {true, -0.45F, 0.45F}},
    {PartId::SpineUpper, PartId::SpineLower, "spine_upper", JointKind::Hinge,
     {{0.0F, 0.20F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {true, -0.40F, 0.40F}},
    {PartId::Neck, PartId::SpineUpper, "neck", JointKind::Ball,
     {{0.0F, 0.18F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {true, -0.65F, 0.65F}},
    {PartId::Head, PartId::Neck, "head", JointKind::Ball,
     {{0.0F, 0.14F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {}},
    {PartId::Jaw, PartId::Head, "jaw", JointKind::Hinge,
     {{0.0F, -0.07F, 0.075F}, {}, {1.0F, 1.0F, 1.0F}}, {true, -0.10F, 0.55F}},
    {PartId::LeftLensImplant, PartId::Head, "left_lens_implant", JointKind::Fixed,
     {{-0.035F, 0.015F, 0.095F}, {}, {1.0F, 1.0F, 1.0F}}, {}},
    {PartId::LeftClavicle, PartId::SpineUpper, "left_clavicle", JointKind::Ball,
     {{-0.16F, 0.10F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {}},
    {PartId::LeftUpperArm, PartId::LeftClavicle, "left_upper_arm", JointKind::Ball,
     {{-0.16F, -0.035F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {}},
    {PartId::LeftForearm, PartId::LeftUpperArm, "left_forearm", JointKind::Hinge,
     {{-0.27F, 0.0F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {true, 0.0F, 2.45F}},
    {PartId::LeftHand, PartId::LeftForearm, "left_hand", JointKind::Ball,
     {{-0.23F, 0.0F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {}},
    {PartId::RightClavicle, PartId::SpineUpper, "right_clavicle", JointKind::Ball,
     {{0.16F, 0.10F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {}},
    {PartId::RightUpperArm, PartId::RightClavicle, "right_upper_arm", JointKind::Ball,
     {{0.16F, -0.035F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {}},
    {PartId::RightForearm, PartId::RightUpperArm, "right_forearm", JointKind::Hinge,
     {{0.27F, 0.0F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {true, 0.0F, 2.45F}},
    {PartId::RightHand, PartId::RightForearm, "right_hand", JointKind::Ball,
     {{0.23F, 0.0F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {}},
    {PartId::LeftThigh, PartId::Pelvis, "left_thigh", JointKind::Ball,
     {{-0.11F, -0.10F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {}},
    {PartId::LeftShin, PartId::LeftThigh, "left_shin", JointKind::Hinge,
     {{0.0F, -0.42F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {true, 0.0F, 2.35F}},
    {PartId::LeftFoot, PartId::LeftShin, "left_foot", JointKind::Hinge,
     {{0.0F, -0.40F, 0.075F}, {}, {1.0F, 1.0F, 1.0F}}, {true, -0.70F, 0.70F}},
    {PartId::RightThigh, PartId::Pelvis, "right_thigh", JointKind::Ball,
     {{0.11F, -0.10F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {}},
    {PartId::RightShin, PartId::RightThigh, "right_shin", JointKind::Hinge,
     {{0.0F, -0.42F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}, {true, 0.0F, 2.35F}},
    {PartId::RightFoot, PartId::RightShin, "right_foot", JointKind::Hinge,
     {{0.0F, -0.40F, 0.075F}, {}, {1.0F, 1.0F, 1.0F}}, {true, -0.70F, 0.70F}},
}};

struct VisualProfile {
    std::string_view identity_notes =
        "African-American facial features, represented respectfully under cold optical treatment";
    std::string_view lens_detail = "fractured left-eye lens implant";
    std::string_view hair_detail = "frozen white filament streaks";
    bool asymmetrical_movement_lag = true;
    bool cold_optical_treatment = true;
};

inline constexpr VisualProfile kCalibratorVisualProfile{};

inline constexpr std::size_t kMaxSkinInfluences = 4;

struct SkinInfluence {
    PartId joint = PartId::Root;
    float weight = 0.0F;
};

struct VertexSkinBinding {
    std::array<SkinInfluence, kMaxSkinInfluences> influences{};
    std::uint8_t influence_count = 0;
};

// Validates one vertex's normalized, non-duplicated joint influences. It does
// not perform deformation or imply that any production mesh weights exist.
inline bool validate_vertex_skin_binding(const VertexSkinBinding& binding) {
    if (binding.influence_count == 0 ||
        binding.influence_count > kMaxSkinInfluences) {
        return false;
    }
    float total_weight = 0.0F;
    for (std::size_t index = 0; index < binding.influence_count; ++index) {
        const auto& influence = binding.influences[index];
        if (static_cast<std::size_t>(influence.joint) >= kPartCount ||
            !std::isfinite(influence.weight) || influence.weight < 0.0F) {
            return false;
        }
        for (std::size_t prior = 0; prior < index; ++prior) {
            if (binding.influences[prior].joint == influence.joint) {
                return false;
            }
        }
        total_weight += influence.weight;
    }
    return std::fabs(total_weight - 1.0F) <= 1.0e-4F;
}

inline bool validate_skin_bindings(
    std::span<const VertexSkinBinding> bindings,
    std::size_t expected_vertex_count
) {
    if (bindings.size() != expected_vertex_count) {
        return false;
    }
    for (const auto& binding : bindings) {
        if (!validate_vertex_skin_binding(binding)) {
            return false;
        }
    }
    return true;
}

struct RigPose {
    std::array<Transform, kPartCount> local{};
};

inline constexpr RigPose make_bind_pose() {
    RigPose pose{};
    for (std::size_t index = 0; index < kPartCount; ++index) {
        pose.local[index] = kCalibratorRig[index].bind_local;
    }
    return pose;
}

inline bool finite(const Vec3& value) {
    return std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z);
}

inline bool finite(const Quaternion& value) {
    return std::isfinite(value.w) && std::isfinite(value.x) &&
           std::isfinite(value.y) && std::isfinite(value.z);
}

inline bool finite(const Transform& value) {
    if (!finite(value.translation) || !finite(value.rotation) || !finite(value.scale)) {
        return false;
    }
    const float norm_squared = value.rotation.w * value.rotation.w +
        value.rotation.x * value.rotation.x + value.rotation.y * value.rotation.y +
        value.rotation.z * value.rotation.z;
    return std::fabs(norm_squared - 1.0F) <= 1.0e-3F &&
        value.scale.x > 0.0F && value.scale.y > 0.0F && value.scale.z > 0.0F;
}

inline bool validate_rig() {
    if (kCalibratorRig.size() != kPartCount || kCalibratorRig[0].id != PartId::Root ||
        kCalibratorRig[0].parent != kNoParent) {
        return false;
    }

    for (std::size_t index = 0; index < kPartCount; ++index) {
        const auto& joint = kCalibratorRig[index];
        if (static_cast<std::size_t>(joint.id) != index || joint.name.empty() ||
            !finite(joint.bind_local)) {
            return false;
        }
        if (index > 0) {
            const auto parent = static_cast<std::size_t>(joint.parent);
            if (parent >= index) {
                return false;
            }
        }
        if (joint.primary_axis_limit.enabled &&
            (!std::isfinite(joint.primary_axis_limit.minimum_radians) ||
             !std::isfinite(joint.primary_axis_limit.maximum_radians) ||
             joint.primary_axis_limit.minimum_radians >
                 joint.primary_axis_limit.maximum_radians)) {
            return false;
        }
        for (std::size_t prior = 0; prior < index; ++prior) {
            if (kCalibratorRig[prior].name == joint.name ||
                kCalibratorRig[prior].id == joint.id) {
                return false;
            }
        }
    }
    return true;
}

inline Quaternion multiply(const Quaternion& a, const Quaternion& b) {
    return {
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w
    };
}

inline Vec3 rotate(const Quaternion& q, const Vec3& v) {
    const Quaternion vector{0.0F, v.x, v.y, v.z};
    const Quaternion inverse{q.w, -q.x, -q.y, -q.z};
    const Quaternion result = multiply(multiply(q, vector), inverse);
    return {result.x, result.y, result.z};
}

inline Quaternion normalized(const Quaternion& q) {
    const float norm = std::sqrt(q.w * q.w + q.x * q.x + q.y * q.y + q.z * q.z);
    if (norm <= 1.0e-8F) {
        return {};
    }
    return {q.w / norm, q.x / norm, q.y / norm, q.z / norm};
}

inline Transform compose(const Transform& parent, const Transform& local) {
    const Vec3 scaled{
        local.translation.x * parent.scale.x,
        local.translation.y * parent.scale.y,
        local.translation.z * parent.scale.z
    };
    const Vec3 offset = rotate(parent.rotation, scaled);
    return {
        {parent.translation.x + offset.x, parent.translation.y + offset.y,
         parent.translation.z + offset.z},
        normalized(multiply(parent.rotation, local.rotation)),
        {parent.scale.x * local.scale.x, parent.scale.y * local.scale.y,
         parent.scale.z * local.scale.z}
    };
}

inline bool evaluate_world_pose(
    const RigPose& pose,
    std::array<Transform, kPartCount>& world_pose
) {
    if (!validate_rig()) {
        return false;
    }
    for (std::size_t index = 0; index < kPartCount; ++index) {
        if (!finite(pose.local[index])) {
            return false;
        }
        const auto parent = kCalibratorRig[index].parent;
        world_pose[index] = parent == kNoParent
            ? pose.local[index]
            : compose(world_pose[static_cast<std::size_t>(parent)], pose.local[index]);
        if (!finite(world_pose[index])) {
            return false;
        }
    }
    return true;
}

} // namespace city_of_the_eye::character
