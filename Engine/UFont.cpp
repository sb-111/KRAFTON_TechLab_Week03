#include "stdafx.h"
#include "UFont.h"
#include "UClass.h"
#include "UFont.h"

IMPLEMENT_UCLASS(UFont, UObject)

UFont::UFont()
{
}

UFont::~UFont()
{
	Release();
}

bool UFont::LoadFromDDS(ID3D11Device* device, const wchar_t* fileName)
{
	HRESULT hr = DirectX::CreateDDSTextureFromFile(device, fileName, &Texture, &TextureSRV);
	if(FAILED(hr))
	{
		return false;
	}
	return true;
}

void UFont::Release()
{
	if (TextureSRV)
	{
		TextureSRV->Release();
		TextureSRV = nullptr;
	}
}
