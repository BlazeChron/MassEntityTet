// Fill out your copyright notice in the Description page of Project Settings.


#include "HittableISMComponent.h"

void UHittableISMComponent::OnRegister()
{
	Super::OnRegister();
	SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}
