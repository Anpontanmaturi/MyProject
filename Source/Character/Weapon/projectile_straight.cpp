#include "projectile_straight.h"

ProjectileStraight::ProjectileStraight(ProjectileManager* manager, ID3D11Device* device) :Projectile(manager)
{
	const char* filename = ".\\.\\Data\\Model\\Ball\\Ball.fbx";
	model = std::make_unique<SkinnedMesh>(device, filename, true, 0.0f, axis_system::rhs_y_up);
	this->scale = { 0.003f, 0.003f ,0.005f };

	shot_effect = std::make_unique<Effect>("Data/Effect/ChargeShot/ChargeShot.efk");
}

ProjectileStraight::~ProjectileStraight()
{

}

void ProjectileStraight::Update(float elapsed_time)
{
	// 寿命処理
	life_timer -= elapsed_time;
	if (life_timer < 0.0f)
	{
		// 自身を削除
		shot_effect->Stop(handle);
		Destroy();
		return;
	}
	// 移動
	float speed = this->speed * elapsed_time;
	position.x += direction.x * speed;
	position.y += direction.y * speed;
	position.z += direction.z * speed;

	// エフェクトの更新
	if (handle)
	{
		shot_effect->SetPosition(handle, position);

		DirectX::XMFLOAT4X4 effect_transform =
		{
			right.x,right.y,right.z,0.0f,
			up.x,up.y,up.z,0.0f,
			front.x,front.y,front.z,0.0f,
			position.x,	position.y,	position.z,1.0f,
		};

		shot_effect->SetMatrix(handle, effect_transform);
	}

	// 行列の更新
	UpdateTransform();
}

void ProjectileStraight::Render(ID3D11DeviceContext* device_context)
{
	model->Render(device_context, transform, color);
}

// 発射
void ProjectileStraight::Launch(const DirectX::XMFLOAT3& direction, const DirectX::XMFLOAT3& position)
{
	this->direction = direction;
	this->position = position;

	UpdateTransform();
}

void ProjectileStraight::ChargeLaunch(const DirectX::XMFLOAT3& direction, const DirectX::XMFLOAT3& position)
{
	this->speed *= 2.0f;
	this->scale.x *= 2.0f;
	this->scale.y *= 2.0f;
	this->scale.z *= 2.0f;
	this->radius *= 2.0f;

	handle = shot_effect->Play(this->position, 1.0f);

	Launch(direction, position);
}