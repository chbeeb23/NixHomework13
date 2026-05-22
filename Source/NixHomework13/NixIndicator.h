// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NixIndicator.generated.h"

UCLASS()
class NIXHOMEWORK13_API ANixIndicator : public AActor
{
    GENERATED_BODY()

public:
    ANixIndicator();

protected:

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TObjectPtr<UStaticMeshComponent> MeshComponent;

    virtual void BeginPlay() override;

    virtual void Tick(float DeltaTime) override;

private:
    FVector StartLocation;

    FVector TargetLocation;

    static float MoveSpeed;
};
