#include "character/CharacterRig.hpp"

#include <array>
#include <cassert>
#include <limits>

int main() {
    using namespace city_of_the_eye::character;

    assert(validate_rig());

    const RigPose bind_pose = make_bind_pose();
    std::array<Transform, kPartCount> world_pose{};
    assert(evaluate_world_pose(bind_pose, world_pose));

    const auto pelvis = static_cast<std::size_t>(PartId::Pelvis);
    const auto head = static_cast<std::size_t>(PartId::Head);
    assert(world_pose[head].translation.y > world_pose[pelvis].translation.y);

    RigPose invalid_pose = bind_pose;
    invalid_pose.local[static_cast<std::size_t>(PartId::LeftHand)]
        .translation.x = std::numeric_limits<float>::quiet_NaN();
    assert(!evaluate_world_pose(invalid_pose, world_pose));

    VertexSkinBinding valid_weights{};
    valid_weights.influence_count = 2;
    valid_weights.influences[0] = {PartId::Pelvis, 0.75F};
    valid_weights.influences[1] = {PartId::SpineLower, 0.25F};
    assert(validate_vertex_skin_binding(valid_weights));

    auto invalid_weights = valid_weights;
    invalid_weights.influences[1].weight = 0.10F;
    assert(!validate_vertex_skin_binding(invalid_weights));

    invalid_weights = valid_weights;
    invalid_weights.influences[1].joint = PartId::Pelvis;
    assert(!validate_vertex_skin_binding(invalid_weights));

    invalid_weights = valid_weights;
    invalid_weights.influences[1].joint = PartId::Count;
    assert(!validate_vertex_skin_binding(invalid_weights));

    const std::array<VertexSkinBinding, 1> mesh_weights{{valid_weights}};
    assert(validate_skin_bindings(mesh_weights, 1));
    assert(!validate_skin_bindings(mesh_weights, 2));

    return 0;
}
