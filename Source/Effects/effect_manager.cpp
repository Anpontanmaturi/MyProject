#include "effect_manager.h"
#include "Camera/camera.h";

Effekseer::Matrix44 EffectManager::ConvertMatrix(const DirectX::XMFLOAT4X4& matrix)
{
	Effekseer::Matrix44 result;

	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			result.Values[i][j] = matrix.m[i][j];
		}
	}

	return result;
}

EffectManager::EffectManager(ID3D11Device* device, ID3D11DeviceContext* context)
{
	const int max_instances = 8000;

	// マネージャー作成
	efk_manager = Effekseer::Manager::Create(max_instances);

	// 描画デバイス作成
	graphics_device = EffekseerRendererDX11::CreateGraphicsDevice(device, context);

	// レンダラー作成
	efk_renderer = EffekseerRendererDX11::Renderer::Create(graphics_device, max_instances);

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
	efk_manager->SetCurveLoader(Effekseer::MakeRefPtr<Effekseer::CurveLoader>());

	LoadAllEffect();
}

bool EffectManager::LoadAllEffect()
{
	bool result = true;

	// エフェクト追加時うんぬんかんぬん
	result &= Load(EffectType::PlayerCharge, u"Data/Effect/Charge.efk");

	return result;
}

bool EffectManager::Load(EffectType type, const std::u16string& path)
{
	if (effects.find(type) != effects.end()) return true;

	// 読み込み
	auto effect = Effekseer::Effect::Create(efk_manager, path.c_str());

	if (!effect)return false;

	// 保存
	effects[type] = effect;

	return true;
}

int EffectManager::Play(EffectType type, const DirectX::XMFLOAT3& position)
{
	auto it = effects.find(type);
	if (it == effects.end())return 0;

	// 再生
	Effekseer::Handle handle = efk_manager->Play(
		it->second, position.x, position.y, position.z);

	return static_cast<int>(handle);
}

void EffectManager::Stop(int handle)
{
	if (handle == 0)return;

	efk_manager->StopEffect(static_cast<Effekseer::Handle>(handle));
}

void EffectManager::Update(float elapsed_time)
{
	if (!efk_manager)return;

	efk_manager->Update(elapsed_time * 60.0f);
}

void EffectManager::Render()
{
	if (!efk_manager || !efk_renderer)return;

	// camera取得
	Camera& camera = Camera::Instance();

	const auto& view = camera.GetView();
	const auto& projection = camera.GetProjection();

	// DirectX -> Effekseer
	Effekseer::Matrix44 efk_view = ConvertMatrix(view);
	Effekseer::Matrix44 efk_projection = ConvertMatrix(projection);

	// カメラ情報の設定
	efk_renderer->SetCameraMatrix(efk_view);
	efk_renderer->SetProjectionMatrix(efk_projection);

	// 描画
	efk_renderer->BeginRendering();

	Effekseer::Manager::DrawParameter draw_parameter;

	draw_parameter.ZNear = 0.0f;
	draw_parameter.ZFar = 1.0f;
	draw_parameter.ViewProjectionMatrix = efk_renderer->GetCameraProjectionMatrix();

	efk_manager->Draw(draw_parameter);

	efk_renderer->EndRendering();
}

EffectManager::~EffectManager()
{
	// 解放
	effects.clear();

	efk_renderer.Reset();
	efk_manager.Reset();
}