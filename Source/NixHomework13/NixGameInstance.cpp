// Fill out your copyright notice in the Description page of Project Settings.


#include "NixGameInstance.h"
#include "NixSessionSubsystem.h"

void UNixGameInstance::Init()
{
	if (UNixSessionSubsystem* SessionSubsystem = GetSubsystem<UNixSessionSubsystem>())
	{
		SessionSubsystem->Level = Level;
	}
}
