#include "BeePlayerController.h"
#include "PlayerBee.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Flower.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"

void ABeePlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (DefaultMappingContext)
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	if (HUDWidgetClass)
	{
		CurrentHUD = CreateWidget<UUserWidget>(this, HUDWidgetClass);
		if (CurrentHUD)
		{
			CurrentHUD->AddToViewport();
		}
	}
}

void ABeePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABeePlayerController::EnhancedMove);
		EnhancedInputComponent->BindAction(FlyAction, ETriggerEvent::Triggered, this, &ABeePlayerController::EnhancedFly);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABeePlayerController::EnhancedLook);
		EnhancedInputComponent->BindAction(GatherAction, ETriggerEvent::Triggered, this, &ABeePlayerController::EnhancedGather);
	}
}

void ABeePlayerController::EnhancedMove(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();
	if (auto* Bee = Cast<APlayerBee>(GetPawn()))
	{
		Bee->MoveForward(MovementVector.Y);
		Bee->MoveRight(MovementVector.X);
	}
}

void ABeePlayerController::EnhancedFly(const FInputActionValue& Value)
{
	float FlyValue = Value.Get<float>();
	if (auto* Bee = Cast<APlayerBee>(GetPawn())) Bee->MoveUp(FlyValue);
}

void ABeePlayerController::EnhancedLook(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	AddYawInput(LookAxisVector.X);
	AddPitchInput(LookAxisVector.Y);
}

void ABeePlayerController::EnhancedGather()
{
	if (APlayerBee* Bee = Cast<APlayerBee>(GetPawn()))
	{
		Bee->GatherHoney();
	}
}

void ABeePlayerController::MoveForward(float Value)
{
	if (APlayerBee* Bee = Cast<APlayerBee>(GetPawn())) Bee->MoveForward(Value);
}

void ABeePlayerController::MoveRight(float Value)
{
	if (APlayerBee* Bee = Cast<APlayerBee>(GetPawn())) Bee->MoveRight(Value);
}

void ABeePlayerController::MoveUp(float Value)
{
	if (APlayerBee* Bee = Cast<APlayerBee>(GetPawn())) Bee->MoveUp(Value);
}

void ABeePlayerController::LookUp(float Value)
{
	if (APlayerBee* Bee = Cast<APlayerBee>(GetPawn())) AddPitchInput(Value);
}

void ABeePlayerController::Turn(float Value)
{
	if (APlayerBee* Bee = Cast<APlayerBee>(GetPawn())) AddYawInput(Value);
}

//게임 재시작 (현재 레벨 다시 열기)
void ABeePlayerController::RestartGame()
{
	SetPause(false);
	FString CurrentLevelName = UGameplayStatics::GetCurrentLevelName(GetWorld());
	UGameplayStatics::OpenLevel(GetWorld(), FName(*CurrentLevelName));
}

//메인 메뉴로 돌아가기
void ABeePlayerController::ReturnToMainMenu()
{
	SetPause(false);
	UGameplayStatics::OpenLevel(GetWorld(), TEXT("MainMenuLevel"));
}

//게임 종료
void ABeePlayerController::QuitGame()
{
	UKismetSystemLibrary::QuitGame(GetWorld(), this, EQuitPreference::Quit, false);
}

//OnGameOver 시 마우스 커서 및 입력 모드 설정 강화
void ABeePlayerController::OnGameOver()
{
	if (GameOverWidgetClass)
	{
		UUserWidget* GameOverUI = CreateWidget<UUserWidget>(this, GameOverWidgetClass);
		if (GameOverUI) GameOverUI->AddToViewport();
	}

	SetPause(true);
	bShowMouseCursor = true;
	FInputModeUIOnly UIInputMode;
	SetInputMode(UIInputMode);
}

//OnGameClear 시 로직
void ABeePlayerController::OnGameClear()
{
	if (GameClearWidgetClass)
	{
		UUserWidget* GameClearUI = CreateWidget<UUserWidget>(this, GameClearWidgetClass);
		if (GameClearUI) GameClearUI->AddToViewport();
	}

	SetPause(true);
	bShowMouseCursor = true;
	SetInputMode(FInputModeUIOnly());
}