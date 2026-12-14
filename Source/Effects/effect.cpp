#include "Graphics/graphics.h"
#include "effect.h"
#include "effect_manager.h"

// コンストラクタ
Effect::Effect(const char* filename)
{
	// リソース読み込み
	char16_t utf16Filename[256];
	Effekseer::ConvertUtf8ToUtf16(utf16Filename, 256, filename);

	EffectManager* manager = Graphics::Instance().GetEffectManager();

	// マネージャー取得
	efk_manager = manager->GetEffekseerManager();

	// エフェクト読み込み
	efk_effect = Effekseer::Effect::Create(efk_manager, (EFK_CHAR*)utf16Filename);

	_ASSERT(efk_effect != nullptr);
}

// 再生
Effekseer::Handle Effect::Play(const DirectX::XMFLOAT3& position, float scale)
{
	Effekseer::Handle handle = efk_manager->Play(efk_effect, position.x, position.y, position.z);
	efk_manager->SetScale(handle, scale, scale, scale);
	return handle;
}

// 停止
void Effect::Stop(Effekseer::Handle handle)
{
	efk_manager->StopEffect(handle);
}

// 座標設定
void Effect::SetPosition(Effekseer::Handle handle, const DirectX::XMFLOAT3& position)
{
	efk_manager->SetLocation(handle, position.x, position.y, position.z);
}

// スケール設定
void Effect::SetScale(Effekseer::Handle handle, const DirectX::XMFLOAT3& scale)
{
	efk_manager->SetScale(handle, scale.x, scale.y, scale.z);
}

// 回転設定
void Effect::SetMatrix(Effekseer::Handle handle, const DirectX::XMFLOAT4X4& transform)
{
	Effekseer::Matrix43 matrix{};

	// XMFLOAT4X4->Matrix43
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			matrix.Value[i][j] = transform.m[i][j];
		}
	}

	efk_manager->SetMatrix(handle, matrix);
}