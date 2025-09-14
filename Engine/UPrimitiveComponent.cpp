#include "stdafx.h"
#include "UPrimitiveComponent.h"
#include "UTextureManager.h"
#include "UMeshManager.h"
#include "URenderer.h"

IMPLEMENT_UCLASS(UPrimitiveComponent, USceneComponent)
bool UPrimitiveComponent::Init(UMeshManager* meshManager)
{
	// mesh만 있으면 올바르게 초기화 된 것
	if (meshManager)
	{
		mesh = meshManager->RetrieveMesh(GetClass()->GetMeta("MeshName"));
	}
	//if (textureManager)
	//{
	//	Texture = textureManager->GetTexture("test.dds");
	//}
	return mesh != nullptr;
}

void UPrimitiveComponent::UpdateConstantBuffer(URenderer& renderer)
{
	FMatrix M = GetWorldTransform();
	renderer.SetModel(M, Color, bIsSelected);
}

void UPrimitiveComponent::Draw(URenderer& renderer)
{
	if (!mesh || !mesh->VertexBuffer)
	{
		return;
	}

	// 상수버퍼 업데이트
	UpdateConstantBuffer(renderer);

	// 필요하면 자식 클래스에서 다른 키로 주게 재정의
	renderer.DrawMesh(mesh, "Default", "Default", "Default"); 
}