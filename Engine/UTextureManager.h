#pragma once
#include "stdafx.h"
#include "URenderer.h"
#include "UEngineSubsystem.h"
#include "UFont.h" 

class UTextureManager : public UEngineSubsystem
{
	DECLARE_UCLASS(UTextureManager, UEngineSubsystem)

public:
	UTextureManager();
	~UTextureManager();

	// 모든 텍스처를 로드하여 UTexture TMap에 저장합니다.
	// (현재는 하나의 텍스처만 가져옵니다)
	bool Initialize(URenderer* renderer);

	// 원하는 UTexture 포인터를 반환합니다.
	UFont * GetTexture(const FString & textureFileName);

private:
	TMap<FString, UFont*> Textures;
	
	// 모든 UTexture를 해제합니다.
	void Release();
};