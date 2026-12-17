#pragma once
#include "ECS/System/System.h"

class World;

class PhysicsSystem : public System
{
public:
    void Update(World& world) override;
};
