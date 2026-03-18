// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MassProcessor.h"
#include "MassEntityQuery.h"

#include "MassInstanceIdWriterProcessor.generated.h"

UCLASS()
class MASSENTITYTET_API UMassInstanceIdWriterProcessor : public UMassProcessor
{
    GENERATED_BODY()

public:

    UMassInstanceIdWriterProcessor();

protected:

    virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override;

private:

    FMassEntityQuery EntityQuery;
};