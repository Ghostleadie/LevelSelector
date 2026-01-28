// Copyright Epic Games, Inc. All Rights Reserved.
#if WITH_EDITOR
#include "LevelSelectorStyle.h"
#include "LevelSelector.h"
#include "Framework/Application/SlateApplication.h"
#include "Styling/SlateStyleRegistry.h"
#include "Slate/SlateGameResources.h"
#include "Interfaces/IPluginManager.h"
#include "Styling/SlateStyleMacros.h"

#define RootToContentDir Style->RootToContentDir

TSharedPtr<FSlateStyleSet> FLevelSelectorStyle::StyleInstance = nullptr;

void FLevelSelectorStyle::Initialize()
{
	if (!StyleInstance.IsValid())
	{
		StyleInstance = Create();
		FSlateStyleRegistry::RegisterSlateStyle(*StyleInstance);
	}
}

void FLevelSelectorStyle::Shutdown()
{
	if (StyleInstance.IsValid())
	{
		FSlateStyleRegistry::UnRegisterSlateStyle(*StyleInstance);
		ensure(StyleInstance.IsUnique());
		StyleInstance.Reset();
	}
}

FName FLevelSelectorStyle::GetStyleSetName()
{
	static FName StyleSetName(TEXT("LevelSelectorStyle"));
	return StyleSetName;
}

TSharedRef< FSlateStyleSet > FLevelSelectorStyle::Create()
{
	TSharedRef<FSlateStyleSet> Style = MakeShared<FSlateStyleSet>("LevelSelectorStyle");

	const FString ContentDir = IPluginManager::Get().FindPlugin(TEXT("LevelSelector"))->GetBaseDir() / TEXT("Resources");

	Style->SetContentRoot(ContentDir);
	
	Style->Set("LevelSelector.PluginAction", new FSlateImageBrush(ContentDir / TEXT("Icon40.png"), FVector2D(40, 40)));

	return Style;
}

void FLevelSelectorStyle::ReloadTextures()
{
	if (FSlateApplication::IsInitialized())
	{
		FSlateApplication::Get().GetRenderer()->ReloadTextureResources();
	}
}

const ISlateStyle& FLevelSelectorStyle::Get()
{
	return *StyleInstance;
}
#endif