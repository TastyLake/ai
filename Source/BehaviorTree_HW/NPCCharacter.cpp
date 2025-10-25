#include "NPCCharacter.h"
#include "BehaviorTree_HWCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"

ANPCCharacter::ANPCCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ANPCCharacter::BeginPlay()
{
    Super::BeginPlay();

    // Ищем цель
    AActor* FoundActor = UGameplayStatics::GetActorOfClass(GetWorld(), ABehaviorTree_HWCharacter::StaticClass());
    if (FoundActor)
    {
        TargetCharacter = Cast<ABehaviorTree_HWCharacter>(FoundActor);
    }

    // Базовая скорость
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void ANPCCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!TargetCharacter)
        return;

    FVector NPCPos = GetActorLocation();
    FVector TargetPos = TargetCharacter->GetActorLocation();

    // --- 1. Расстояние ---
    float Distance = FVector::Dist(NPCPos, TargetPos);

    // --- 2. Зона включения/выключения бега (гистерезис) ---
    const float RunStartDistance = RunDistance;       // напр. 1000
    const float RunStopDistance = RunDistance * 0.8f; // напр. 800

    // Если персонаж далеко — начинаем бежать
    if (!bIsRunning && Distance > RunStartDistance)
    {
        bIsRunning = true;
        GetCharacterMovement()->MaxWalkSpeed = RunSpeed;
        UE_LOG(LogTemp, Log, TEXT("➡️ NPC START RUNNING (%.0f)"), Distance);
    }
    // Если близко — переходим на шаг
    else if (bIsRunning && Distance < RunStopDistance)
    {
        bIsRunning = false;
        GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
        UE_LOG(LogTemp, Log, TEXT("⬅️ NPC STOP RUNNING (%.0f)"), Distance);
    }

    // --- 3. Поворот к цели ---
    FVector Direction = TargetPos - NPCPos;
    Direction.Z = 0;
    if (!Direction.IsNearlyZero())
    {
        FRotator TargetRotation = Direction.Rotation();
        FRotator SmoothRotation = FMath::RInterpTo(GetActorRotation(), TargetRotation, DeltaTime, 3.0f);
        SetActorRotation(SmoothRotation);
    }
    AddMovementInput(Direction, 1.0f);
    
}
