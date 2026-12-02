#pragma once

#include <memory>
#include <unordered_map>
#include <DirectXMath.h>

#ifndef _DEBUG
#pragma comment(lib, "Effekseer.lib")
#pragma comment(lib, "EffekseerRendererDX11.lib")
#else
#pragma comment(lib, "Effekseerd.lib")
#pragma comment(lib, "EffekseerRendererDX11d.lib")
#endif
#include <../Effekseer.h>
#include <../EffekseerRendererDX11.h>

#include "effect_type.h"

class EffectManager
{
private:
	EffectManager() = default;
	~EffectManager() = default;

	EffectManager(const EffectManager&) = delete;
	EffectManager& operator=(const EffectManager&) = delete;

private:
	// マネージャー
	Effekseer::ManagerRef efk_manager;

	// 描画デバイス
	Effekseer::Backend::GraphicsDeviceRef graphics_device;

	// レンダラー
	EffekseerRendererDX11::RendererRef efk_renderer;

	// 読み込みデータ
	std::unordered_map<EffectType, Effekseer::EffectRef> effects;

public:
	static EffectManager& Instance()
	{
		static EffectManager instance;
		return instance;
	}

	// 初期化
	bool Initialize(ID3D11Device* device, ID3D11DeviceContext* context);

	// えっふぇくとの読み込み
	bool Load(EffectType type, const char* path);

	// エフェクト再生
	int Play(EffectType type, const DirectX::XMFLOAT3& position);

	// エフェクト停止
	void Stop(int handle);

	// 更新
	void Update(float elapsed_time);

	// 描画
	void Render();

	// 解放
	void Finalize();
};