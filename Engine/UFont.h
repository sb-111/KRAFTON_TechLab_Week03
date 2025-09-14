#pragma once
#include "stdafx.h"
#include "UObject.h"

struct CharacterInfo {
	float u;
	float v;
	float width;
	float height;
};
class UFont : public UObject
{
	DECLARE_UCLASS(UFont, UObject)
public:
	UFont();
	virtual ~UFont();
	// 텍스처 이미지를 불러와 Texture Resource와 TextureSRV에 저장합니다.
	bool LoadFromDDS(ID3D11Device* device, const wchar_t* fileName);

	ID3D11ShaderResourceView* GetTextureSRV() const { return TextureSRV; }
	int GetWidth() const { return TextureWidth; }
	int GetHeight() const { return TextureHeight; }

	
private:
	ID3D11Resource* Texture = nullptr;
	ID3D11ShaderResourceView* TextureSRV = nullptr;
	
	int TextureWidth = 0;
	int TextureHeight = 0;
	void Release();

};