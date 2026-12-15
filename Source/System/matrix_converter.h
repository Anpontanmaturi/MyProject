#pragma once
#include <DirectXMath.h>

namespace MatrixConverter
{
	DirectX::XMFLOAT4X4 NormalizeScale(const DirectX::XMFLOAT4X4& transform); // transform‚ğ³‹K‰»
	DirectX::XMFLOAT3 GetRight(const DirectX::XMFLOAT4X4& transform); // ‰E•ûŒü
	DirectX::XMFLOAT3 GetUp(const DirectX::XMFLOAT4X4& transform); // ã•ûŒü
	DirectX::XMFLOAT3 GetFront(const DirectX::XMFLOAT4X4& transform); // ‘O•ûŒü
}