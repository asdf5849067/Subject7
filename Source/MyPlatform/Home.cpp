#include "Home.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "PlayerBee.h"
#include "BeePlayerController.h"
#include <Kismet/GameplayStatics.h>

AHome::AHome()
{
	PrimaryActorTick.bCanEverTick = false;

	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	RootComponent = RootScene;

	SphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("HomeCollision"));
	SphereCollision->SetupAttachment(RootScene);
	SphereCollision->SetSphereRadius(150.0f);

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HomeMesh"));
	StaticMesh->SetupAttachment(RootScene);

	SphereCollision->OnComponentBeginOverlap.AddDynamic(this, &AHome::OnHomeOverlap);
}

void AHome::BeginPlay()
{
	Super::BeginPlay();
}

void AHome::OnHomeOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (APlayerBee* Bee = Cast<APlayerBee>(OtherActor))
	{
		float StoredAmount = Bee->GetCurrentHoney();

		if (StoredAmount > 0.0f)
		{
			// [변경됨] 1. 먼저 집의 총 저장량을 증가시킵니다.
			TotalStoredHoney += StoredAmount;

			// [변경됨] 2. 플레이어의 꿀은 0으로 만듭니다. (벌 클래스의 AddHoney 함수 활용)
			Bee->AddHoney(-StoredAmount);

			// [변경됨] 3. 화면에 현재 저장 상태를 출력 (디버깅용)
			if (GEngine)
			{
				FString ProgressMsg = FString::Printf(TEXT("Storing Honey. Current Storage : %.1f / %.1f"), TotalStoredHoney, ClearCondition);
				GEngine->AddOnScreenDebugMessage(1, 10.0f, FColor::Cyan, ProgressMsg);
			}

			// [변경됨] 4. 저장된 양이 클리어 조건(100.0f)에 도달했는지 즉시 체크
			if (TotalStoredHoney >= ClearCondition)
			{
				if (ABeePlayerController* PC = Cast<ABeePlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0)))
				{
					// 즉시 게임 클리어 함수 호출
					PC->OnGameClear();

					if (GEngine)
					{
						GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("MISSION COMPLETE!"));
					}
				}
			}
		}
	}
}

void AHome::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}