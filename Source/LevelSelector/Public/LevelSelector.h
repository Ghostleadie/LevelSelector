// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once
#if WITH_EDITOR
#include "Modules/ModuleManager.h"

class FToolBarBuilder;
class FMenuBuilder;

class FLevelSelectorModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
	
	/** This function will be bound to Command. */
	void PluginButtonClicked();
	
private:

	void RegisterMenus();

	static TSharedRef<SWidget> MakeLevelSelectorWidget();
	
private:
	TSharedPtr<class FUICommandList> PluginCommands;
};
#endif