#include "PlayerBee.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Flower.h"
#include "BeePlayerController.h"

// Sets default values
APlayerBee::APlayerBee()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	HP = 20.0f;
	MaxHP = 20.0f;
	CurrentHoney = 0.0f;
	MaxHoney = 100.0f;
	BaseMoveSpeed = 600.0f;
	MoveSpeed = BaseMoveSpeed;

	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	RootComponent = RootScene;

	// 2. 콜리전을 루트 씬 아래에 부착
	CollisionComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("BeeCapsule"));
	CollisionComp->SetupAttachment(RootScene); // 루트에 부착
	CollisionComp->InitCapsuleSize(30.0f, 60.0f);
	CollisionComp->SetGenerateOverlapEvents(true);
	CollisionComp->SetCollisionProfileName(TEXT("Pawn"));

	// 3. 메시를 루트 씬 아래에 부착
	MeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("BeeMesh"));
	MeshComp->SetupAttachment(RootScene); // 루트에 부착

	// 4. 스프링 암을 루트 씬 아래에 부착
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("BeeSpringArm"));
	SpringArmComp->SetupAttachment(RootScene); // 루트에 부착
	SpringArmComp->bUsePawnControlRotation = false;

	// 5. 카메라는 스프링 암 아래에 부착
	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("BeeCamera"));
	CameraComp->SetupAttachment(SpringArmComp);

}

// Called when the game starts or when spawned
void APlayerBee::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		// 1. 에디터에서 설정한 스프링 암의 회전값
		FRotator EditorRotation = SpringArmComp->GetRelativeRotation();

		// 2. 컨트롤러의 각도/에디터 설정값 일치
		// 이걸 안 하면 기능을 켜는 순간 카메라는 다시 (0,0,0)을 바라봄
		PC->SetControlRotation(EditorRotation);

		// 3. 마우스 조작을 허용
		SpringArmComp->bUsePawnControlRotation = true;
	}
}

// Called every frame
void APlayerBee::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void APlayerBee::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void APlayerBee::AddHoney(float Amount)
{
	CurrentHoney = FMath::Clamp(CurrentHoney + Amount, 0.0f, MaxHoney);

	//꿀 보유량 변화에 따라 속도 업데이트 호출
	UpdateMovementSpeed();

	UE_LOG(LogTemp, Log, TEXT("Honey: %f / %f | Speed: %f"), CurrentHoney, MaxHoney, MoveSpeed);
}

void APlayerBee::MoveForward(float Value)
{
	if (Value != 0.0f && Controller)
	{
		// 1. 컨트롤러의 회전 방향을 가져옵니다.
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// 2. 그 방향의 앞쪽 벡터 계산
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// 3. 메시(또는 루트)가 이동 방향을 바라보는 기능
		SetActorRotation(YawRotation);

		AddActorWorldOffset(Direction * Value * MoveSpeed * GetWorld()->GetDeltaSeconds(), true);
	}
}

void APlayerBee::MoveRight(float Value)
{
	if (Value != 0.0f && Controller)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// 4. 그 방향의 오른쪽 벡터를 계산
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddActorWorldOffset(Direction * Value * MoveSpeed * GetWorld()->GetDeltaSeconds(), true);
	}
}

void APlayerBee::MoveUp(float Value)
{
	if (Value != 0.0f)
	{
		AddActorLocalOffset(FVector(0.0f, 0.0f, Value * MoveSpeed * GetWorld()->GetDeltaSeconds()), true);
	}
}

void APlayerBee::LookUp(float Value)
{
	AddControllerPitchInput(Value);
}

void APlayerBee::Turn(float Value)
{
	AddControllerYawInput(Value);
}

void APlayerBee::GatherHoney()
{
	CollisionComp->UpdateOverlaps();

	TArray<UPrimitiveComponent*> OverlappingComponents;
	CollisionComp->GetOverlappingComponents(OverlappingComponents);

	bIsGathering = false; // 기본적으로 false로 시작

	for (UPrimitiveComponent* Comp : OverlappingComponents)
	{
		if (Comp)
		{
			// 겹친 컴포넌트의 주인이 Flower인지 확인합니다.
			AFlower* Flower = Cast<AFlower>(Comp->GetOwner());

			// 꽃이 맞고, 그 컴포넌트가 우리가 설정한 LandingCollision인지 확인 (더 정밀한 판정)
			if (Flower)
			{
				bIsGathering = true;
				float DeltaTime = GetWorld()->GetDeltaSeconds();
				float AmountToTake = Flower->GetGatherRate() * DeltaTime;
				float TakenAmount = Flower->ExtractHoney(AmountToTake);
				AddHoney(TakenAmount);

				// UE_LOG(LogTemp, Log, TEXT("Gathering from: %s"), *Flower->GetName());
				break; // 한 번에 한 꽃에서만 채집
			}
		}
	}
}

float APlayerBee::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
	class AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	HP = FMath::Clamp(HP - ActualDamage, 0.0f, MaxHP);

	UE_LOG(LogTemp, Warning, TEXT("Bee Damaged! Remaining HP: %f"), HP);

	if (HP <= 0.0f)
	{
		if (ABeePlayerController* PC = Cast<ABeePlayerController>(GetController()))
		{
			PC->OnGameOver(); // 컨트롤러에 게임 오버 알림
		}
		UE_LOG(LogTemp, Error, TEXT("Bee is Dead!"));
	}

	return ActualDamage;
}

float APlayerBee::GetCurrentHoney()
{
	return CurrentHoney;
}

float APlayerBee::GetMaxHoney()
{
	return MaxHoney;
}

void APlayerBee::UpdateMovementSpeed()
{
	// 현재 비율 계산
	float HoneyRatio = CurrentHoney / MaxHoney;

	// KINDA_SMALL_NUMBER(0.0001f)를 사용하여 부동 소수점 오차 보정
	// 40%에 아주 미세하게 모자라도(예: 39.999%) 조건이 참이 되도록 설정
	if (HoneyRatio >= (0.7f - KINDA_SMALL_NUMBER))
	{
		// 70% 이상
		MoveSpeed = BaseMoveSpeed * 0.6f;
	}
	else if (HoneyRatio >= (0.4f - KINDA_SMALL_NUMBER))
	{
		// 40% 이상
		MoveSpeed = BaseMoveSpeed * 0.85f;
	}
	else
	{
		// 40% 미만
		MoveSpeed = BaseMoveSpeed;
	}
}