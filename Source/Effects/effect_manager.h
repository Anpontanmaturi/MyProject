#pragma once

#include <DirectXMath.h>
#include <Effekseer.h>
#include <EffekseerRendererDX11.h>

class EffectManager
{
public:
	EffectManager(ID3D11Device* device, ID3D11DeviceContext* context);
	~EffectManager() {}

public:
	// 更新
	void Update(float elapsed_time);

	// 描画
	void Render(const DirectX::XMFLOAT4X4& view, const DirectX::XMFLOAT4X4& projection);

	// Effekseerマネージャー取得
	Effekseer::ManagerRef GetEffekseerManager() { _ASSERT(efk_manager != nullptr); return efk_manager; }

private:
	Effekseer::ManagerRef	efk_manager;
	EffekseerRenderer::RendererRef efk_renderer;
};