// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MyGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class MYPLATFORM_API UMyGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	//맵이 재로딩되어도 유지될 현재 레벨 정보
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameProgress")
	int32 CurrentLevel = 1;
};
