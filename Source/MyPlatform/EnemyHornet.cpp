#include "EnemyHornet.h"
#include "PlayerBee.h"
#include "Components/CapsuleComponent.h"
#include "Components/ArrowComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Kismet/GameplayStatics.h"
#include "AIController.h"

AHornet::AHornet()
{
	PrimaryActorTick.bCanEverTick = true;

	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	RootComponent = RootScene;

	CollisionComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("HornetCapsule"));
	CollisionComp->SetupAttachment(RootScene);
	CollisionComp->InitCapsuleSize(40.f, 80.f);
	CollisionComp->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &AHornet::OnAttackOverlap);

	ArrowComp = CreateDefaultSubobject<UArrowComponent>(TEXT("ForwardArrow"));
	ArrowComp->SetupAttachment(RootScene);

	MeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("HornetMesh"));
	MeshComp->SetupAttachment(RootScene);

	MovementComp = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("MovementComp"));
	MovementComp->MaxSpeed = 400.0f;

	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void AHornet::BeginPlay()
{
	Super::BeginPlay();
	SpawnLocation = GetActorLocation();
	StartLocation = SpawnLocation;
}

void AHornet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	DecideBehavior(DeltaTime);
}

void AHornet::DecideBehavior(float DeltaTime)
{
	APlayerBee* Player = Cast<APlayerBee>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (!Player || bIsAttacking) return;

	float DistanceToPlayer = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
	float DistanceFromHome = FVector::Dist(GetActorLocation(), SpawnLocation);

	// 1순위: 복귀 조건 (채집 중이거나 너무 멀 때)
	if (Player->GetIsGathering() || DistanceFromHome > ReturnDistance)
	{
		ReturnToSpawn();
		return;
	}

	// 2순위: 추적 및 공격
	if (DistanceToPlayer <= DetectionRange)
	{
		if (DistanceToPlayer <= AttackRange)
		{
			if (GetWorld()->GetTimeSeconds() - LastAttackTime > AttackCooldown)
			{
				AttackPlayer(Player);
			}
		}
		else
		{
			FollowPlayer(Player);
		}
	}
	else
	{
		//플레이어가 감지 범위 밖에 있으면 순찰 시작
		Patrol(DeltaTime);
	}
}

void AHornet::Patrol(float DeltaTime)
{
	if (bIsAttacking) return;

	//MaxRange를 기준으로 사각형 궤적의 4개 목표 지점(꼭짓점) 설정
	FVector TargetLocation = StartLocation;
	switch (PatrolIndex)
	{
	case 0: TargetLocation = StartLocation; break;
	case 1: TargetLocation = StartLocation + FVector(MaxRange, 0.0f, 0.0f); break;
	case 2: TargetLocation = StartLocation + FVector(MaxRange, MaxRange, 0.0f); break;
	case 3: TargetLocation = StartLocation + FVector(0.0f, MaxRange, 0.0f); break;
	}

	FVector CurrentLocation = GetActorLocation();
	float DistanceToTarget = FVector::Dist(CurrentLocation, TargetLocation);

	// 목표 지점에 거의 도달하면 다음 목표(방향)로 인덱스 변경
	if (DistanceToTarget <= 10.0f)
	{
		PatrolIndex = (PatrolIndex + 1) % 4;
	}
	else
	{
		//위치를 변경하여 이동
		FVector Direction = (TargetLocation - CurrentLocation).GetSafeNormal();
		FVector NewLocation = CurrentLocation + (Direction * MoveSpeed * DeltaTime);
		SetActorLocation(NewLocation);

		//방향을 바꿀 때 앞을 바라보게 회전
		FRotator TargetRot = Direction.Rotation();
		FRotator CurrentRot = GetActorRotation();

		// RInterpConstantTo를 사용해 부드럽게 회전값 계산 (초당 180도 회전 기준)
		FRotator InterpolatedRot = FMath::RInterpConstantTo(CurrentRot, TargetRot, DeltaTime, 180.0f);

		FRotator DeltaRot = (InterpolatedRot - CurrentRot).GetNormalized();
		AddActorLocalRotation(DeltaRot);
	}
}

void AHornet::OnAttackOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (APlayerBee* Player = Cast<APlayerBee>(OtherActor))
	{
		// 쿨타임과 공격 상태를 확인한 뒤 데미지 부여
		if (GetWorld()->GetTimeSeconds() - LastAttackTime > AttackCooldown && !bIsAttacking)
		{
			AttackPlayer(Player);
		}
	}
}

void AHornet::FollowPlayer(APlayerBee* Target)
{
	if (bIsAttacking) return;

	//대상 방향으로의 단위 벡터 계산
	FVector Direction = (Target->GetActorLocation() - GetActorLocation()).GetSafeNormal();

	// 회전 처리: 진행 방향을 바라보게 함
	SetActorRotation(Direction.Rotation());

	// 공중 이동 입력
	AddMovementInput(Direction, 1.0f);
}

void AHornet::ReturnToSpawn()
{
	float DistanceFromHome = FVector::Dist(GetActorLocation(), SpawnLocation);

	//충분히 가까워지면 이동 중지
	if (DistanceFromHome > 50.0f)
	{
		FVector Direction = (SpawnLocation - GetActorLocation()).GetSafeNormal();
		SetActorRotation(Direction.Rotation());
		AddMovementInput(Direction, 1.0f);
	}
}

void AHornet::AttackPlayer(APlayerBee* Target)
{
	bIsAttacking = true;
	LastAttackTime = GetWorld()->GetTimeSeconds();

	// 데미지 입힘
	UGameplayStatics::ApplyDamage(Target, DamageAmount, GetController(), this, UDamageType::StaticClass());

	//공격 중에는 이동 속도를 0으로 만들어 제자리에서 공격하는 느낌을 줌
	MovementComp->StopMovementImmediately();
	MovementComp->MaxSpeed = 0.0f;

	// 공격 후 경직 시간 (1.5초 후 다시 움직임)
	GetWorldTimerManager().SetTimer(AttackPauseTimerHandle, this, &AHornet::EndAttackPause, 1.5f, false);
}

void AHornet::EndAttackPause()
{
	bIsAttacking = false;
	//다시 원래 속도로 복구
	MovementComp->MaxSpeed = 400.0f;
}