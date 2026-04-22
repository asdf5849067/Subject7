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
}

void AHornet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	DecideBehavior();
}

void AHornet::DecideBehavior()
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
		// [변경됨] 공격 사거리 안이면 멈추고 공격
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
		ReturnToSpawn();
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

	// [변경됨] 대상 방향으로의 단위 벡터 계산
	FVector Direction = (Target->GetActorLocation() - GetActorLocation()).GetSafeNormal();

	// 회전 처리: 진행 방향을 바라보게 함
	SetActorRotation(Direction.Rotation());

	// 공중 이동 입력
	AddMovementInput(Direction, 1.0f);
}

void AHornet::ReturnToSpawn()
{
	float DistanceFromHome = FVector::Dist(GetActorLocation(), SpawnLocation);

	// [변경됨] 충분히 가까워지면 이동 중지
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

	// [변경됨] 공격 중에는 이동 속도를 0으로 만들어 제자리에서 공격하는 느낌을 줌
	MovementComp->StopMovementImmediately();
	MovementComp->MaxSpeed = 0.0f;

	// 공격 후 경직 시간 (1.5초 후 다시 움직임)
	GetWorldTimerManager().SetTimer(AttackPauseTimerHandle, this, &AHornet::EndAttackPause, 1.5f, false);
}

void AHornet::EndAttackPause()
{
	bIsAttacking = false;
	// [변경됨] 다시 원래 속도로 복구
	MovementComp->MaxSpeed = 400.0f;
}