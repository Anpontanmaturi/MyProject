#include "effect_manager.h"

bool EffectManager::Initialize(ID3D11Device* device, ID3D11DeviceContext* context)
{
	const int max_instances = 8000;

	// マネージャー作成
	efk_manager = Effekseer::Manager::Create(max_instances);

	if (!efk_manager) return false;

	// 描画デバイス作成
	graphics_device = EffekseerRendererDX11::CreateGraphicsDevice(device, context);
	if (!graphics_device) return false;

	// レンダラー作成
	efk_renderer = EffekseerRendererDX11::Renderer::Create(graphics_device, max_instances);
	if (!efk_renderer)return false;

	// モジュール設定
	efk_manager->SetSpriteRenderer(efk_renderer->CreateSpriteRenderer());
	efk_manager->SetRibbonRenderer(efk_renderer->CreateRibbonRenderer());
	efk_manager->SetRingRenderer(efk_renderer->CreateRingRenderer());
	efk_manager->SetModelRenderer(efk_renderer->CreateModelRenderer());
	efk_manager->SetTrackRenderer(efk_renderer->CreateTrackRenderer());

	// レンダラー設定
	efk_manager->SetTextureLoader(efk_renderer->CreateTextureLoader());
	efk_manager->SetModelLoader(efk_renderer->CreateModelLoader());
	efk_manager->SetMaterialLoader(efk_renderer->CreateMaterialLoader());
}