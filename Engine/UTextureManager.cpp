#include "stdafx.h"
#include "UTextureManager.h"

IMPLEMENT_UCLASS(UTextureManager, UEngineSubsystem)
UTextureManager::UTextureManager()
{
}

UTextureManager::~UTextureManager()
{
    Release();
}

bool UTextureManager::Initialize(URenderer* renderer)
{
    if (!renderer) return false;
 
    const FString textureFileName = "test.dds";
    const FString textureFilePath = "../Textures/" + textureFileName;
    
    std::wstring path_ws(textureFilePath.begin(), textureFilePath.end());

    UFont* texture = new UFont();
    if (texture->LoadFromDDS(renderer->GetDevice(), path_ws.c_str()))
    {
        Textures[textureFileName] = texture;
    }
    else
    {
        delete texture;
        return false;
    }

    return true;
}

UFont* UTextureManager::GetTexture(const FString& textureFileName)
{
    auto it = Textures.find(textureFileName);
    if (it != Textures.end())
    {
        // 찾아서 있으면 UTexture* 반환
        return it->second;
    }
    return nullptr;
}

void UTextureManager::Release()
{
    for (auto& pair : Textures)
    {
        delete pair.second;
    }
    Textures.clear();
}
