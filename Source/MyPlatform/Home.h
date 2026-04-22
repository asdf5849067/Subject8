#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Home.generated.h"

class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class MYPLATFORM_API AHome : public AActor
{
	GENERATED_BODY()

public:
	AHome();
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintPure, Category = "Status")
	float GetStoredHoney() const { return TotalStoredHoney; }

	UFUNCTION(BlueprintPure, Category = "Status")
	float GetMaxStorage() const { return ClearCondition; }

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* RootScene;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* SphereCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* StaticMesh;

	UFUNCTION()
	void OnHomeOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(VisibleAnywhere, Category = "Status")
	float TotalStoredHoney = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Status")
	float ClearCondition = 100.0f;
};