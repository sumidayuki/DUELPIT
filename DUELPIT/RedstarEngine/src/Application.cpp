#include "Precompiled.h"
#include "ECS/System/SpriteRendererSystem/SpriteRendererSystem.h"
#include "ECS/System/MeshRendererSystem/MeshRendererSystem.h"
#include "ECS/System/UISystems/UICanvasSystem/UICanvasSystem.h"
#include "System/Debug/DebugManager.h"
#include "Resource/Asset/Shader/ShaderRegistry.h"

void Application::Run(IGame& game)
{
    m_mainThreadId = ::GetCurrentThreadId();

    // ゲーム用のウィンドウを作成
    m_gameWindow = new Windows::NativeWindow();
    m_gameWindow->SetClientSize({ Screen::GetWidth(), Screen::GetHeight() });
    m_gameWindow->Centering();
    ::ShowWindow(m_gameWindow->GetHandle(), SW_HIDE);
    m_previousIsWindowActive = false;
    m_isRunning = true;

    // ワーカースレッドを作成
    std::thread workerThread(WorkerThreadEntryPoint, std::ref(game));

    // メッセージループ
    PumpMessage();
    m_isRunning = false;

    // ワーカースレッドを終了させて合流
    workerThread.join();

    Shutdown();
}

void Application::Shutdown()
{
    m_sceneManager = nullptr;
    m_gameWindow = nullptr;
}

void Application::QuitApplication()
{
    ::PostThreadMessage(m_mainThreadId, WM_QUIT, 0, 0);
}

void Application::PumpMessage()
{
    // メッセージ1個分を格納する変数
    MSG msg;

    while (::GetMessage(&msg, nullptr, 0, 0))
    {
        // 仮想キー メッセージを文字メッセージに変換します。
        ::TranslateMessage(&msg);
        // メッセージをウィンドウプロシージャに配送します。
        ::DispatchMessage(&msg);
    }
}


void Application::WorkerThreadEntryPoint(IGame& game)
{
    // ウィンドウハンドル
    HWND hWnd = m_gameWindow->GetHandle();
    Resolution resolution;
    resolution.width = Screen::GetWidth();
    resolution.height = Screen::GetHeight();
    resolution.refreshRate = 60;
    Screen::SetResolution(resolution.width, resolution.height, true);

    // グラフィックシステムの初期化
    Graphics::StaticConstructor(hWnd, resolution);
    m_gameWindow->SetFullscreen(Screen::IsFullScreen());

    AssetManager::CreateSingleton();

    BindlessHeap::CreateSingleton();

	AudioManager::CreateSingleton();
	AudioManager::GetInstance()->Initialize();

	EffectManager::CreateSingleton();
	EffectManager::GetInstance()->Initialize();
    SpriteRendererSystem::StaticConstructor();
    MeshRendererSystem::StaticConstructor();

    SkinnedMeshRendererSystem::StaticConstructor();

    ShaderRegistry::StaticConstructor();
    game.LoadShaders();
    ShaderRegistry::AllShadersCompile();

    DebugManager::CreateSingleton();
    DebugManager::GetInstance()->Initialize();
    InputManager::StaticConstructor(hWnd);

    Time::StaticConstructor();

    m_sceneManager = new SceneManager();
	game.Initialize();
    game.AddScenesAndStartupScene(m_sceneManager);

	::ShowWindowAsync(hWnd, SW_SHOW);
    ::SetForegroundWindow(hWnd);

    Time::m_startupTimePoint = std::chrono::high_resolution_clock::now();
    Time::m_lastLevelLoadTime = Time::m_startupTimePoint;
    auto previousTimeForFixed = Time::m_startupTimePoint;
    auto previousTimeForVariable = Time::m_startupTimePoint;
    auto previousTimeForFpsCounter = Time::m_startupTimePoint;
    auto previousFrameCount = Time::m_frameCount;

    int frameCounter = 0;

    // ゲームループ
    while (m_isRunning)
    {
        const auto currentTime = std::chrono::high_resolution_clock::now();
        const auto elapsedTime = std::chrono::duration_cast<std::chrono::microseconds>(currentTime - previousTimeForVariable);
        const std::chrono::microseconds microsecondsPerFrame = std::chrono::microseconds((Time::m_captureFramerate > 0) ? (1000000 / Time::m_captureFramerate) : 16666);

        if (elapsedTime >= microsecondsPerFrame)
        {
            InputManager::Update();
            FrameResource* currentFrameResource = Graphics::GetCurrentFrameResource();

            currentFrameResource->BeginFrame();
            currentFrameResource->Update();
            currentFrameResource->Render();

            Time::m_unscaledDeltaTime = std::chrono::duration<float, std::ratio<1, 1>>(elapsedTime).count();
            Time::m_unscaledTime += Time::m_unscaledDeltaTime;
            Time::m_deltaTime = Time::m_unscaledDeltaTime * Time::m_timeScale;
            if (Time::m_deltaTime > Time::m_maximumDeltaTime) Time::m_deltaTime = Time::m_maximumDeltaTime;
            Time::m_time += Time::m_deltaTime;
            Time::m_frameCount++;

            frameCounter++;
            auto fpsElapsed = std::chrono::duration<float>(currentTime - previousTimeForFpsCounter).count();
            if (fpsElapsed >= 1.0f)
            {
                Time::m_framesPerSecond = frameCounter / fpsElapsed;
                frameCounter = 0;
                previousTimeForFpsCounter = currentTime;
            }

            previousTimeForVariable = currentTime;
            m_previousIsWindowActive = m_gameWindow->IsWindowActive();
        }
    }

	game.Shutdown();

    Graphics::WaitForCompletionOfPresent();
    SceneManager::StaticDestructor();
    InputManager::StaticDestructor();

    AssetManager::DestroySingleton();

	BindlessHeap::DestroySingleton();

	AudioManager::GetInstance()->Shutdown();
	AudioManager::DestroySingleton();

	EffectManager::GetInstance()->ShutDown();
	EffectManager::DestroySingleton();

    DebugManager::GetInstance()->Shutdown();
    DebugManager::GetInstance()->DestroySingleton();
    MeshRendererSystem::StaticDestructor();

    SkinnedMeshRendererSystem::StaticDestructor();

    ShaderRegistry::StaticDestructor();
    SpriteRendererSystem::StaticDestructor();
    Graphics::StaticDestructor();
}

