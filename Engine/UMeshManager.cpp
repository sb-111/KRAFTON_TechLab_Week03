#include "stdafx.h"
#include "UMeshManager.h"
#include "UClass.h"

IMPLEMENT_UCLASS(UMeshManager, UEngineSubsystem)
UMesh* UMeshManager::CreateMeshInternal(const TArray<FVertexPosColor>& vertices,
	D3D_PRIMITIVE_TOPOLOGY primitiveType)
{
	// vector의 데이터 포인터와 크기를 ConvertVertexData에 전달
	auto convertedVertices = FVertexPosColor4::ConvertVertexData(vertices.data(), static_cast<int32>(vertices.size()));
	UMesh* mesh = new UMesh(convertedVertices, primitiveType);
	return mesh;
}

UMesh* UMeshManager::CreateMeshInternal(const TArray<FVertexPosColor>& vertices, const TArray<uint32>& indices, D3D_PRIMITIVE_TOPOLOGY primitiveType)
{
	// vector의 데이터 포인터와 크기를 ConvertVertexData에 전달
	TArray<FVertexPosColor4> convertedVertices = FVertexPosColor4::ConvertVertexData(vertices.data(), vertices.size());
	UMesh* mesh = new UMesh(convertedVertices, indices, primitiveType);
	return mesh;
}
UMesh* UMeshManager::CreateMeshInternal(const TArray<FVertexPosTexCoord>& vertices, const TArray<uint32>& indices, D3D_PRIMITIVE_TOPOLOGY primitiveType)
{
	UMesh* mesh = new UMesh(vertices, indices, primitiveType);
	return mesh;
}

// 생성자: 필요한 UMesh를 생성하여 보관합니다.
UMeshManager::UMeshManager()
{
	meshes["Sphere"] = CreateMeshInternal(sphere_vertices, sphere_indices);
	meshes["Plane"] = CreateMeshInternal(plane_vertices, plane_indices);
	// Plane Mesh의 Vertex 데이터에만 UV 정보를 추가합니다.
	// TODO: 나중에는 Mesh 생성 시 정점배열에 자동으로 UV 좌표를 추가하도록 하면 좋을 것 같습니다.
	//UMesh* planeMesh = meshes["Plane"];
	//if (planeMesh)
	//{
	//	planeMesh->Vertices[0].u = 0.0f; planeMesh->Vertices[0].v = 0.0f;
	//	planeMesh->Vertices[1].u = 1.0f; planeMesh->Vertices[1].v = 0.0f;
	//	planeMesh->Vertices[2].u = 0.0f; planeMesh->Vertices[2].v = 1.0f;
	//	planeMesh->Vertices[3].u = 1.0f; planeMesh->Vertices[3].v = 1.0f;
	//}
	meshes["Cube"] = CreateMeshInternal(cube_vertices, cube_indices);
	meshes["Quad"] = CreateMeshInternal(quad_vertices, quad_indices);
	meshes["GizmoGrid"] = CreateMeshInternal(GridGenerator::CreateGridVertices(1, 100), D3D11_PRIMITIVE_TOPOLOGY_LINELIST);
	meshes["GizmoArrow"] = CreateMeshInternal(gizmo_arrow_vertices);
	meshes["GizmoRotationHandle"] = CreateMeshInternal(GridGenerator::CreateRotationHandleVertices());
	meshes["GizmoScaleHandle"] = CreateMeshInternal(gizmo_scale_handle_vertices);
}

// 소멸자 (메모리 해제)
UMeshManager::~UMeshManager()
{
	for (auto& pair : meshes)
	{
		delete pair.second;
	}
	meshes.clear();
}

bool UMeshManager::Initialize(URenderer* renderer)
{
	if (!renderer) return false;

	try
	{
		for (const auto& var : meshes)
		{
			var.second->Init(renderer->GetDevice());
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << "UMeshManager::Initialize failed: " << e.what() << std::endl;
		return false;
	}
	catch (...)
	{
		std::cerr << "UMeshManager::Initialize failed: unknown exception" << std::endl;
		return false;
	}

	return true;
}

UMesh* UMeshManager::RetrieveMesh(FString meshName)
{
	auto itr = meshes.find(meshName);
	if (itr == meshes.end()) return nullptr;
	return itr->second;
}
