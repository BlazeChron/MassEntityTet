// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MassHitHelper.generated.h"

/**
 * 
 */
UCLASS()
class MASSENTITYTET_API UMassHitHelper : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION()
	static bool GetEntityFromHit(UPrimitiveComponent* HitComponent, int32 InstanceIndex, FMassEntityHandle& OutEntityHandle);
};
