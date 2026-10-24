// Fill out your copyright notice in the Description page of Project Settings.


#include "Variant_Shooter/AI/Services/ShooterUpdateLOSService.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UShooterUpdateLOSService::UShooterUpdateLOSService() {
    bNotifyTick = true;
    Interval = 0.5f;
    RandomDeviation = 0.1f;

    NodeName = "Update LOS";
}

static FVector GetBestViewLocation(AActor* Actor, float FallbackZOffset)
{
    if (!Actor)
        return FVector::ZeroVector;
    
    if (APawn* Pawn = Cast<APawn>(Actor))
        return Pawn->GetPawnViewLocation();
    
    const FVector Loc = Actor->GetActorLocation();
    return Loc + FVector(0.f, 0.f, FallbackZOffset);
}

void UShooterUpdateLOSService::TickNode(UBehaviorTreeComponent &OwnerComp, uint8 *NodeMemory, float DeltaSeconds) {
    Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!BB)
		return;

	AAIController* AI = OwnerComp.GetAIOwner();
	if (!AI)
		return;

	APawn* SelfPawn = AI->GetPawn();
	if (!SelfPawn)
		return;

	// Safety: if keys weren't assigned on BT node, do nothing (prevents weird crashes)
	if (Key_TargetActor.SelectedKeyName.IsNone() ||
		Key_HasLineOfSight.SelectedKeyName.IsNone() ||
		Key_LastKnownLocation.SelectedKeyName.IsNone() ||
		Key_CanAttack.SelectedKeyName.IsNone())
	{
		return;
	}

	AActor* TargetActor = Cast<AActor>(BB->GetValueAsObject(Key_TargetActor.SelectedKeyName));
	if (!IsValid(TargetActor))
	{
		BB->SetValueAsBool(Key_HasLineOfSight.SelectedKeyName, false);
		BB->SetValueAsBool(Key_CanAttack.SelectedKeyName, false);
		return;
	}

	UWorld* World = SelfPawn->GetWorld();
	if (!World)
		return;

	const FVector Start = GetBestViewLocation(SelfPawn, AcceptableZOffset);
	const FVector End   = GetBestViewLocation(TargetActor, AcceptableZOffset);

	const float DistSq = FVector::DistSquared(Start, End);
	if (DistSq > MaxLOSDistance * MaxLOSDistance)
	{
		BB->SetValueAsBool(Key_HasLineOfSight.SelectedKeyName, false);
		BB->SetValueAsBool(Key_CanAttack.SelectedKeyName, false);
		return;
	}

	FHitResult Hit;
	FCollisionQueryParams Params(FName(TEXT("UpdateLOS")), true);
	Params.AddIgnoredActor(SelfPawn);

	const bool bHit = World->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

	bool bHasLOS = false;
	if (!bHit)
	{
		// Nothing blocks the ray
		bHasLOS = true;
	}
	else
	{
		// If first hit is the target, LOS is true
		bHasLOS = (Hit.GetActor() == TargetActor);
	}

	BB->SetValueAsBool(Key_HasLineOfSight.SelectedKeyName, bHasLOS);

	// For now: CanAttack == HasLOS (later you can add cooldown/distance/FOV etc.)
	BB->SetValueAsBool(Key_CanAttack.SelectedKeyName, bHasLOS);

	// Update last known only when we truly see the target
	if (bHasLOS)
	{
		BB->SetValueAsVector(Key_LastKnownLocation.SelectedKeyName, TargetActor->GetActorLocation());
	}
}