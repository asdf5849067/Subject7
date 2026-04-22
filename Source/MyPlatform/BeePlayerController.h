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

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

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