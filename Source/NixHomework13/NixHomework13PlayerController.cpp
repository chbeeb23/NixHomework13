// Copyright Epic Games, Inc. All Rights Reserved.


#include "NixHomework13PlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "NixHomework13CameraManager.h"
#include "Blueprint/UserWidget.h"
#include "NixHomework13.h"
#include "NixSessionSubsystem.h"
#include "Widgets/Input/SVirtualJoystick.h"

ANixHomework13PlayerController::ANixHomework13PlayerController()
{
	// set the player camera manager class
	PlayerCameraManagerClass = ANixHomework13CameraManager::StaticClass();
}

void ANixHomework13PlayerController::TryCreateSession()
{
	if (!GetPawn()->HasAuthority())
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Pawn has no authority"));
		return;
	}

	if (UNixSessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<UNixSessionSubsystem>())
	{
		SessionSubsystem->OnCreateSessionCompleteEvent.AddDynamic(this, &ANixHomework13PlayerController::OnCreateSessionCompleted);
		SessionSubsystem->CreateSession(2, false);
	}
}

void ANixHomework13PlayerController::TryJoinSession()
{
	if (!GetPawn()->IsLocallyControlled())
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Pawn isn't local on machine"));
		return;
	}

	if (UNixSessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<UNixSessionSubsystem>())
	{
		SessionSubsystem->OnFindSessionsCompleteEvent.AddDynamic(this, &ANixHomework13PlayerController::OnFindSessionCompleted);
		SessionSubsystem->FindSessions(1, false);
	}
}

void ANixHomework13PlayerController::BeginPlay()
{
	Super::BeginPlay();

	
	// only spawn touch controls on local player controllers
	if (ShouldUseTouchControls() && IsLocalPlayerController())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogNixHomework13, Error, TEXT("Could not spawn mobile controls widget."));

		}

	}
}

void ANixHomework13PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Context
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!ShouldUseTouchControls())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
	
}

bool ANixHomework13PlayerController::ShouldUseTouchControls() const
{
	// are we on a mobile platform? Should we force touch?
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}

void ANixHomework13PlayerController::OnCreateSessionCompleted(bool Successful)
{
	if (!Successful)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Error: Session wasn't created"));
		return;
	}

	if (UNixSessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<UNixSessionSubsystem>())
	{
		SessionSubsystem->OnStartSessionCompleteEvent.AddDynamic(this, &ANixHomework13PlayerController::OnStartSessionCompleted);
		SessionSubsystem->StartSession();
	}
}

void ANixHomework13PlayerController::OnStartSessionCompleted(bool Successful)
{
	if (!Successful)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Error: Session wasn't started"));
		return;
	}

	FInputModeGameOnly Mode;
	SetInputMode(Mode);
}

void ANixHomework13PlayerController::OnFindSessionCompleted(const TArray<FBlueprintSessionResult>& SessionResults, bool Successful)
{
	if (!Successful || SessionResults.Num() == 0)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Error: No Sessions found"));
		return;
	}

	if (UNixSessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<UNixSessionSubsystem>())
	{
		SessionSubsystem->OnJoinGameSessionCompleteEvent.AddDynamic(this, &ANixHomework13PlayerController::OnJoinSessionCompleted);
		SessionSubsystem->JoinGameSession(SessionResults[0]);
	}
}

void ANixHomework13PlayerController::OnJoinSessionCompleted(EBPOnJoinSessionCompleteResult Result)
{
	if (Result == EBPOnJoinSessionCompleteResult::Success)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Joined to session"));
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Error: Can't join to session"));
		return;
	}

	FInputModeGameOnly Mode;
	SetInputMode(Mode);
}

