// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "ShooterAIController.generated.h"

class UStateTreeAIComponent;
class UAIPerceptionComponent;
class UAISenseConfig_Sight;
class UAISenseConfig_Hearing;
class UBlackboardComponent;
class UBehaviorTree;
struct FAIStimulus;

DECLARE_DELEGATE_TwoParams(FShooterPerceptionUpdatedDelegate, AActor*, const FAIStimulus&);
DECLARE_DELEGATE_OneParam(FShooterPerceptionForgottenDelegate, AActor*);

/**
 *  Simple AI Controller for a first person shooter enemy
 */
UCLASS(abstract)
class FPSGAME_API AShooterAIController : public AAIController
{
	GENERATED_BODY()
	
	/** Runs the behavior StateTree for this NPC */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UStateTreeAIComponent* StateTreeAI;

	/** Detects other actors through sight, hearing and other senses */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UAIPerceptionComponent* AIPerception;

protected:

    /** Called when the AI perception component updates a perception on a given actor */
    UFUNCTION()
    void OnPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

    /** Called when the AI perception component forgets a given actor */
    UFUNCTION()
    void OnPerceptionForgotten(AActor* Actor);


    /** Team tag for pawn friend or foe identification */
    UPROPERTY(EditAnywhere, Category="Shooter")
    FName TeamTag = FName("Enemy");

    /** Enemy currently being targeted */
    TObjectPtr<AActor> TargetEnemy;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="AI|Blackboard")
    FName Key_TargetActor = "TargetActor";

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="AI|Blackboard")
    FName Key_HasLineOfSight = "HasLineOfSight";

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="AI|Blackboard")
    FName Key_LastKnownLocation = "LastKnownLocation";

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="AI|Blackboard")
    FName Key_AlertLevel = "AlertLevel";

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="AI|Blackboard")
    FName Key_SelfActor = "SelfActor";


    /** Pawn initialization */
    virtual void OnPossess(APawn* InPawn) override;

    virtual void BeginPlay() override;
    
    virtual void OnUnPossess() override;

    /** Called when the possessed pawn dies */
    UFUNCTION()
    void OnPawnDeath();

    
public:

    /** Constructor */
    AShooterAIController();

	/** Called when an AI perception has been updated. StateTree task delegate hook */
	FShooterPerceptionUpdatedDelegate OnShooterPerceptionUpdated;

	/** Called when an AI perception has been forgotten. StateTree task delegate hook */
	FShooterPerceptionForgottenDelegate OnShooterPerceptionForgotten;

    /** Sets the targeted enemy */
    void SetCurrentTarget(AActor* Target);

    /** Clears the targeted enemy */
    void ClearCurrentTarget();

    /** Returns the targeted enemy */
    AActor* GetCurrentTarget() const { return TargetEnemy; };

private:
    UPROPERTY(VisibleAnywhere, Category="AI")
    UAIPerceptionComponent* PerceptionComp = nullptr;

    UPROPERTY()
    UAISenseConfig_Sight* SightConfig = nullptr;

    UPROPERTY()
    UAISenseConfig_Hearing* HearingConfig = nullptr;

    
    UPROPERTY(EditDefaultsOnly, Category="AI")
    UBehaviorTree* BehaviorTreeAsset = nullptr;

    UPROPERTY(VisibleAnywhere, Category="AI")
    UBlackboardComponent* BlackboardComp = nullptr;
    
    
    void SetupPerception();
    
};
