#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "EnemyHornet.generated.h"

class UCapsuleComponent;
class UArrowComponent;
class USkeletalMeshComponent;
class UFloatingPawnMovement;

UCLASS()
class MYPLATFORM_API AHornet : public APawn
{
	GENERATED_BODY()

public:
	AHornet();
	virtual void Tick(float DeltaTime) override;

	//AI 및 전투 설정
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float DetectionRange = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float ReturnDistance = 2000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float AttackRange = 150.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float DamageAmount = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AttackCooldown = 2.0f;

	// 순찰 관련 변수
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol")
	FVector StartLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol")
	float MoveSpeed = 150.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol")
	float MaxRange = 500.0f;

protected:
	virtual void BeginPlay() override;

	//컴포넌트 구조
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* RootScene;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UCapsuleComponent* CollisionComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UArrowComponent* ArrowComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USkeletalMeshComponent* MeshComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	UFloatingPawnMovement* MovementComp;

	UFUNCTION()
	void OnAttackOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

private:
	FVector SpawnLocation;
	bool bIsAttacking = false;
	float LastAttackTime = 0.0f;
	int32 PatrolIndex = 0;

	void DecideBehavior(float DeltaTime);
	void Patrol(float DeltaTime);
	void FollowPlayer(class APlayerBee* Target);
	void ReturnToSpawn();
	void AttackPlayer(class APlayerBee* Target);

	FTimerHandle AttackPauseTimerHandle;
	void EndAttackPause();
};