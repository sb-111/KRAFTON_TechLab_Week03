#include "stdafx.h"
#include "UObject.h"
#include "UClass.h"

IMPLEMENT_ROOT_UCLASS(UObject)

UObject::UObject(FName InName)
	: Name(MakeUniqueObjectName(InName))
{
    UUID = UEngineStatics::GenUUID();

    // 방법 1: 빠른 추가 - 재사용 인덱스 우선 사용
    if (!FreeIndices.empty())
    {
        // 삭제된 슬롯 재사용 (O(1))
        InternalIndex = FreeIndices.back();
        FreeIndices.pop_back();
        GUObjectArray[InternalIndex] = this;
    }
    else
    {
        // 새 슬롯 할당 (O(1) amortized)
        InternalIndex = NextFreshIndex++;
        GUObjectArray.push_back(this);
    }
}

UObject::~UObject()
{
    // 방법 1: 빠른 삭제 - nullptr 마킹 + 인덱스 재사용 큐에 추가
    if (InternalIndex < GUObjectArray.size() && GUObjectArray[InternalIndex] == this)
    {
        GUObjectArray[InternalIndex] = nullptr;  // O(1)
        FreeIndices.push_back(InternalIndex);    // O(1)
    }
}

FName UObject::MakeUniqueObjectName(FName BaseName)
{
	// 1. BaseName이 "None"이면 클래스 이름으로 대체
    if (BaseName == FName::GetNone())
    {
        if (UClass* Class = GetClass())
        {
			// Class->GetUClassName()이 비어있지 않으면 그걸로, 비어있으면 "UObject"로
            const FString& ClassName = Class->GetUClassName();
            BaseName = ClassName.empty() ? FName("UObject") : FName(ClassName);
        }
        else
        {
            // 등록 초기 단계 등에서 GetClass()가 아직 nullptr일 수 있음
            BaseName = FName("UObject");
        }
    }

    FName DesiredName = BaseName;
    int32 Suffix = 0;

    // 2. 이름이 중복되는지 검사
    do
    {
        FString NewNameStr = BaseName.ToString() + "_" + std::to_string(Suffix++);
        DesiredName = NewNameStr;
    } while (IsNameTaken(DesiredName));

    return DesiredName;
}

bool UObject::IsNameTaken(FName NameToCheck)
{
    // 전역 객체 배열을 순회하며 NameToCheck와 이름이 같은 객체가 있는지 확인
    for (UObject* Obj : GUObjectArray)
    {
        if (Obj && Obj->Name == NameToCheck)
        {
            return true;
        }
    }

    return false;
}
