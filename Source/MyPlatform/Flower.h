#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Flower.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class MYPLATFORM_API AFlower : public AActor
{
    GENERATED_BODY()

public:
    AFlower();

    // 벌이 꿀을 가져갈 때 호출하는 함수
    float ExtractHoney(float Amount);
    // 벌이 초당 채집할 수 있는 양을 반환하는 함수
    FORCEINLINE float GetGatherRate() const { return GatherRate; }

protected:
    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* FlowerMesh;

    // 벌이 위에 앉을 수 있도록 하는 콜리전
    UPROPERTY(VisibleAnywhere, Category = "Components")
    UBoxComponent* LandingCollision;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flower Stats")
    float GatherRate;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flower Stats")
    float MaxHoneyInFlower;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flower Stats")
    float CurrentHoneyInFlower;
};