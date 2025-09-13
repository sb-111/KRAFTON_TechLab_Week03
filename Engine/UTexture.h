#pragma once
#include "stdafx.h"
#include "UObject.h"

class UTexture : public UObject
{
	DECLARE_UCLASS(UTexture, UObject)
public:
	UTexture();
	UTexture(ID3D11ShaderResourceView* textureSRV, ID3D11SamplerState* samplerState);
	virtual ~UTexture();
	bool LoadTexture(ID3D11Device* device, const wchar_t* fileName);
private:
	ID3D11Resource* Texture = nullptr;
	ID3D11ShaderResourceView* TextureSRV = nullptr;
	ID3D11SamplerState* SamplerState = nullptr;
	
	void Release();

};