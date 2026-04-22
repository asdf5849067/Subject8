#pragma once

#include "InputActionValue.h"
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BeePlayerController.generated.h"

class UInputMappingContext;
class UInputAction;

UCLASS()
class MYPLATFORM_API ABeePlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	void OnGameOver();
	void OnGameClear();

	//UI 버튼에서 호출할 기능들
	UFUNCTION(BlueprintCallable, Category = "GameControl")
	void RestartGame();

	UFUNCTION(BlueprintCallable, Category = "GameControl")
	void ReturnToMainMenu();

	UFUNCTION(BlueprintCallable, Category = "GameControl")
	void QuitGame();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	//메인 메뉴 UI 클래스
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> MainMenuWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputMappingContext* DefaultMappingContext;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* MoveAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* FlyAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* LookAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* GatherAction;
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> HUDWidgetClass;
	UPROPERTY()
	UUserWidget* CurrentHUD;
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> GameOverWidgetClass;
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> GameClearWidgetClass;

	void EnhancedMove(const FInputActionValue& Value);
	void EnhancedFly(const FInputActionValue& Value);
	void EnhancedLook(const FInputActionValue& Value);
	void EnhancedGather();

	void MoveForward(float Value);
	void MoveRight(float Value);
	void MoveUp(float Value);
	void LookUp(float Value);
	void Turn(float Value);
};