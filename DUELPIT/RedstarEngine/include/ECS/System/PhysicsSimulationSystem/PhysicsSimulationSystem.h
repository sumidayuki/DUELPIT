#pragma once

#include "System/Physics/PhysicsIntegrator.h"
#include "System/Collision/CollisionSolver.h"

class PhysicsSimulationSystem : public System
{
private:
    PhysicsIntegrator m_integrator;
    CollisionSolver m_collisionSolver;

	static constexpr int SUBSTEP_COUNT = 2;

private:
	void Update(World& world) override;
};