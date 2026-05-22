// Fill out your copyright notice in the Description page of Project Settings.
#include "NixSessionSubsystem.h"
#include "OnlineSubsystemUtils.h"
#include "Online/OnlineSessionNames.h"
#include "Kismet/KismetSystemLibrary.h"


#define SEARCH_PRESENCE FName(TEXT("PRESENCE"))

UNixSessionSubsystem::UNixSessionSubsystem()
    : CreateSessionCompleteDelegate(FOnCreateSessionCompleteDelegate::CreateUObject(this, &ThisClass::OnCreateSessionCompleted))
    , UpdateSessionCompleteDelegate(FOnUpdateSessionCompleteDelegate::CreateUObject(this, &ThisClass::OnUpdateSessionCompleted))
    , StartSessionCompleteDelegate(FOnStartSessionCompleteDelegate::CreateUObject(this, &ThisClass::OnStartSessionCompleted))
    , EndSessionCompleteDelegate(FOnEndSessionCompleteDelegate::CreateUObject(this, &ThisClass::OnEndSessionCompleted))
    , DestroySessionCompleteDelegate(FOnDestroySessionCompleteDelegate::CreateUObject(this, &ThisClass::OnDestroySessionCompleted))
    , FindSessionsCompleteDelegate(FOnFindSessionsCompleteDelegate::CreateUObject(this, &ThisClass::OnFindSessionsCompleted))
    , JoinSessionCompleteDelegate(FOnJoinSessionCompleteDelegate::CreateUObject(this, &ThisClass::OnJoinSessionCompleted))
{
}

void UNixSessionSubsystem::CreateSession(int32 NumPublicConnections, bool IsLANMatch)
{
    const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
    if (!SessionInterface.IsValid())
    {
        OnCreateSessionCompleteEvent.Broadcast(false);
        return;
    }

    LastSessionSettings = MakeShared<FOnlineSessionSettings>();
    LastSessionSettings->NumPrivateConnections = 0;
    LastSessionSettings->NumPublicConnections = NumPublicConnections;
    LastSessionSettings->bAllowInvites = true;
    LastSessionSettings->bAllowJoinInProgress = true;
    LastSessionSettings->bAllowJoinViaPresence = true;
    LastSessionSettings->bAllowJoinViaPresenceFriendsOnly = true;
    LastSessionSettings->bIsDedicated = false;
    LastSessionSettings->bUsesPresence = true;
    LastSessionSettings->bIsLANMatch = IsLANMatch;
    LastSessionSettings->bShouldAdvertise = true;
    LastSessionSettings->Set(SETTING_MAPNAME, FString("Lvl_FirstPerson"), EOnlineDataAdvertisementType::ViaOnlineService);

    CreateSessionCompleteDelegateHandle = SessionInterface->AddOnCreateSessionCompleteDelegate_Handle(CreateSessionCompleteDelegate);
    const ULocalPlayer* localPlayer = GetWorld()->GetFirstLocalPlayerFromController();
    if (!SessionInterface->CreateSession(*localPlayer->GetPreferredUniqueNetId(), NAME_GameSession, *LastSessionSettings))
    {
        SessionInterface->ClearOnCreateSessionCompleteDelegate_Handle(CreateSessionCompleteDelegateHandle);
        OnCreateSessionCompleteEvent.Broadcast(false);
    }
}

void UNixSessionSubsystem::OnCreateSessionCompleted(FName SessionName, bool Successful)
{
    const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
    if (SessionInterface)
    {
        SessionInterface->ClearOnCreateSessionCompleteDelegate_Handle(CreateSessionCompleteDelegateHandle);
    }
    OnCreateSessionCompleteEvent.Broadcast(Successful);
}

void UNixSessionSubsystem::UpdateSession()
{
    const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
    if (!SessionInterface.IsValid())
    {
        OnUpdateSessionCompleteEvent.Broadcast(false);
        return;
    }

    TSharedPtr<FOnlineSessionSettings> UpdatedSessionSettings = MakeShared<FOnlineSessionSettings>(*LastSessionSettings);
    UpdatedSessionSettings->Set(SETTING_MAPNAME, FString("Updated Level Name"), EOnlineDataAdvertisementType::ViaOnlineService);
    UpdateSessionCompleteDelegateHandle =
        SessionInterface->AddOnUpdateSessionCompleteDelegate_Handle(UpdateSessionCompleteDelegate);
    if (!SessionInterface->UpdateSession(NAME_GameSession, *UpdatedSessionSettings))
    {
        SessionInterface->ClearOnUpdateSessionCompleteDelegate_Handle(UpdateSessionCompleteDelegateHandle);
        OnUpdateSessionCompleteEvent.Broadcast(false);
    }
    else
    {
        LastSessionSettings = UpdatedSessionSettings;
    }
}

void UNixSessionSubsystem::OnUpdateSessionCompleted(FName SessionName, bool Successful)
{
    const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
    if (SessionInterface)
    {
        SessionInterface->ClearOnUpdateSessionCompleteDelegate_Handle(UpdateSessionCompleteDelegateHandle);
    }
    OnUpdateSessionCompleteEvent.Broadcast(Successful);
}

void UNixSessionSubsystem::StartSession()
{
    const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
    if (!SessionInterface.IsValid())
    {
        OnStartSessionCompleteEvent.Broadcast(false);
        return;
    }

    StartSessionCompleteDelegateHandle =
        SessionInterface->AddOnStartSessionCompleteDelegate_Handle(StartSessionCompleteDelegate);
    if (!SessionInterface->StartSession(NAME_GameSession))
    {
        SessionInterface->ClearOnStartSessionCompleteDelegate_Handle(StartSessionCompleteDelegateHandle);
        OnStartSessionCompleteEvent.Broadcast(false);
    }
}

void UNixSessionSubsystem::OnStartSessionCompleted(FName SessionName, bool Successful)
{
    const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
    if (SessionInterface)
    {
        SessionInterface->ClearOnStartSessionCompleteDelegate_Handle(StartSessionCompleteDelegateHandle);
    }

    if (Successful)
    {
        FString ConnectString("Lvl_FirstPerson?listen");
        if (!GetWorld()->ServerTravel(ConnectString, true))
        {
            UKismetSystemLibrary::PrintString(this, FString("Error: server travel"));
        }
    }
    OnStartSessionCompleteEvent.Broadcast(Successful);
}

void UNixSessionSubsystem::EndSession()
{
    const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
    if (!SessionInterface.IsValid())
    {
        OnEndSessionCompleteEvent.Broadcast(false);
        return;
    }

    EndSessionCompleteDelegateHandle =
        SessionInterface->AddOnEndSessionCompleteDelegate_Handle(EndSessionCompleteDelegate);
    if (!SessionInterface->EndSession(NAME_GameSession))
    {
        SessionInterface->ClearOnEndSessionCompleteDelegate_Handle(EndSessionCompleteDelegateHandle);
        OnEndSessionCompleteEvent.Broadcast(false);
    }
}

void UNixSessionSubsystem::OnEndSessionCompleted(FName SessionName, bool Successful)
{
    const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
    if (SessionInterface)
    {
        SessionInterface->ClearOnEndSessionCompleteDelegate_Handle(EndSessionCompleteDelegateHandle);
    }
    OnEndSessionCompleteEvent.Broadcast(Successful);
}

void UNixSessionSubsystem::DestroySession()
{
    const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
    if (!SessionInterface.IsValid())
    {
        OnDestroySessionCompleteEvent.Broadcast(false);
        return;
    }

    DestroySessionCompleteDelegateHandle =
        SessionInterface->AddOnDestroySessionCompleteDelegate_Handle(DestroySessionCompleteDelegate);
    if (!SessionInterface->DestroySession(NAME_GameSession))
    {
        SessionInterface->ClearOnDestroySessionCompleteDelegate_Handle(DestroySessionCompleteDelegateHandle);
        OnDestroySessionCompleteEvent.Broadcast(false);
    }
}

void UNixSessionSubsystem::OnDestroySessionCompleted(FName SessionName, bool Successful)
{
    const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
    if (SessionInterface)
    {
        SessionInterface->ClearOnDestroySessionCompleteDelegate_Handle(DestroySessionCompleteDelegateHandle);
    }
    OnDestroySessionCompleteEvent.Broadcast(Successful);
}

void UNixSessionSubsystem::FindSessions(int32 MaxSearchResults, bool IsLANQuery)
{
    const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
    if (!SessionInterface.IsValid())
    {
        OnFindSessionsCompleteEvent.Broadcast(TArray<FBlueprintSessionResult>(), false);
        return;
    }

    FindSessionsCompleteDelegateHandle =
        SessionInterface->AddOnFindSessionsCompleteDelegate_Handle(FindSessionsCompleteDelegate);
    LastSessionSearch = MakeShared<FOnlineSessionSearch>();
    LastSessionSearch->MaxSearchResults = MaxSearchResults;
    LastSessionSearch->bIsLanQuery = IsLANQuery;
    LastSessionSearch->QuerySettings.Set(SEARCH_PRESENCE, true, EOnlineComparisonOp::Equals);

    const ULocalPlayer* localPlayer = GetWorld()->GetFirstLocalPlayerFromController();
    if (!SessionInterface->FindSessions(*localPlayer->GetPreferredUniqueNetId(), LastSessionSearch.ToSharedRef()))
    {
        SessionInterface->ClearOnFindSessionsCompleteDelegate_Handle(FindSessionsCompleteDelegateHandle);
        OnFindSessionsCompleteEvent.Broadcast(TArray<FBlueprintSessionResult>(), false);
    }
}

void UNixSessionSubsystem::OnFindSessionsCompleted(bool Successful)
{
    const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
    if (SessionInterface)
    {
        SessionInterface->ClearOnFindSessionsCompleteDelegate_Handle(FindSessionsCompleteDelegateHandle);
    }

    if (LastSessionSearch->SearchResults.Num() <= 0)
    {
        OnFindSessionsCompleteEvent.Broadcast(TArray<FBlueprintSessionResult>(), Successful);
        return;
    }

    TArray<FBlueprintSessionResult> BlueprintSessionResults;
    for (const FOnlineSessionSearchResult El : LastSessionSearch->SearchResults)
    {
        FBlueprintSessionResult BlueprintSessionResult;
        BlueprintSessionResult.OnlineResult = El;
        BlueprintSessionResults.Add(BlueprintSessionResult);
    }
    OnFindSessionsCompleteEvent.Broadcast(BlueprintSessionResults, Successful);
}

void UNixSessionSubsystem::JoinGameSession(const FBlueprintSessionResult& SessionResult)
{
    const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
    if (!SessionInterface.IsValid())
    {
        OnJoinGameSessionCompleteEvent.Broadcast(static_cast<EBPOnJoinSessionCompleteResult>(EOnJoinSessionCompleteResult::UnknownError));
        return;
    }

    JoinSessionCompleteDelegateHandle =
        SessionInterface->AddOnJoinSessionCompleteDelegate_Handle(JoinSessionCompleteDelegate);
    const ULocalPlayer* localPlayer = GetWorld()->GetFirstLocalPlayerFromController();
    if (!SessionInterface->JoinSession(*localPlayer->GetPreferredUniqueNetId(), NAME_GameSession, SessionResult.OnlineResult))
    {
        SessionInterface->ClearOnJoinSessionCompleteDelegate_Handle(JoinSessionCompleteDelegateHandle);
        OnJoinGameSessionCompleteEvent.Broadcast(static_cast<EBPOnJoinSessionCompleteResult>(EOnJoinSessionCompleteResult::UnknownError));
    }
}

void UNixSessionSubsystem::OnJoinSessionCompleted(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
    const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
    if (SessionInterface)
    {
        SessionInterface->ClearOnJoinSessionCompleteDelegate_Handle(JoinSessionCompleteDelegateHandle);
    }

    if (Result == EOnJoinSessionCompleteResult::Success)
    {
        TryTravelToCurrentSession();
    }
    OnJoinGameSessionCompleteEvent.Broadcast(static_cast<EBPOnJoinSessionCompleteResult>(Result));
}

bool UNixSessionSubsystem::TryTravelToCurrentSession()
{
    const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
    if (!SessionInterface.IsValid())
    {
        return false;
    }

    FString ConnectString;
    if (!SessionInterface->GetResolvedConnectString(NAME_GameSession, ConnectString))
    {
        return false;
    }

    APlayerController* playerController = GetWorld()->GetFirstPlayerController();
    playerController->ClientTravel(ConnectString, TRAVEL_Absolute);
    return true;
}