#include "Graphics/Shader/ShaderBytecode.h"

// ライブラリをリンクする
#pragma comment(lib, "d3dcompiler.lib")
#include <filesystem>
namespace
{
	std::wstring ResolveShaderPath(const wchar_t* path)
	{
		if (!path || !*path) return path ? path : L"";

		std::filesystem::path shaderPath(path);
		if (shaderPath.is_absolute()) return shaderPath.wstring();

		std::error_code error;
		std::filesystem::path directory = std::filesystem::current_path(error);
		while (!error && !directory.empty())
		{
			std::filesystem::path candidate = directory / shaderPath;
			if (std::filesystem::exists(candidate, error) && !error) return candidate.wstring();
			std::filesystem::path parent = directory.parent_path();
			if (parent == directory) break;
			directory = parent;
		}
		return shaderPath.wstring();
	}
}

ShaderBytecode::ShaderBytecode(const wchar_t* path, const char* entryPointName, const char* shaderModel)
{
	const std::wstring resolvedPath = ResolveShaderPath(path);
	ComPtr<ID3DBlob> errorMessage;

	// テキストファイル（.hlsl）に記述されたシェーダーコードをコンパイルしてバイナリコードに変換します。
	if (D3DCompileFromFile(resolvedPath.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, entryPointName, shaderModel, 0, 0, m_bytecode.ReleaseAndGetAddressOf(), errorMessage.ReleaseAndGetAddressOf()) < 0)
	{
		// コンパイルエラー文字列がある場合は、Visual Studioの「出力」ウィンドウに表示する
		if (errorMessage)
		{
			OutputDebugStringA((const char*)errorMessage->GetBufferPointer());
		}

		// それ以上続けてもエラーが連続発生するだけなのでプログラムを中断する。
		assert(0);
	}
}

ShaderBytecode::ShaderBytecode(const wchar_t* path, const char* entryPointName, const char* shaderModel, const D3D_SHADER_MACRO* defines)
{
	const std::wstring resolvedPath = ResolveShaderPath(path);
	ComPtr<ID3DBlob> errorMessage;

	if (D3DCompileFromFile(resolvedPath.c_str(), defines, D3D_COMPILE_STANDARD_FILE_INCLUDE, entryPointName, shaderModel, 0, 0, m_bytecode.ReleaseAndGetAddressOf(), errorMessage.ReleaseAndGetAddressOf()) < 0)
	{
		if (errorMessage)
		{
			OutputDebugStringA((const char*)errorMessage->GetBufferPointer());
		}
		assert(0);
	}
}
