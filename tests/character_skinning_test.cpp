#include "character/Skinning.hpp"

#include <array>
#include <cassert>
#include <cmath>
#include <limits>
#include <vector>

namespace {

bool near(float left, float right, float epsilon = 1.0e-4F) {
    return std::fabs(left - right) <= epsilon;
}

} // namespace

int main() {
    using namespace city_of_the_eye::character;

    std::array<Mat4, kPartCount> inverse_bind{};
    assert(build_inverse_bind_pose(inverse_bind));

    const std::array<MeshVertex, 2> mesh{{
        {{0.20F, 1.10F, -0.15F}, {0.0F, 1.0F, 0.0F}},
        {{-0.30F, 0.80F, 0.25F}, {1.0F, 0.0F, 0.0F}}
    }};
    const std::array<VertexSkinBinding, 2> weights{{
        {{{{PartId::Pelvis, 1.0F}, {}, {}, {}}}, 1},
        {{{{PartId::SpineUpper, 0.35F}, {PartId::Head, 0.65F}, {}, {}}}, 2}
    }};

    std::vector<SkinnedVertex> output;
    const RigPose bind_pose = make_bind_pose();
    assert(skin_mesh_cpu(bind_pose, mesh, weights, inverse_bind, output));
    assert(output.size() == mesh.size());
    for (std::size_t index = 0; index < mesh.size(); ++index) {
        assert(near(output[index].position.x, mesh[index].position.x));
        assert(near(output[index].position.y, mesh[index].position.y));
        assert(near(output[index].position.z, mesh[index].position.z));
        assert(near(output[index].normal.x, mesh[index].normal.x));
        assert(near(output[index].normal.y, mesh[index].normal.y));
        assert(near(output[index].normal.z, mesh[index].normal.z));
    }

    RigPose translated = bind_pose;
    translated.local[static_cast<std::size_t>(PartId::Root)].translation.x = 2.0F;
    assert(skin_mesh_cpu(translated, mesh, weights, inverse_bind, output));
    assert(near(output[0].position.x, mesh[0].position.x + 2.0F));
    assert(near(output[1].position.x, mesh[1].position.x + 2.0F));

    RigPose rotated = bind_pose;
    const float half_sqrt_two = std::sqrt(0.5F);
    rotated.local[static_cast<std::size_t>(PartId::Root)].rotation =
        {half_sqrt_two, 0.0F, 0.0F, half_sqrt_two};
    assert(skin_mesh_cpu(rotated, mesh, weights, inverse_bind, output));
    assert(near(output[1].normal.x, 0.0F));
    assert(near(output[1].normal.y, 1.0F));

    const auto previous_output = output;
    auto invalid_weights = weights;
    invalid_weights[0].influence_count = 0;
    assert(!skin_mesh_cpu(bind_pose, mesh, invalid_weights, inverse_bind, output));
    assert(output.size() == previous_output.size());
    assert(near(output[0].position.x, previous_output[0].position.x));

    auto invalid_mesh = mesh;
    invalid_mesh[0].position.x = std::numeric_limits<float>::quiet_NaN();
    assert(!skin_mesh_cpu(bind_pose, invalid_mesh, weights, inverse_bind, output));
    assert(output.size() == previous_output.size());

    Mat4 singular{};
    assert(!inverse_affine(singular, inverse_bind[0]));
    return 0;
}
