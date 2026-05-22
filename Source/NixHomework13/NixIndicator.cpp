// Fill out your copyright notice in the Description page of Project Settings.


#include "NixIndicator.h"

static float MoveSpeed = 100.0f;
#define Z_OFFSET 250.0f

ANixIndicator::ANixIndicator()
{
    PrimaryActorTick.bCanEverTick = true;

    bReplicates = true;
    SetReplicateMovement(true);

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    RootComponent = MeshComponent;
    MeshComponent->SetIsReplicated(true);
}

void ANixIndicator::BeginPlay()
{
    Super::BeginPlay();

    StartLocation = GetActorLocation();
    TargetLocation = StartLocation + FVector(0.0f, 0.0f, Z_OFFSET);

    FTimerHandle DestroyHandle;

    GetWorldTimerManager().SetTimer(DestroyHandle, FTimerDelegate::CreateLambda([this]()
        {
            Destroy();
        }),
        3.0f,
        false
    );
}

void ANixIndicator::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    FVector NewLocation = FMath::VInterpTo(GetActorLocation(), TargetLocation, DeltaTime, 2.5f);

    SetActorLocation(NewLocation);

    if (GetActorLocation().Equals(TargetLocation, 1.0f))
    {
        SetActorTickEnabled(false);
    }
}
