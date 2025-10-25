// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "BehaviorTree_HWCharacter.h"
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NPCCharacter.generated.h"

UCLASS()
class BEHAVIORTREE_HW_API ANPCCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ANPCCharacter();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float WalkSpeed = 100.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float RunSpeed = 300.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
    float RunDistance = 600.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
    bool bIsRunning = false;

    // 🔹 Просто указатель — forward declaration достаточно
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
    ABehaviorTree_HWCharacter* TargetCharacter;

public:
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "AI")
    bool IsRunning() const { return bIsRunning; }
};
