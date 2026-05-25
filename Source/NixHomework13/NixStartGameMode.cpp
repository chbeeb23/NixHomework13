// Fill out your copyright notice in the Description page of Project Settings.


#include "NixStartGameMode.h"


void ANixStartGameMode::BeginPlay()
{
	if (!MainMenuWidgetClass)
	{
		UE_LOG(LogTemp, Error, TEXT("Please set wiget class for main menu"));
		return;
	}

	if (UNixMainMenuWidget* PauseMenuWidget = CreateWidget<UNixMainMenuWidget>(GetWorld(), MainMenuWidgetClass))
	{
		PauseMenuWidget->AddToViewport();
		auto PlayerController = GetWorld()->GetFirstPlayerController();
		ensure(PlayerController);

		PlayerController->SetShowMouseCursor(true);
		PlayerController->SetInputMode(FInputModeUIOnly());
	}
}
