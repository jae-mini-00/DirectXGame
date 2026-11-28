#include "Physics/Collision.h"
#include <cstdio>

int main()
{
    int failures = 0;
    const auto check = [&](bool passed, const char* name)
    {
        if (!passed)
        {
            std::fprintf(stderr, "FAIL: %s\n", name);
            ++failures;
        }
    };

    const WorldCapsule horizontal{{-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, 0.0001f};
    WorldCapsule sloped{{-1.0f, -0.0005f, 0.0f}, {1.0f, 0.0005f, 0.0f}, 0.0001f};
    check(Collision::Intersects(horizontal, sloped), "Nearly parallel capsules intersect at their midpoints");
    check(Collision::Intersects(sloped, horizontal), "Nearly parallel intersection is symmetric");
    sloped.pointA.z = sloped.pointB.z = 0.001f;
    check(!Collision::Intersects(horizontal, sloped), "Nearly parallel capsules separated in depth miss");

    const WorldCapsule parallel{{-0.5f, 0.0f, 0.0f}, {0.5f, 0.0f, 0.0f}, 0.0f};
    check(Collision::Intersects(horizontal, parallel), "Collinear capsules overlap");
    const WorldCapsule point{{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, 0.0f};
    check(Collision::Intersects(horizontal, point), "A collapsed capsule intersects the segment");

    const WorldAABB box{};
    const WorldSphere touchingSphere{{1.0f, 0.0f, 0.0f}, 0.5f};
    check(Collision::Intersects(box, touchingSphere) && Collision::Intersects(touchingSphere, box),
        "A sphere touching a box intersects in both argument orders");
    check(!Collision::Intersects(WorldCollider{}, box), "An empty collider never intersects");

    const auto layer1 = LayerBit(CollisionLayer::Layer1);
    const auto layer2 = LayerBit(CollisionLayer::Layer2);
    const CollisionFilter observer{layer1, layer2 | LayerBit(CollisionLayer::Layer3)};
    const CollisionFilter target{layer2, 0u};
    check(Collision::CanDetect(observer, target), "Any matching mask bit permits detection");
    check(!Collision::CanDetect(target, observer), "Detection is directional");
    check(!Collision::CanDetect(observer, CollisionFilter{}), "An unmatched layer is rejected");

    if (failures == 0)
        std::puts("Collision tests passed.");
    return failures == 0 ? 0 : 1;
}
