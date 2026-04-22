#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameMode.generated.h"

UCLASS()
class MYPLATFORM_API AMyGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMyGameMode();

	//Tick 활성화
	virtual void Tick(float DeltaTime) override;
	virtual void BeginPlay() override;

	//웨이브 및 게임 흐름 관리 함수
	void StartWave();
	void AdvanceWave();
	void SpawnEntities();
	void LevelUp();

	//UI에서 접근할 수 있도록 Getter 제공
	UFUNCTION(BlueprintPure, Category = "Game Progress")
	int32 GetCurrentLevel() const { return CurrentLevel; }

	UFUNCTION(BlueprintPure, Category = "Game Progress")
	int32 GetCurrentWave() const { return CurrentWave; }

	UFUNCTION(BlueprintPure, Category = "Game Progress")
	float GetTimeRemaining() const { return WaveTimeRemaining; }

protected:
	//웨이브 및 레벨 상태
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Progress")
	int32 CurrentLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Progress")
	int32 CurrentWave = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Progress")
	float WaveTimeRemaining = 120.0f; //웨이브 시간제한 120초

	//스폰 관련 설정
UPROPERTY(EditAnywhere, Category = "Spawning")
    TSubclassOf<AActor> FlowerClass;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    TSubclassOf<APawn> EnemyClass;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    float MaxSpawnRadius = 4000.0f;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    float SafeZoneRadius = 1000.0f;

private:
	bool bIsGameOver = false;
};