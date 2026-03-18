// Fill out your copyright notice in the Description page of Project Settings.


#include "UMassEntityHitLibrary.h"

#include "MassRepresentationSubsystem.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/World.h"

// For damage fragment definition
#include "EnemyDamageMassProcessor.h"

FBlueprintMassEntityHandle UUMassEntityHitLibrary::GetMassEntityFromHit(const UObject* WorldContextObject, const FHitResult& Hit)
{
    FBlueprintMassEntityHandle Wrapper;
    UInstancedStaticMeshComponent* HitISMC = Cast<UInstancedStaticMeshComponent>(Hit.GetComponent());

    if (!HitISMC || !WorldContextObject) return Wrapper;

    UMassRepresentationSubsystem* RepSubsystem = WorldContextObject->GetWorld()->GetSubsystem<UMassRepresentationSubsystem>();
    if (!RepSubsystem) return Wrapper;

    // Use the const pointer from the documentation
    const FMassISMCSharedData* SharedData = RepSubsystem->GetISMCSharedDataForInstancedStaticMesh(HitISMC);

    if (SharedData)
    {
        for (const auto& Pair : SharedData->GetEntityPrimitiveToIdMap())
        {
            if (HitISMC->GetInstanceIndexForId(Pair.Value) == Hit.Item)
            {
                Wrapper.Handle = Pair.Key;
                Wrapper.bIsValid = Wrapper.Handle.IsValid();
                return Wrapper;
            }
        }
    }

    return Wrapper;
}

#include "MassEntitySubsystem.h"
#include "MassEntityManager.h"
#include "MassCommandBuffer.h"

void UUMassEntityHitLibrary::DestroyMassEntity(const UObject* WorldContextObject, FBlueprintMassEntityHandle EntityWrapper)
{
    // 1. Ensure handle and context are valid
    if (!EntityWrapper.Handle.IsValid() || !WorldContextObject) return;

    UWorld* World = WorldContextObject->GetWorld();
    UMassEntitySubsystem* EntitySubsystem = World ? World->GetSubsystem<UMassEntitySubsystem>() : nullptr;

    if (EntitySubsystem)
    {
        // 2. Access the EntityManager from the Subsystem
        const FMassEntityManager& EntityManager = EntitySubsystem->GetEntityManager();

        // 3. Use Defer() to get the system-managed Command Buffer
        // This is automatically processed at the next Sync Point
        FMassCommandBuffer& CommandBuffer = EntityManager.Defer();

        // 4. Queue the specific handle for destruction
        //CommandBuffer.DestroyEntity(EntityWrapper.Handle);

        // 4a. Queue the specific handle to add damage
        //CommandBuffer.AddFragment<FDamageFragment>(EntityWrapper.Handle);
        
        // 4b. Add a variable amount of damage
        FDamageFragment DamageData;
        DamageData.DamageAmount = 50.0f;
        // 2. Wrap it in a shared pointer of FInstancedStruct (required for this command)
        TSharedPtr<FInstancedStruct> FragmentInstance = MakeShared<FInstancedStruct>(FInstancedStruct::Make(DamageData));

        // 3. Push the command to add the fragment type and its values
        // This handles both the structural change and the data copy
        CommandBuffer.PushCommand<FMassCommandAddFragmentInstances>(EntityWrapper.Handle, FragmentInstance);
    }
}

