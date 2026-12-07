#pragma once

#include <memory>
#include <unordered_map>
#include <DirectXMath.h>

#include <Effekseer.h>
#include <EffekseerRendererDX11.h>

#include "effect_type.h"

class EffectManager
{
public:
	EffectManager(ID3D11Device* device, ID3D11DeviceContext* context);
	~EffectManager();

	EffectManager(const EffectManager&) = delete;
	EffectManager& operator=(const EffectManager&) = delete;

	static EffectManager& Instance(ID3D11Device* device, ID3D11DeviceContext* context)
	{
		static EffectManager instance(device, context);
		return instance;
	};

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

	// 全エフェクト読み込み関数
	bool LoadAllEffect();

	// えっふぇくとの読み込み
	bool Load(EffectType type, const std::u16string& path);

	// エフェクト再生
	int Play(EffectType type, const DirectX::XMFLOAT3& position);

	// エフェクト停止
	void Stop(int handle);

	// 更新
	void Update(float elapsed_time);

	// 描画
	void Render();

private:
	// Matrix44に変換関数
	Effekseer::Matrix44 ConvertMatrix(const DirectX::XMFLOAT4X4& matrix);
};