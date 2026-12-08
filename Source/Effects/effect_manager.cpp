#include "Graphics/graphics.h"
#include "effect_manager.h"

EffectManager::EffectManager(ID3D11Device* device, ID3D11DeviceContext* context)
{
	Graphics& graphics = Graphics::Instance();

	// レンダラ
	efk_renderer = EffekseerRendererDX11::Renderer::Create(device, context, 2048);

	// マネージャ生成
	efk_manager = Effekseer::Manager::Create(2048);

	// レンダラの設定
	efk_manager->SetSpriteRenderer(efk_renderer->CreateSpriteRenderer());
	efk_manager->SetRibbonRenderer(efk_renderer->CreateRibbonRenderer());
	efk_manager->SetRingRenderer(efk_renderer->CreateRingRenderer());
	efk_manager->SetTrackRenderer(efk_renderer->CreateTrackRenderer());
	efk_manager->SetModelRenderer(efk_renderer->CreateModelRenderer());
	// ローダーの設定
	efk_manager->SetTextureLoader(efk_renderer->CreateTextureLoader());
	efk_manager->SetModelLoader(efk_renderer->CreateModelLoader());
	efk_manager->SetMaterialLoader(efk_renderer->CreateMaterialLoader());
	// 左手座標系で計算
	efk_manager->SetCoordinateSystem(Effekseer::CoordinateSystem::LH);
}

void EffectManager::Update(float elapsed_time)
{
	// 更新
	efk_manager->Update(elapsed_time * 60.0f);
}

void EffectManager::Render(const DirectX::XMFLOAT4X4& view, const DirectX::XMFLOAT4X4& projection)
{
	// ビュー、プロジェクション行列をEffekseerレンダラに設定
	efk_renderer->SetCameraMatrix(*reinterpret_cast<const Effekseer::Matrix44*>(&view));
	efk_renderer->SetProjectionMatrix(*reinterpret_cast<const Effekseer::Matrix44*>(&projection));

	// 描画
	efk_renderer->BeginRendering();

	efk_manager->Draw();

	efk_renderer->EndRendering();
}