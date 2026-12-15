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

    return 0;
}
