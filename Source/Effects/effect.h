#pragma once

#include <DirectXMath.h>
#include <Effekseer.h>
#include <memory>

class EffectManager;

// エフェクト
class Effect
{
public:
	Effect(const char* filename);
	~Effect() {};

	// 再生
	Effekseer::Handle Play(const DirectX::XMFLOAT3& position, float scale = 1.0f);

	// 停止
	void Stop(Effekseer::Handle handle);

	// 座標設定
	void SetPosition(Effekseer::Handle handle, const DirectX::XMFLOAT3& position);

	// スケール設定
	void SetScale(Effekseer::Handle handle, const DirectX::XMFLOAT3& scale);

	// 回転設定
	void SetMatrix(Effekseer::Handle handle, const DirectX::XMFLOAT4X4& matrix);

private:
	Effekseer::EffectRef efk_effect;
	Effekseer::ManagerRef	efk_manager;
};