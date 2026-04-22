#include "Home.h"
#include "MyGameMode.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "PlayerBee.h"
#include "BeePlayerController.h"
#include <Kismet/GameplayStatics.h>

AHome::AHome()
{
	PrimaryActorTick.bCanEverTick = false;

	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	RootComponent = RootScene;

	SphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("HomeCollision"));
	SphereCollision->SetupAttachment(RootScene);
	SphereCollision->SetSphereRadius(150.0f);

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HomeMesh"));
	StaticMesh->SetupAttachment(RootScene);

	SphereCollision->OnComponentBeginOverlap.AddDynamic(this, &AHome::OnHomeOverlap);
}

void AHome::BeginPlay()
{
	Super::BeginPlay();
}

void AHome::OnHomeOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (APlayerBee* Bee = Cast<APlayerBee>(OtherActor))
	{
		float StoredAmount = Bee->GetCurrentHoney();

		if (StoredAmount > 0.0f)
		{
			//1. 먼저 집의 총 저장량을 증가.
			TotalStoredHoney = FMath::RoundToFloat(TotalStoredHoney + StoredAmount);

			//2. 플레이어의 꿀은 0으로
			Bee->AddHoney(-StoredAmount);

			//3. 화면에 현재 저장 상태를 출력
			if (GEngine)
			{
				FString ProgressMsg = FString::Printf(TEXT("Storing Honey. Current Storage : %d / %d"),
					FMath::FloorToInt(TotalStoredHoney), FMath::FloorToInt(ClearCondition));
				GEngine->AddOnScreenDebugMessage(1, 10.0f, FColor::Cyan, ProgressMsg);
			}

			//4. 저장된 양이 클리어 조건에 도달했는지 즉시 체크
			if (TotalStoredHoney >= ClearCondition)
			{
				//GameMode의 AdvanceWave() 호출
				if (AMyGameMode* GM = Cast<AMyGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
				{
					// 다음 웨이브를 위해 벌꿀 저장량 초기화
					TotalStoredHoney = 0.0f;
					GM->AdvanceWave();
				}
			}
		}
	}
}

void AHome::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}