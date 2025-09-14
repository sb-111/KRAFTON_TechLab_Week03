#include "stdafx.h"
#include "UFontQuadComponent.h"

void UFontQuadComponent::Draw(URenderer& renderer)
{
	if (!mesh || !mesh->VertexBuffer)
	{
		return;
	}

	// 상수버퍼 업데이트
	UpdateConstantBuffer(renderer);

	renderer.DrawMesh(mesh, "Font", "Font", "Font");
}
