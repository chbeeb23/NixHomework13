// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "NixGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class NIXHOMEWORK13_API UNixGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	virtual void Init() override;

protected:
	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<UWorld> Level;
};
