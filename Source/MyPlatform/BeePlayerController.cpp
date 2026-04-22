#include "BeePlayerController.h"
#include "PlayerBee.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Flower.h"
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
	if (auto* Bee = Cast<APlayerBee>(GetPawn())) Bee->MoveForward(Value);
}

void ABeePlayerController::MoveRight(float Value)
{
	if (auto* Bee = Cast<APlayerBee>(GetPawn())) Bee->MoveRight(Value);
}

void ABeePlayerController::MoveUp(float Value)
{
	if (auto* Bee = Cast<APlayerBee>(GetPawn())) Bee->MoveUp(Value);
}

void ABeePlayerController::LookUp(float Value)
{
	AddPitchInput(Value);
}

void ABeePlayerController::Turn(float Value)
{
	AddYawInput(Value);
}

void ABeePlayerController::OnGameOver()
{
	if (GameOverWidgetClass)
	{
		UUserWidget* GameOverUI = CreateWidget<UUserWidget>(this, GameOverWidgetClass);
		if (GameOverUI) GameOverUI->AddToViewport();
	}

	SetPause(true); // 게임 일시정지
	bShowMouseCursor = true; // 마우스 커서 활성화
	SetInputMode(FInputModeUIOnly()); // 입력을 UI로 제한
}

void ABeePlayerController::OnGameClear()
{
	if (GameClearWidgetClass)
	{
		UUserWidget* GameClearUI = CreateWidget<UUserWidget>(this, GameClearWidgetClass);
		if (GameClearUI)
		{
			GameClearUI->AddToViewport();

			// [변경됨] 위젯이 포커스를 가질 수 있도록 명시적으로 설정
			GameClearUI->SetIsFocusable(true);
		}
	}

	// [변경됨] 입력 모드 설정 시 어떤 위젯에 포커스를 줄지 명시 (더 확실한 조작 차단)
	FInputModeUIOnly InputMode;
	if (GameClearWidgetClass)
	{
		// 가장 최근에 생성된 위젯이 있다면 그 위젯에 포커스를 고정
		// (UIOnly 모드이므로 캐릭터 조작인 MoveForward 등은 무시됩니다)
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	}
	SetInputMode(InputMode);

	bShowMouseCursor = true;

	// [변경됨] 일시정지 호출 (이후 위젯이 버튼 클릭 등을 처리하려면 위젯의 'Tick' 설정이 켜져있어야 함)
	SetPause(true);
}