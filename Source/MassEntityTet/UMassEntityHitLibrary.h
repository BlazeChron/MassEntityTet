// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MassEntityTypes.h"
#include "UMassEntityHitLibrary.generated.h"


USTRUCT(BlueprintType)
struct FBlueprintMassEntityHandle
{
    GENERATED_BODY()

    // Store the actual handle for C++ use
    FMassEntityHandle Handle;

    // Helper to check validity in BP
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mass")
    bool bIsValid = false;
};

/*
USTRUCT()
struct FDamageFragment : public FMassFragment
{
    GENERATED_BODY()

    float DamageAmount = 10.0f;
};
*/

UCLASS()
class MASSENTITYTET_API UUMassEntityHitLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
    /** 
     * Extracts an FMassEntityHandle from a Line Trace Hit Result. 
     * Returns a valid handle if an InstancedStaticMesh managed by Mass was hit.
     */
    UFUNCTION(BlueprintCallable, Category = "Mass|Interaction", meta = (WorldContext = "WorldContextObject"))
    static FBlueprintMassEntityHandle GetMassEntityFromHit(const UObject* WorldContextObject, const FHitResult& Hit);
    
    UFUNCTION(BlueprintCallable, Category = "Mass")
    static void DestroyMassEntity(const UObject* WorldContextObject, FBlueprintMassEntityHandle EntityWrapper);
};

