// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Widgets/NixMainMenuWidget.h"
#include "NixStartGameMode.generated.h"

/**
 * 
 */
UCLASS()
class NIXHOMEWORK13_API ANixStartGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;

public:
	UPROPERTY(EditAnywhere, Category="Widgets")
	TSubclassOf<UNixMainMenuWidget> MainMenuWidgetClass;
};
