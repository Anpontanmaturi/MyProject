#pragma once

#include<DirectXMath.h>
#include<d3d11.h>
#include "Ai/BehaviorTree/Blackboard/blackboard.h"
#include "System/matrix_converter.h"
#include "Graphics/skinned_mesh.h"
#include "animator.h"

class Character
{
public:
	Character();
	virtual ~Character() {}

	void UpdateTransform();

	// ゲッター、セッター
	void SetPosition(const DirectX::XMFLOAT3& position) { this->position = position; }
	const DirectX::XMFLOAT3& GetPosition() const { return position; }

	void SetRotation(const DirectX::XMFLOAT3& rotation) { this->rotation = rotation; }
	const DirectX::XMFLOAT3& GetRotation() const { return rotation; }

	void SetScale(const DirectX::XMFLOAT3& scale) { this->scale = scale; }
	const DirectX::XMFLOAT3& GetScale() const { return scale; }

	void SetColor(const DirectX::XMFLOAT4& color) { this->color = color; }
	const DirectX::XMFLOAT4& GetColor() const { return color; }

	float GetRadius() const { return radius; }
	float GetHeight() const { return height; }
	void SetRadius(const float& radius) { this->radius = radius; }
	void SetHeight(const float& height) { this->height = height; }

	const DirectX::XMFLOAT3& GetWallNormal() const { return wall_normal; }
	const DirectX::XMFLOAT3* GetPositionPtr() const { return &position; }
	const float GetModelHeight() const { return this->mesh->GetModelHeight(); }

	void SetHitPoint(const int& hp) { this->hp = hp; }
	const int& GetHitPoint() const { return hp; }

	Animator* GetAnimator()const { return animator.get(); } // 外部からアニメーターを使用した時に

	float GetMoveSpeed() const { return move_speed; }
	float GetTurnSpeed() const { return turn_speed; }
	float GetJumpSpeed() const { return jump_speed; }

	bool IsGround() const { return is_ground; }

	virtual bool TakeDamege(int damage, float invincible_time);

	bool IsWallTouch() const { return is_wall_touch; }
	void SetInvincible(bool is) { this->is_invincible_state = is; }
	bool IsInvincible() const { return is_invincible_state; }

	// AI用関数
	void MoveTo(const DirectX::XMFLOAT3& target,
		float move_speed,
		float turn_speed,
		float elapsed_time);

	void MoveStop();

	void TurnTo(const DirectX::XMFLOAT3& target,
		float turn_speed,
		float elpased_time);

	void ShotProjectileSt(
		const DirectX::XMFLOAT3& direction,
		const DirectX::XMFLOAT3& position
	);

	void ExecuteJump(float speed);

protected:
	// 移動
	void Move(float vx, float vy, float speed);

	// 旋回
	void Turn(float elapsed_time, float vx, float vz, float speed);

	// ジャンプ
	void Jump(float speed);

	// ダメージを受けた時に呼ばれる
	virtual void OnDamaged(int damage) {}

	// 速力更新
	void UpdateVelocity(float elapsed_time);

	// 無敵時間更新
	void UpdateInvincibleTimer(float elapsed_time);

	// 着地した時に呼ばれる
	virtual void OnLanding() {}

protected:
	DirectX::XMFLOAT3	position = {};
	DirectX::XMFLOAT3	rotation = {};
	DirectX::XMFLOAT3	scale = { 1, 1, 1 };
	DirectX::XMFLOAT4X4	transform =
	{
		1, 0, 0, 0,
		0, 1, 0, 0,
		0, 0, 1, 0,
		0, 0, 0, 1
	};
	DirectX::XMFLOAT4	color = { 1, 1, 1, 1 };

	ID3D11Device* device = nullptr;

	std::unique_ptr<SkinnedMesh> mesh;
	std::unique_ptr<Animator> animator;

	DirectX::XMFLOAT3	velocity = {};
	float	gravity = 10.0f;
	float	radius = 0.5f;
	float	height = 1.5f;
	float	acceleration = 50.0f;
	float	deceleration = 20.0f;
	float	input_move_x = 0.0f;
	float	input_move_z = 0.0f;
	float	max_move_speed = 20.0f;
	bool	is_ground = false;
	float	invincible_timer = 1.0f; // 無敵時間
	bool	is_invincible_state = false; // 無敵状態かどうか
	int		hp = 10;

	float	move_speed = 5.0f;
	float	turn_speed = DirectX::XMConvertToRadians(720);
	float	jump_speed = 5.0f;

	float	air_control = 0.8f;

	bool is_wall_touch = false;
	DirectX::XMFLOAT3 wall_normal = {};
};