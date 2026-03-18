// Fill out your copyright notice in the Description page of Project Settings.


#include "MassInstanceIdWriterProcessor.h"
#include "MassCommonFragments.h"
#include "MassRepresentationFragments.h"


UMassInstanceIdWriterProcessor::UMassInstanceIdWriterProcessor()
{
    //ExecutionFlags = (int32)EProcessorExecutionFlags::All;

    //EntityQuery.RegisterWithProcessor(*this);

    //EntityQuery.AddRequirement<FMassRepresentationFragment>(EMassFragmentAccess::ReadOnly);
}

void UMassInstanceIdWriterProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
    EntityQuery.ForEachEntityChunk(EntityManager, Context, [](FMassExecutionContext& Context)
        {
            const TConstArrayView<FMassRepresentationFragment> RepFragments =
                Context.GetFragmentView<FMassRepresentationFragment>();

            for (int32 i = 0; i < Context.GetNumEntities(); i++)
            {
                const FMassRepresentationFragment& Rep = RepFragments[i];

                if (Rep.CurrentRepresentation == EMassRepresentationType::None)
                    continue;

                FMassEntityHandle Entity = Context.GetEntity(i);

                // your logic
            }
        });
}
