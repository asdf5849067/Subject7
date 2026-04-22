#include "MyGameMode.h"
#include "PlayerBee.h"
#include "BeePlayerController.h"

ABeeGameMode::ABeeGameMode()
{
	// 기본 폰 클래스를 PlayerBee로 설정
	DefaultPawnClass = APlayerBee::StaticClass();

	// 기본 컨트롤러 클래스를 BeePlayerController로 설정
	PlayerControllerClass = ABeePlayerController::StaticClass();
}