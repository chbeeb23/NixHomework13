// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NixMainMenuWidget.generated.h"

class UButton;

/**
 * 
 */
UCLASS()
class NIXHOMEWORK13_API UNixMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void NativeOnInitialized();

	UPROPERTY(meta = (BindWidget))
	UButton* CreateSessionButton;

	UPROPERTY(meta = (BindWidget))
	UButton* JoinSessionButton;

protected:
	UFUNCTION()
	void OnCreateSessionButtonClicked();

	UFUNCTION()
	void OnJoinSessionButtonClicked();
};
