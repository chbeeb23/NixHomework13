// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/NixMainMenuWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "NixHomework13PlayerController.h"

void UNixMainMenuWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (CreateSessionButton)
	{
		CreateSessionButton->OnClicked.AddDynamic(this, &UNixMainMenuWidget::OnCreateSessionButtonClicked);
		JoinSessionButton->OnClicked.AddDynamic(this, &UNixMainMenuWidget::OnJoinSessionButtonClicked);
	}
}

void UNixMainMenuWidget::OnCreateSessionButtonClicked()
{
	if (ANixHomework13PlayerController* PC = Cast<ANixHomework13PlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0)))
	{
		PC->TryCreateSession();
	}
}

void UNixMainMenuWidget::OnJoinSessionButtonClicked()
{
	if (ANixHomework13PlayerController* PC = Cast<ANixHomework13PlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0)))
	{
		PC->TryJoinSession();
	}
}
