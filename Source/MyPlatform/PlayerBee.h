#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "PlayerBee.generated.h"

class UCapsuleComponent;
class USpringArmComponent;
class UCameraComponent;
class USkeletalMeshComponent;

UCLASS()
class MYPLATFORM_API APlayerBee : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	APlayerBee();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// 채집 상태 확인을 위한 Getter
	UFUNCTION(BlueprintPure, Category = "Status")
	bool GetIsGathering() const { return bIsGathering; }

	//UI 바인딩을 위한 BlueprintPure Getter
	UFUNCTION(BlueprintPure, Category = "Status")
	float GetHealth() const { return HP; }

	UFUNCTION(BlueprintPure, Category = "Status")
	float GetMaxHealth() const { return MaxHP; }

	UFUNCTION(BlueprintPure, Category = "Status")
	float GetCurrentHoney() const { return CurrentHoney; }

	UFUNCTION(BlueprintPure, Category = "Status")
	float GetMaxHoney() const { return MaxHoney; }

	// 언리얼 기본 데미지 함수 오버라이드
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
		class AController* EventInstigator, AActor* DamageCauser) override;

	void AddHoney(float Amount);
	void UpdateMovementSpeed();
	void MoveForward(float Value);
	void MoveRight(float Value);
	void MoveUp(float Value);
	void LookUp(float Value);
	void Turn(float Value);
	void GatherHoney();
	float GetCurrentHoney();
	float GetMaxHoney();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* RootScene;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UCapsuleComponent* CollisionComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USkeletalMeshComponent* MeshComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArmComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* CameraComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float BaseMoveSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MoveSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Status")
	float HP;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Status")
	float MaxHP;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Status")
	float CurrentHoney;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Status")
	float MaxHoney;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Status")
	bool bIsGathering = false;
};