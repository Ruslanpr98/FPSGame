// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "ShooterUpdateLOSService.generated.h"


UCLASS()
class FPSGAME_API UShooterUpdateLOSService : public UBTService
{
	GENERATED_BODY()

public:
    UShooterUpdateLOSService();

protected:
    virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

public:
    UPROPERTY(EditAnywhere, Category="Blackboard")
    FBlackboardKeySelector Key_TargetActor;

    UPROPERTY(EditAnywhere, Category="Blackboard")
    FBlackboardKeySelector Key_HasLineOfSight;

    UPROPERTY(EditAnywhere, Category="Blackboard")
    FBlackboardKeySelector Key_LastKnownLocation;

    UPROPERTY(EditAnywhere, Category="Blackboard")
    FBlackboardKeySelector Key_CanAttack;
    
    UPROPERTY(EditAnywhere, Category="LOS")
    float MaxLOSDistance = 2500.0f;

    UPROPERTY(EditAnywhere, Category="LOS")
    float AcceptableZOffset = 50.0f; // if target isn't a pawn (fallback aim point)
	
};
