#pragma once

// Shared platform, standard library, and engine headers for the DUELPIT game.
#include <windows.h>
#include <objbase.h>

#include <algorithm>
#include <cassert>
#include <chrono>
#include <clocale>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iostream>
#include <list>
#include <queue>
#include <sstream>
#include <stack>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

// Reuse the engine-wide platform and engine type declarations.
#include <RedstarEngine.h>
#pragma comment(lib, "RedstarEngine.lib")

// Game declarations
#include "AIDefinition.h"
#include "AIRuleImporter.h"
#include "AIRuleRegistry.h"
#include "AIState.h"
#include "AIStateMachineSystem.h"
#include "AITrigger.h"
#include "Arrow.h"
#include "ArrowSystem.h"
#include "BattleCamera.h"
#include "BattleCameraSystem.h"
#include "CharacterHitboxes.h"
#include "CharacterImporter.h"
#include "CharacterInfoRegistry.h"
#include "CharacterStatus.h"
#include "ComboMove.h"
#include "Enemy.h"
#include "EnemySystem.h"
#include "GameManager.h"
#include "GameManagerSystem.h"
#include "GuardState.h"
#include "GuardSystem.h"
#include "MainScene.h"
#include "MoveData.h"
#include "MoveInput.h"
#include "MoveState.h"
#include "MoveSystem.h"
#include "PlayerActionGuideSystem.h"
#include "PlayerCamera.h"
#include "PlayerCameraSystem.h"
#include "PlayerSystem.h"
#include "PlayerTag.h"
#include "RollingState.h"
#include "Stamina.h"
#include "StaminaSystem.h"
#include "StatusAPI.h"
#include "TitleScene.h"
