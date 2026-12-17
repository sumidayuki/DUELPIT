#pragma once

/// <summary>
/// アプリケーションクラスです。
/// アプリケーションの起動・更新・終了を行います。
/// </summary>
class Application
{
private:
    // ゲーム画面を表示するためのウィンドウ
    static inline Windows::NativeWindow* m_gameWindow;

    // ワーカースレッドが実行中の場合は true
    static inline std::atomic<bool> m_isRunning;

    // メインスレッドの ID
    static inline DWORD m_mainThreadId;
    static inline SceneManager* m_sceneManager;
    static inline bool m_previousIsWindowActive;

public:
    /// <summary>
    /// アプリケーションを起動します。
    /// アプリケーションが終了するまで制御を返しません。
    /// </summary>
    static void Run(IGame& game);
    static void QuitApplication();

    // ゲームウィンドウを取得します。
    static Windows::NativeWindow* GetGameWindow() { return m_gameWindow; }

private:
	static void Shutdown();

    // ワーカースレッドのエントリーポイント関数
    static void WorkerThreadEntryPoint(IGame& game);
    
	// メッセージキューからメッセージを取得して処理します。
    static void PumpMessage();
};
