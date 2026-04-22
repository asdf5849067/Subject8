#include "MyGameMode.h"
#include "PlayerBee.h"
#include "MyGameInstance.h"
#include "BeePlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "NavigationSystem.h" // 적 스폰 시 맵 내부인지 확인용

AMyGameMode::AMyGameMode()
{
	DefaultPawnClass = APlayerBee::StaticClass();
	PlayerControllerClass = ABeePlayerController::StaticClass();

	//Tick 활성화
	PrimaryActorTick.bCanEverTick = true;
}

//BeginPlay 오버라이드
void AMyGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (UMyGameInstance* GI = Cast<UMyGameInstance>(GetGameInstance()))
	{
		CurrentLevel = GI->CurrentLevel;
	}

	StartWave();
}

//제한 시간 구현
void AMyGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsGameOver && WaveTimeRemaining > 0.0f)
	{
		WaveTimeRemaining -= DeltaTime;
		if (WaveTimeRemaining <= 0.0f)
		{
			WaveTimeRemaining = 0.0f;
			bIsGameOver = true;
			if (ABeePlayerController* PC = Cast<ABeePlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0)))
			{
				PC->OnGameOver();
			}
		}
	}
}

//웨이브 시작 및 스폰
void AMyGameMode::StartWave()
{
	// 기존 적 및 꽃 제거 (새 웨이브 시작 시 맵 초기화)
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), FlowerClass, FoundActors);
	for (AActor* Actor : FoundActors) Actor->Destroy();

	UGameplayStatics::GetAllActorsOfClass(GetWorld(), EnemyClass, FoundActors);
	for (AActor* Actor : FoundActors) Actor->Destroy();

	WaveTimeRemaining = 120.0f;

	// 알림 출력
	if (GEngine)
	{
		FString WaveMsg = FString::Printf(TEXT("Level %d - Wave %d Start!"), CurrentLevel, CurrentWave);
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, WaveMsg);
	}

	SpawnEntities();
}

//스폰 로직 구현
void AMyGameMode::SpawnEntities()
{
	if (!FlowerClass || !EnemyClass) return;

	int32 FlowerCount = 0;
	int32 EnemyCount = 0;

	// 같은 Level 내의 모든 Wave는 동일한 난이도
	switch (CurrentLevel)
	{
	case 1:
		FlowerCount = 15;
		EnemyCount = 10;
		break;
	case 2:
		FlowerCount = 12;
		EnemyCount = 15;
		break;
	case 3:
		FlowerCount = 10;
		EnemyCount = 20;
		break;
	default:
		FlowerCount = 10;
		EnemyCount = 20;
		break;
	}

	FVector StartLoc = FVector::ZeroVector;
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
	{
		if (PC->GetPawn()) StartLoc = PC->GetPawn()->GetActorLocation();
	}

	//꽃 스폰 로직
	for (int i = 0; i < FlowerCount; ++i)
	{
		FVector RandomDir = FMath::VRand();
		RandomDir.Z = 0.0f;
		float RandomDist = FMath::FRandRange(0.0f, MaxSpawnRadius);
		FVector SpawnLoc = StartLoc + (RandomDir * RandomDist);

		// 하늘에서 땅 바닥 방향으로 LineTrace 실행
		FHitResult Hit;
		FVector TraceStart(SpawnLoc.X, SpawnLoc.Y, 10000.0f); // 충분히 높은 곳
		FVector TraceEnd(SpawnLoc.X, SpawnLoc.Y, -10000.0f); // 충분히 낮은 곳

		// 지형(Landscape)에 충돌하면 그 높이(Z)를 가져옴
		if (GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_Visibility))
		{
			SpawnLoc.Z = Hit.ImpactPoint.Z;
		}
		else
		{
			SpawnLoc.Z = 0.0f; // 충돌 실패 시 기본값
		}

		GetWorld()->SpawnActor<AActor>(FlowerClass, SpawnLoc, FRotator::ZeroRotator);
	}

	//적 스폰 로직
	for (int i = 0; i < EnemyCount; ++i)
	{
		FVector RandomDir = FMath::VRand();
		RandomDir.Z = 0.0f;
		float RandomDist = FMath::FRandRange(SafeZoneRadius, MaxSpawnRadius);
		FVector SpawnLoc = StartLoc + (RandomDir * RandomDist);

		//땅 높이를 확인
		FHitResult Hit;
		FVector TraceStart(SpawnLoc.X, SpawnLoc.Y, 10000.0f);
		FVector TraceEnd(SpawnLoc.X, SpawnLoc.Y, -10000.0f);
		float GroundZ = 0.0f;

		if (GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_Visibility))
		{
			GroundZ = Hit.ImpactPoint.Z;
		}

		// 지형 높이 + 10부터 최대 2500 사이의 랜덤한 높이에 스폰
		SpawnLoc.Z = FMath::FRandRange(GroundZ + 10.0f, 2500.0f);

		GetWorld()->SpawnActor<APawn>(EnemyClass, SpawnLoc, FRotator::ZeroRotator);
	}
}

//클리어 시 웨이브 상승
void AMyGameMode::AdvanceWave()
{
	CurrentWave++;
	if (CurrentWave > 3)
	{
		LevelUp(); //웨이브 3을 넘기면 레벨업
	}
	else
	{
		StartWave(); //맵 변경 없이 웨이브 재시작
	}
}

//맵 전환
void AMyGameMode::LevelUp()
{
	//다음 레벨 설정을 GameInstance에 저장
	if (UMyGameInstance* GI = Cast<UMyGameInstance>(GetGameInstance()))
	{
		GI->CurrentLevel++;

		if (GI->CurrentLevel > 3)
		{
			//게임 클리어 처리 (3레벨 종료 후)
			if (ABeePlayerController* PC = Cast<ABeePlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0)))
			{
				PC->OnGameClear();
			}
			//다음 게임을 위해 레벨 정보 초기화
			GI->CurrentLevel = 1;
		}
		else
		{
			WaveTimeRemaining = 120.0f;

			//현재 맵을 재로딩 (모든 액터 및 상태 초기화)
			FString CurrentLevelName = UGameplayStatics::GetCurrentLevelName(GetWorld());
			UGameplayStatics::OpenLevel(GetWorld(), FName(*CurrentLevelName));
		}
	}
}