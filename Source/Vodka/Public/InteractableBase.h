// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableBase.generated.h"

UCLASS()
class VODKA_API AInteractableBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AInteractableBase();
	
	void SetHighlighted(bool highlighted);

    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    FString name;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	UFUNCTION(BlueprintImplementableEvent)
	void Interact();
	
	UFUNCTION(BlueprintImplementableEvent)
	void StopInteract();
	
	UFUNCTION(BlueprintImplementableEvent)
	void ExitInteract();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
