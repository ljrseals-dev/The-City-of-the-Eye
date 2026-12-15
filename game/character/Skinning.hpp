#pragma once

// CPU linear-blend skinning for the renderer-independent Calibrator rig.
// Matrices are row-major and positions use homogeneous coordinates.

#include "CharacterRig.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <span>
#include <utility>
#include <vector>

namespace city_of_the_eye::character {

struct Mat4 {
    std::array<float, 16> value{};

    float& at(std::size_t row, std::size_t column) {
        return value[row * 4 + column];
    }
    float at(std::size_t row, std::size_t column) const {
        return value[row * 4 + column];
    }
};

struct MeshVertex {
    Vec3 position{};
    Vec3 normal{0.0F, 1.0F, 0.0F};
};

struct SkinnedVertex {
    Vec3 position{};
    Vec3 normal{0.0F, 1.0F, 0.0F};
};

inline bool finite(const Mat4& matrix) {
    return std::all_of(matrix.value.begin(), matrix.value.end(),
                       [](float value) { return std::isfinite(value); });
}

inline Mat4 identity_matrix() {
    Mat4 result{};
    for (std::size_t index = 0; index < 4; ++index) {
        result.at(index, index) = 1.0F;
    }
    return result;
}

inline Mat4 matrix_from_transform(const Transform& transform) {
    const Quaternion q = normalized(transform.rotation);
    const float xx = q.x * q.x;
    const float yy = q.y * q.y;
    const float zz = q.z * q.z;
    const float xy = q.x * q.y;
    const float xz = q.x * q.z;
    const float yz = q.y * q.z;
    const float wx = q.w * q.x;
    const float wy = q.w * q.y;
    const float wz = q.w * q.z;

    Mat4 result = identity_matrix();
    result.at(0, 0) = (1.0F - 2.0F * (yy + zz)) * transform.scale.x;
    result.at(1, 0) = (2.0F * (xy + wz)) * transform.scale.x;
    result.at(2, 0) = (2.0F * (xz - wy)) * transform.scale.x;
    result.at(0, 1) = (2.0F * (xy - wz)) * transform.scale.y;
    result.at(1, 1) = (1.0F - 2.0F * (xx + zz)) * transform.scale.y;
    result.at(2, 1) = (2.0F * (yz + wx)) * transform.scale.y;
    result.at(0, 2) = (2.0F * (xz + wy)) * transform.scale.z;
    result.at(1, 2) = (2.0F * (yz - wx)) * transform.scale.z;
    result.at(2, 2) = (1.0F - 2.0F * (xx + yy)) * transform.scale.z;
    result.at(0, 3) = transform.translation.x;
    result.at(1, 3) = transform.translation.y;
    result.at(2, 3) = transform.translation.z;
    return result;
}

inline Mat4 multiply(const Mat4& left, const Mat4& right) {
    Mat4 result{};
    for (std::size_t row = 0; row < 4; ++row) {
        for (std::size_t column = 0; column < 4; ++column) {
            for (std::size_t inner = 0; inner < 4; ++inner) {
                result.at(row, column) +=
                    left.at(row, inner) * right.at(inner, column);
            }
        }
    }
    return result;
}

// Inverts an affine matrix with a nonsingular 3x3 linear component.
inline bool inverse_affine(const Mat4& input, Mat4& output) {
    if (!finite(input) ||
        std::fabs(input.at(3, 0)) > 1.0e-5F ||
        std::fabs(input.at(3, 1)) > 1.0e-5F ||
        std::fabs(input.at(3, 2)) > 1.0e-5F ||
        std::fabs(input.at(3, 3) - 1.0F) > 1.0e-5F) {
        return false;
    }

    const float a = input.at(0, 0), b = input.at(0, 1), c = input.at(0, 2);
    const float d = input.at(1, 0), e = input.at(1, 1), f = input.at(1, 2);
    const float g = input.at(2, 0), h = input.at(2, 1), i = input.at(2, 2);
    const float determinant =
        a * (e * i - f * h) - b * (d * i - f * g) + c * (d * h - e * g);
    if (!std::isfinite(determinant) || std::fabs(determinant) <= 1.0e-8F) {
        return false;
    }

    const float inverse_determinant = 1.0F / determinant;
    Mat4 result = identity_matrix();
    result.at(0, 0) = (e * i - f * h) * inverse_determinant;
    result.at(0, 1) = (c * h - b * i) * inverse_determinant;
    result.at(0, 2) = (b * f - c * e) * inverse_determinant;
    result.at(1, 0) = (f * g - d * i) * inverse_determinant;
    result.at(1, 1) = (a * i - c * g) * inverse_determinant;
    result.at(1, 2) = (c * d - a * f) * inverse_determinant;
    result.at(2, 0) = (d * h - e * g) * inverse_determinant;
    result.at(2, 1) = (b * g - a * h) * inverse_determinant;
    result.at(2, 2) = (a * e - b * d) * inverse_determinant;

    const Vec3 translation{input.at(0, 3), input.at(1, 3), input.at(2, 3)};
    for (std::size_t row = 0; row < 3; ++row) {
        result.at(row, 3) = -(result.at(row, 0) * translation.x +
                              result.at(row, 1) * translation.y +
                              result.at(row, 2) * translation.z);
    }
    output = result;
    return finite(output);
}

inline bool build_inverse_bind_pose(
    std::array<Mat4, kPartCount>& inverse_bind_pose
) {
    const RigPose bind_pose = make_bind_pose();
    std::array<Transform, kPartCount> world_pose{};
    if (!evaluate_world_pose(bind_pose, world_pose)) {
        return false;
    }

    std::array<Mat4, kPartCount> candidate{};
    for (std::size_t index = 0; index < kPartCount; ++index) {
        const Mat4 bind_world = matrix_from_transform(world_pose[index]);
        if (!inverse_affine(bind_world, candidate[index])) {
            return false;
        }
    }
    inverse_bind_pose = candidate;
    return true;
}

inline Vec3 transform_position(const Mat4& matrix, const Vec3& value) {
    return {
        matrix.at(0, 0) * value.x + matrix.at(0, 1) * value.y +
            matrix.at(0, 2) * value.z + matrix.at(0, 3),
        matrix.at(1, 0) * value.x + matrix.at(1, 1) * value.y +
            matrix.at(1, 2) * value.z + matrix.at(1, 3),
        matrix.at(2, 0) * value.x + matrix.at(2, 1) * value.y +
            matrix.at(2, 2) * value.z + matrix.at(2, 3)
    };
}

inline bool transform_normal(const Mat4& matrix, const Vec3& normal, Vec3& output) {
    Mat4 inverse{};
    if (!inverse_affine(matrix, inverse)) {
        return false;
    }
    // The inverse transpose is the correct normal transform under nonuniform scale.
    const Vec3 candidate{
        inverse.at(0, 0) * normal.x + inverse.at(1, 0) * normal.y +
            inverse.at(2, 0) * normal.z,
        inverse.at(0, 1) * normal.x + inverse.at(1, 1) * normal.y +
            inverse.at(2, 1) * normal.z,
        inverse.at(0, 2) * normal.x + inverse.at(1, 2) * normal.y +
            inverse.at(2, 2) * normal.z
    };
    const float length_squared = candidate.x * candidate.x +
        candidate.y * candidate.y + candidate.z * candidate.z;
    if (!finite(candidate) || !std::isfinite(length_squared) ||
        length_squared <= 1.0e-12F) {
        return false;
    }
    const float inverse_length = 1.0F / std::sqrt(length_squared);
    output = {candidate.x * inverse_length, candidate.y * inverse_length,
              candidate.z * inverse_length};
    return true;
}

// Produces no partial output: output is replaced only after every vertex succeeds.
inline bool skin_mesh_cpu(
    const RigPose& pose,
    std::span<const MeshVertex> vertices,
    std::span<const VertexSkinBinding> bindings,
    const std::array<Mat4, kPartCount>& inverse_bind_pose,
    std::vector<SkinnedVertex>& output
) {
    if (vertices.size() != bindings.size() ||
        !validate_skin_bindings(bindings, vertices.size())) {
        return false;
    }

    std::array<Transform, kPartCount> world_pose{};
    if (!evaluate_world_pose(pose, world_pose)) {
        return false;
    }

    std::array<Mat4, kPartCount> skin_matrices{};
    for (std::size_t joint = 0; joint < kPartCount; ++joint) {
        if (!finite(inverse_bind_pose[joint])) {
            return false;
        }
        skin_matrices[joint] = multiply(
            matrix_from_transform(world_pose[joint]), inverse_bind_pose[joint]);
        if (!finite(skin_matrices[joint])) {
            return false;
        }
    }

    std::vector<SkinnedVertex> candidate;
    candidate.reserve(vertices.size());
    for (std::size_t vertex_index = 0; vertex_index < vertices.size(); ++vertex_index) {
        const auto& vertex = vertices[vertex_index];
        if (!finite(vertex.position) || !finite(vertex.normal)) {
            return false;
        }
        Vec3 position{};
        Vec3 normal{};
        const auto& binding = bindings[vertex_index];
        for (std::size_t influence_index = 0;
             influence_index < binding.influence_count; ++influence_index) {
            const auto& influence = binding.influences[influence_index];
            const auto joint = static_cast<std::size_t>(influence.joint);
            const Vec3 transformed_position =
                transform_position(skin_matrices[joint], vertex.position);
            Vec3 transformed_normal{};
            if (!finite(transformed_position) ||
                !transform_normal(skin_matrices[joint], vertex.normal,
                                  transformed_normal)) {
                return false;
            }
            position.x += transformed_position.x * influence.weight;
            position.y += transformed_position.y * influence.weight;
            position.z += transformed_position.z * influence.weight;
            normal.x += transformed_normal.x * influence.weight;
            normal.y += transformed_normal.y * influence.weight;
            normal.z += transformed_normal.z * influence.weight;
        }
        const float normal_length_squared = normal.x * normal.x +
            normal.y * normal.y + normal.z * normal.z;
        if (!finite(position) || !std::isfinite(normal_length_squared) ||
            normal_length_squared <= 1.0e-12F) {
            return false;
        }
        const float inverse_length = 1.0F / std::sqrt(normal_length_squared);
        candidate.push_back({
            position,
            {normal.x * inverse_length, normal.y * inverse_length,
             normal.z * inverse_length}
        });
    }
    output = std::move(candidate);
    return true;
}

} // namespace city_of_the_eye::character
