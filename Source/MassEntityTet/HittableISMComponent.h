// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "HittableISMComponent.generated.h"

/**
 * 
 */
UCLASS()
class MASSENTITYTET_API UHittableISMComponent : public UInstancedStaticMeshComponent
{
	GENERATED_BODY()
public:

	// We override this to ensure Mass doesn't strip collision when it initializes
	virtual void OnRegister() override;	
};
