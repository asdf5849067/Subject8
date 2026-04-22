#include "Flower.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"

AFlower::AFlower()
{
    PrimaryActorTick.bCanEverTick = false;

    // 루트 컴포넌트
    FlowerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FlowerMesh"));
    RootComponent = FlowerMesh;

    // 착륙용 콜리전 설정
    LandingCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("LandingCollision"));
    LandingCollision->SetupAttachment(RootComponent);

    LandingCollision->SetGenerateOverlapEvents(true);
    LandingCollision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    LandingCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    // 꽃 위에 배치 (에디터에서 조정)
    LandingCollision->SetBoxExtent(FVector(50.f, 50.f, 10.f));
    LandingCollision->SetRelativeLocation(FVector(0.f, 0.f, 50.f));

    MaxHoneyInFlower = 10.0f;
    CurrentHoneyInFlower = MaxHoneyInFlower;
    GatherRate = 2.0f;
}

float AFlower::ExtractHoney(float Amount)
{
    float ActualAmount = FMath::Min(CurrentHoneyInFlower, Amount);
    CurrentHoneyInFlower -= ActualAmount;

    // 꿀이 다 떨어졌을 때 제거
    if (CurrentHoneyInFlower <= 0.0f)
    {
        Destroy();
    }

    return ActualAmount;
}