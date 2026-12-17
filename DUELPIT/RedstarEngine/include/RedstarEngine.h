#pragma once
//------------------------------------------------------------------------------------------------------------
// このヘッダーファイル(Precompiled.h)は「コンパイル済みヘッダー」機能を使用する為のものです。
//------------------------------------------------------------------------------------------------------------

// Windows
#include <Unknwn.h>                         // COM(Component Object Mode)用インターフェイス
#include <windows.h>                        // Windows API
#include <wrl.h>                            // Windows実行時C++テンプレート
#include <shlwapi.h>                        // Windowsシェル

// C/C++
#include <clocale>                          // ロケール
#include <cstdio>                           // 標準入出力 (stdio.h のC++版)
#include <cstdlib>                          // 標準ライブラリ (stdlib.h のC++版)
#include <cstdint>                          // 整数値に関する各種定義 (stdint.h のC++版)
#include <iostream>                         // 入出力ストリーム
#include <fstream>                          // ファイルストリーム
#include <sstream>                          // 文字列ストリーム
#include <cfloat>                           // 浮動小数点数に関するマクロ
#include <cmath>                            // 数学ライブラリ (math.h のC++版)
#include <climits>                          // 整数型に関するマクロ (limits.h のC++版)
#include <thread>                           // スレッド
#include <cassert>                          // アサート機能 (assert.h のC++版)

// C++標準テンプレートライブラリ (STL)
#include <string>                           // 文字列
#include <string_view>
#include <vector>                           // 可変長配列
#include <list>                             // 双方向リスト
#include <unordered_map>                    // 連想配列
#include <unordered_set>                    // 集合
#include <stack>                            // スタック
#include <queue>                            // キュー
#include <functional>                       // 関数オブジェクト
#include <chrono>                           // 時間
#include <algorithm>                        // アルゴリズム
#include <typeindex>                        // タイプインデックス
#include <variant>

// DirectX グラフィックスコンポーネント
#include <d3d12.h>                          // Direct3D 12 コアライブラリ
#include <d3dcompiler.h>                    // HLSL コンパイラ
#include <dxgi1_6.h>                        // DirectX Graphics Infrastructure
#include <DirectXMath.h>                    // DirectX 数学ライブラリ
#include <dwrite_3.h>                       // DirectWrite
#include <d3d11on12.h>                      // Direct3D 11 on Direct3D 12
#include <d2d1_3.h>                         // Direct2D 1.3
#include <d3d12shader.h>

// DirectX オーディオコンポーネント
#include <xaudio2.h>                        // XAudio2

// DirectX 入力コンポーネント
#include <xinput.h>                         // XInput

// Assimp
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#if _DEBUG
#pragma comment(lib, "assimp-vc143-mtd.lib")
#else
#pragma comment(lib, "assimp-vc143-mt.lib")
#endif

// Effekseer
#include <Effekseer.h>
#include <EffekseerRendererDX12.h>
#if _DEBUG
#pragma comment(lib, "Effekseerd.lib")
#pragma comment(lib, "EffekseerRendererCommond.lib")
#pragma comment(lib, "EffekseerRendererDX12d.lib")
#pragma comment(lib, "EffekseerRendererLLGId.lib")
#pragma comment(lib, "LLGId.lib")
#else
#pragma comment(lib, "Effekseer.lib")
#pragma comment(lib, "EffekseerRendererCommon.lib")
#pragma comment(lib, "EffekseerRendererDX12.lib")
#pragma comment(lib, "EffekseerRendererLLGI.lib")
#pragma comment(lib, "LLGI.lib")
#endif

// Json
#include <nlohmann/json.hpp>
#include <d3dx12.h>

//-----------------------------------------------------------------------------------------------------
// using
//-----------------------------------------------------------------------------------------------------


template<typename T>
using ComPtr = Microsoft::WRL::ComPtr<T>;

// nlohmann
using Json = nlohmann::json;


using EntitySize = uint32_t; 


using LayerMask = uint32_t;

//------------------------------------------------------------------------------------------------------------

//------------------------------------------------------------------------------------------------------------

// Float::ToString()譎ゅ・譌｢螳壹・譖ｸ蠑乗枚蟄怜・
static constexpr std::string_view DefaultFormatingOnFloatToString = "{:.2f}";

// VectorX::ToString()譎ゅ・譌｢螳壹・譖ｸ蠑乗枚蟄怜・
static constexpr std::string_view DefaultFormatingOnVectorToString = "{:.2f}";

// VectorXInt::ToString()譎ゅ・譌｢螳壹・譖ｸ蠑乗枚蟄怜・
static constexpr std::string_view DefaultFormatingOnVectorIntToString = "{:d}";

// Matrix4x4::ToString()譎ゅ・譌｢螳壹・譖ｸ蠑乗枚蟄怜・
static constexpr std::string_view DefaultFormatingOnMatrixToString = "{:.5f}";

// Quaternion::ToString()譎ゅ・譌｢螳壹・譖ｸ蠑乗枚蟄怜・
static constexpr std::string_view DefaultFormatingOnQuaternionToString = "{:.5f}";

// Color::ToString()譎ゅ・譌｢螳壹・譖ｸ蠑乗枚蟄怜・
static constexpr std::string_view DefaultFormatingOnColorToString = "{:.3f}";

//-----------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------


class Mathf;
class Color;
class Plane;
class Bounds;
class Vector2;
class Vector2Int;
class Vector3;
class Vector3Int;
class Vector4;
class Quaternion;
class Matrix4x4;
class Rect;

// システム関連
class Reference;
class Screen;
class Time;
class ScopedProfiler;


class ShaderBytecode;

// アセット関連
class Texture;
class Texture2D;

// グラフィックス関連
class FraneResource;
class GraohicsBuffer;
class Graphics;

//-------------------------------------------
// ECS関連
// ------------------------------------------
// Entity
struct Entity;
class EntityManager;

// Component
class ComponentManager;
class IComponentStorage;
template<typename T> class ComponentStorage;

// System
class System;
class InputSystem;
class MovementSystem;
class SpriteRendererSystem;
class ShapeRendererSystem;
class UICanvasSystem;
//-------------------------------------------

// World関連
class World;

// Window関連
class DxWindow;

// Scene関連
class Scene;
class SceneManager;

// 入力関連
class InputManager;
enum class KeyCode;
class ButtonControl;
class Keyboard;
enum class InputKey;
enum class GamepadButton;

//-----------------------------------------------------------------------------------------------------

// 自作ヘッダーファイル

// 列挙型
#include "Resource/AssetImporter/Texture/FilterMode.h"
#include "Resource/Asset/Texture/TextureWrapMode.h"
#include "Resource/Asset/Texture/TextureDimension.h"

#include "Math/Mathf.h"
#include "Math/Color/Color.h"
#include "Math/Vector/Vector2/Vector2.h"
#include "Math/Vector/Vector2/Vector2Int.h"
#include "Math/Vector/Vector3/Vector3.h"
#include "Math/Vector/Vector3/Vector3Int.h"
#include "Math/Vector/Vector4/Vector4.h"
#include "Math/Quaternion/Quaternion.h"
#include "Math/Matrix/Matrix4x4.h"
#include "Math/Ray/Ray.h"
#include "Math/Rect/Rect.h"
#include "Math/Plane/Plane.h"
#include "Math/Bounds/Bounds.h"

// 時間
#include "System/Time/Time.h"

// システム関連
#include "System/Reference/Reference.h"
#include "System/Layers/Layers.h"
#include "System/FNV-1a/FNV-1a.h"
#include "System/Screen/Resolution.h"
#include "System/Singleton/Singleton.h"
#include "System/Screen/Screen.h"
#include "System/ScopedProfiler.h"
#include "System/String/StringUtility.h"
#include "System/Window/Windows-NativeWindow.h"
#include "IGame.h"
#include "Application.h"

// グラフィックス関連
#include "Graphics/DescriptorHeap/DescriptorHeap.h"
#include "Graphics/DescriptorHeap/BindlessHeap.h"
#include "Graphics/Buffer/GraphicsBuffer.h"
#include "Graphics/FrameResource/FrameResource.h"
#include "Graphics/Graphics.h"

#include "Graphics/Shader/ShaderBytecode.h"

// アセット関連
#include "Resource/Asset/Texture/Texture.h"
#include "Resource/Asset/Texture/Texture2D.h"
#include "Resource/Asset/Mesh/Mesh.h"
#include "Resource/Asset/Shader/Shader.h"
#include "Resource/Asset/Material/Material.h"
#include "Resource/Asset/Skeleton/Skeleton.h"
#include "Resource/Asset/Animation/Animation.h"
#include "Resource/Asset/Audio/AudioClip.h"
#include "Resource/Asset/Sprite/Sprite.h"
#include "Resource/Asset/Effect/Effect.h"

// アセットインポーター関連
#include "Resource/AssetImporter/AssetImporter.h"
#include "Resource/AssetImporter/Texture/TextureImporter.h"
#include "Resource/AssetImporter/Model/ModelImporter.h"
#include "Resource/AssetImporter/Audio/AudioImporter.h"
#include "Resource/AssetImporter/Effect/EffectImporter.h"
#include "Resource/Asset/AssetManager.h"

// Entity
#include "ECS/Entity/Entity.h"
#include "ECS/Entity/EntityManager.h"

// Utils
#include "System/Utils/Utils.h"

// Archetype
#include "ECS/Archetype/Archetype.h"
#include "ECS/Archetype/ArchetypeManager.h"
#include "ECS/Archetype/Chunk.h"

// Enum
#include "ECS/Component/Damageable/Enum/DamageType.h"

// Character
#include "Input/InputBind.h"

// Component
#include "ECS/Component/IComponentData.h"
#include "ECS/Component/Layer/Layer.h"
#include "ECS/Component/Input/Input.h"
#include "ECS/Component/Input/MoveInput.h"
#include "ECS/Component/Tag/PlayerTag.h"
#include "ECS/Component/Velocity/Velocity.h"
#include "ECS/Component/Target/Target.h"
#include "ECS/Component/Transform/Transform.h"
#include "ECS/Component/Camera/Camera.h"
#include "ECS/Component/Light/Light.h"
#include "ECS/Component/SpriteRenderer/SpriteRenderer.h"
#include "ECS/Component/MeshRenderer/MeshRenderer.h"
#include "ECS/Component/MeshRenderer/WF/WFMeshRenderer.h"
#include "ECS/Component/Collider/Collider.h"
#include "ECS/Component/Collider/CollisionEvents.h"
#include "ECS/Component/DebugRenderer/DebugRenderer.h"
#include "ECS/Component/BoneSocket/BoneSocket.h"
#include "ECS/Component/MeshFilter/MeshFilter.h"
#include "ECS/Component/Animator/Animator.h"
#include "ECS/Component/SkinnedMeshRenderer/SkinnedMeshRenderer.h"
#include "ECS/Component/Projectile/Projectile.h"
#include "ECS/Component/AIAgent/AIAgent.h"
#include "ECS/Component/HP/HP.h"
#include "ECS/Component/Attackable/Attackable.h"
#include "ECS/Component/Damageable/Damageable.h"
#include "ECS/Component/Rigidbody/Rigidbody.h"
#include "ECS/Component/UI/UIGraphic.h"
#include "ECS/Component/UI/UINavigation.h"
#include "ECS/Component/UI/Canvas.h"
#include "ECS/Component/UI/UIObjects/Image.h"
#include "ECS/Component/UI/UIObjects/Button.h"
#include "ECS/Component/UI/RectTransform.h"
#include "ECS/Component/UI/UIObjects/Slider.h"
#include "ECS/Component/BehaviourTree/BehaviourTree.h"
#include "ECS/Component/UI/LayoutGroup/HorizontalLayoutGroup.h"
#include "ECS/Component/UI/LayoutGroup/VerticalLayoutGroup.h"
#include "ECS/Component/UI/EventSystem.h"
#include "ECS/Component/LocomotionData/LocomotionData.h"
#include "ECS/Component/Audio/AudioSource.h"
#include "ECS/Component/Audio/AudioListener.h"
#include "ECS/Component/Effect/EffectSource.h"
#include "System/Physics/Physics.h"
#include "Math/GeometryUtility.h"

// System
#include "ECS/System/System.h"
/*
#include "ECS/System/InputSystem/InputSystem.h"
#include "ECS/System/SpriteRendererSystem/SpriteRendererSystem.h"
*/

#include "Resource/Asset/UI/UILayout.h"
#include "Resource/Asset/UI/UIManager.h"
#include "Resource/Asset/Audio/AudioManager.h"
#include "Resource/Asset/Effect/EffectManager.h"

// API, Utility
#include "ECS/System/UISystems/UIAPI.h"
#include "ECS/System/AudioSystem/AudioAPI.h"
#include "ECS/System/SpriteRendererSystem/SpriteAPI.h"
#include "System/Utils/Locomotion/LocomotionUtility.h"
#include "ECS/System/TransformSystem/TransformAPI.h"
#include "ECS/System/EffectSystem/EffectAPI.h"

// World
#include "ECS/World/World.h"
#include "ECS/View.h"
#include "ECS/System/CollisionSystem/CollisionQuery.h"

// Scene
#include "Scene/Scene.h"
#include "Scene/SceneManager.h"

// 入力
#include "Input/Control/ButtonControl.h"
#include "Input/Keyboard/KeyCode.h"
#include "Input/Keyboard/Keyboard.h"
#include "Input/Mouse/Mouse.h"
#include "Input/Gamepad/Gamepad.h"
#include "Input/InputManager.h"
