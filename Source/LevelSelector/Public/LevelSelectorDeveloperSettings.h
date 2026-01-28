// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#if WITH_EDITOR
#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "LevelSelectorDeveloperSettings.generated.h"

/**
 * 
 */
UCLASS(config=Editor, defaultconfig, meta=(DisplayName="Level Selector"))
class LEVELSELECTOR_API ULevelSelectorDeveloperSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	/** Levels available in the editor dropdown */
	UPROPERTY(EditAnywhere, config, Category="Levels")
	TArray<TSoftObjectPtr<UWorld>> EditorLevels;
};
#endif