#pragma once
#include "stdafx.h"
#include "UFont.h"
#include "USceneComponent.h"
#include "UClass.h"
#include "URenderer.h"
#include "UPrimitiveComponent.h"

class UFontQuadComponent : public UPrimitiveComponent
{
	DECLARE_UCLASS(UFontQuadComponent, UPrimitiveComponent)
	
protected:
	UFont* Font; // 텍스처링

public:
	//void Initialize(URenderer* renderer, UFont* font);
	void Draw(URenderer& renderer) override;
	//void SetFont(UFont* font);
};
