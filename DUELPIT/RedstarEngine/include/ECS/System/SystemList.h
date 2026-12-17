#pragma once

// シーンごとにシステムの登録を行うのが面倒なので、
// ここに全てのシステムをインクルードしておく

#include "ECS/System/CameraSystem/CameraSystem.h"
#include "ECS/System/SpriteRendererSystem/SpriteRendererSystem.h"
#include "ECS/System/MeshRendererSystem/MeshRendererSystem.h"
#include "ECS/System/PhysicsSimulationSystem/PhysicsSimulationSystem.h"
#include "ECS/System/TransformSystem/TransformSystem.h"
#include "ECS/System/LightSystem/LightSystem.h"
#include "ECS/System/InputSystem/InputSystem.h"
#include "ECS/System/AnimationSystem/AnimationSystem.h"
#include "ECS/System/EffectSystem/EffectSystem.h"
#include "ECS/System/BoneSocketSystem/BoneSocketSystem.h"
#include "ECS/System/SkinnedMeshRendererSystem/SkinnedMeshRendererSystem.h"
#include "ECS/System/AIAgentSystem/AIAgentSystem.h"
#include "ECS/System/ProjectileSystem/ProjectileSystem.h"
#include "ECS/System/HPSystem/HPSystem.h"
#include "ECS/System/UISystems/UICanvasSystem/UICanvasSystem.h"
#include "ECS/System/UISystems/UILayoutSystem/UILayoutSystem.h"
#include "ECS/System/UISystems/UIEventSystem/UIEventSystem.h"
#include "ECS/System/UISystems/UIButtonSystem/UIButtonSystem.h"
#include "ECS/System/UISystems/UISliderSystem/UISliderSystem.h"
#include "ECS/System/BehaviourTreeSystem/BehaviourTreeSystem.h"
#include "ECS/System/AudioSystem/AudioSystem.h"