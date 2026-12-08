// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractableBase.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
AInteractableBase::AInteractableBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void AInteractableBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AInteractableBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


void AInteractableBase::SetHighlighted(bool highlighted)
{
	// Find all mesh components (Static and Skeletal) on this Actor
	TArray<UMeshComponent*> Meshes;
	GetComponents<UMeshComponent>(Meshes);

	for (UMeshComponent* Mesh : Meshes)
	{
		if (Mesh)
		{
			Mesh->SetRenderCustomDepth(highlighted);
			Mesh->SetCustomDepthStencilValue(highlighted ? 1 : 0);
		}
	}
}
