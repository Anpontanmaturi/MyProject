#include "math_assist.h"

DirectX::XMFLOAT4X4 MatrixConverter::NormalizeScale(const DirectX::XMFLOAT4X4& transform)
{
	DirectX::XMFLOAT4X4 t = transform;

	DirectX::XMVECTOR right = DirectX::XMLoadFloat3(reinterpret_cast<const DirectX::XMFLOAT3*>(&t._11));
	DirectX::XMVECTOR up = DirectX::XMLoadFloat3(reinterpret_cast<const DirectX::XMFLOAT3*>(&t._21));
	DirectX::XMVECTOR front = DirectX::XMLoadFloat3(reinterpret_cast<const DirectX::XMFLOAT3*>(&t._31));

	right = DirectX::XMVector3Normalize(right);
	up = DirectX::XMVector3Normalize(up);
	front = DirectX::XMVector3Normalize(front);

	DirectX::XMStoreFloat3(reinterpret_cast<DirectX::XMFLOAT3*>(&t._11), right);
	DirectX::XMStoreFloat3(reinterpret_cast<DirectX::XMFLOAT3*>(&t._21), up);
	DirectX::XMStoreFloat3(reinterpret_cast<DirectX::XMFLOAT3*>(&t._31), front);

	return t;
}

DirectX::XMFLOAT3 MatrixConverter::GetRight(const DirectX::XMFLOAT4X4& transform)
{
	DirectX::XMFLOAT3 right = { transform._11, transform._12, transform._13 };
	return right;
}

DirectX::XMFLOAT3 MatrixConverter::GetUp(const DirectX::XMFLOAT4X4& transform)
{
	DirectX::XMFLOAT3 up = { transform._21, transform._22, transform._23 };
	return up;
}

DirectX::XMFLOAT3 MatrixConverter::GetFront(const DirectX::XMFLOAT4X4& transform)
{
	DirectX::XMFLOAT3 front = { transform._31, transform._32, transform._33 };
	return front;
}

float DistSq::XZ(const float dx, const float dz)
{
	return dx * dx + dz * dz;
}

float DistSq::XZ(const DirectX::XMFLOAT3& from, const DirectX::XMFLOAT3& to)
{
	float dx = from.x - to.x;
	float dz = from.z - to.z;
	return XZ(dx, dz);
}