#include "stdafx.h"
#include "UTexture.h"
#include "UClass.h"

IMPLEMENT_UCLASS(UTexture, UObject)

UTexture::UTexture()
{
}

UTexture::UTexture(ID3D11ShaderResourceView* textureSRV, ID3D11SamplerState* samplerState)
	: TextureSRV(textureSRV), SamplerState(samplerState)
{
}

UTexture::~UTexture()
{
	Release();
}

bool UTexture::LoadTexture(ID3D11Device* device, const wchar_t* fileName)
{
	HRESULT hr = DirectX::CreateDDSTextureFromFile(device, fileName, &Texture, &TextureSRV);
	if(FAILED(hr))
	{
		return false;
	}
	return true;
}

void UTexture::Release()
{
	if (TextureSRV)
	{
		TextureSRV->Release();
		TextureSRV = nullptr;
	}
	if (SamplerState)
	{
		SamplerState->Release();
		SamplerState = nullptr;
	}
}
