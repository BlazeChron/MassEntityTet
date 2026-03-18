// Fill out your copyright notice in the Description page of Project Settings.


#include "MassHitHelper.h"
#include "MassRepresentationSubsystem.h"
#include "Components/InstancedStaticMeshComponent.h"

bool UMassHitHelper::GetEntityFromHit(UPrimitiveComponent* HitComponent, int32 InstanceIndex, FMassEntityHandle& OutEntityHandle)
{
    UInstancedStaticMeshComponent* ISMComp = Cast<UInstancedStaticMeshComponent>(HitComponent);
    if (!ISMComp || InstanceIndex == INDEX_NONE) return false;

    UWorld* World = HitComponent->GetWorld();
    UMassRepresentationSubsystem* RepSubsystem = World ? World->GetSubsystem<UMassRepresentationSubsystem>() : nullptr;

    if (RepSubsystem)
    {
        // This internal mapping allows us to find the Entity from the Visual Instance
        auto Infos = RepSubsystem->GetMutableInstancedStaticMeshInfos();
    }

    return false;
}
