// Copyright Epic Games, Inc. All Rights Reserved.
#if WITH_EDITOR
#include "LevelSelector.h"
#include "LevelSelectorStyle.h"
#include "LevelSelectorCommands.h"
#include "LevelSelectorDeveloperSettings.h"

#include "Misc/MessageDialog.h"
#include "LevelEditor.h"
#include "ToolMenus.h"
#include "Editor.h"
#include "FileHelpers.h"
#include "Subsystems/EditorAssetSubsystem.h"
#include "Framework/MultiBox/MultiBoxBuilder.h"
#include "Tests/ToolMenusTestUtilities.h"

static const FName LevelSelectorTabName("LevelSelector");

#define LOCTEXT_NAMESPACE "FLevelSelectorModule"

static TArray<FString> GRecentLevels;

static void OnMapOpened(const FString& Filename, bool)
{
    GRecentLevels.Remove(Filename);
    GRecentLevels.Insert(Filename, 0);

    if (GRecentLevels.Num() > 10)
    {
        GRecentLevels.SetNum(10);
    }
}

void FLevelSelectorModule::StartupModule()
{
    FLevelSelectorStyle::Initialize();
    FLevelSelectorCommands::Register();

    PluginCommands = MakeShared<FUICommandList>();
    PluginCommands->MapAction(FLevelSelectorCommands::Get().PluginAction, FExecuteAction::CreateRaw(this, &FLevelSelectorModule::PluginButtonClicked));

    FEditorDelegates::OnMapOpened.AddStatic(&OnMapOpened);

    UToolMenus::RegisterStartupCallback(FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FLevelSelectorModule::RegisterMenus));
}

void FLevelSelectorModule::ShutdownModule()
{
    UToolMenus::UnRegisterStartupCallback(this);
    UToolMenus::UnregisterOwner(this);

    FLevelSelectorStyle::Shutdown();
    FLevelSelectorCommands::Unregister();
}

void FLevelSelectorModule::PluginButtonClicked()
{
    // handled by menu
}

void FLevelSelectorModule::RegisterMenus()
{
     UToolMenus* ToolMenus = UToolMenus::Get();
    if (!ToolMenus)
    {
        return;
    }

    UToolMenu* ToolbarMenu = ToolMenus->ExtendMenu("LevelEditor.LevelEditorToolBar.PlayToolBar");

    if (!ToolbarMenu)
    {
        return;
    }

    FToolMenuSection& Section = ToolbarMenu->FindOrAddSection("LevelSelector");

    FToolMenuEntry Entry = FToolMenuEntry::InitWidget(
        "LevelSelectorWidget",
        SNew(SComboButton)
        .ComboButtonStyle(&FAppStyle::Get().GetWidgetStyle<FComboButtonStyle>("ToolbarComboButton"))
        .ButtonContent()
        [
            SNew(SHorizontalBox)

            + SHorizontalBox::Slot()
            .AutoWidth()
            .VAlign(VAlign_Center)
            [
                SNew(STextBlock)
                .Text_Lambda([]()
                {
                    if (UWorld* World = GEditor->GetEditorWorldContext().World())
                    {
                        return FText::FromString(
                            FPackageName::GetShortName(World->GetOutermost()->GetName()));
                    }
                    return FText::FromString("Levels");
                })
                .TextStyle(&FAppStyle::Get().GetWidgetStyle<FTextBlockStyle>("Toolbar.Label"))
                .ColorAndOpacity(FSlateColor::UseForeground())
            ]
        ]
        .IsEnabled_Lambda([]()
        {
            return GEditor && !GEditor->PlayWorld;
        })
        .ToolTipText(LOCTEXT("LevelSelector_Tooltip", "Open a level"))
        .OnGetMenuContent_Lambda([]()
        {
            FMenuBuilder MenuBuilder(true, nullptr);

            /* ---------- Search ---------- */
            //MenuBuilder.BeginSection("Search", FText::FromString("Search Levels"));
            //MenuBuilder.AddSearchWidget();
            //MenuBuilder.EndSection();

            /* ---------- Recent Levels ---------- */
            if (GRecentLevels.Num() > 0)
            {
                MenuBuilder.BeginSection("Recent", FText::FromString("Recent Levels"));

                for (const FString& Filename : GRecentLevels)
                {
                    const FString MapPath =
                        FPackageName::FilenameToLongPackageName(Filename);

                    MenuBuilder.AddMenuEntry(
                        FText::FromString(FPaths::GetBaseFilename(MapPath)),
                        FText::FromString(MapPath),
                        FSlateIcon(),
                        FUIAction(FExecuteAction::CreateLambda([MapPath]()
                        {
                            FEditorFileUtils::LoadMap(MapPath, false, true);
                        }))
                    );
                }

                MenuBuilder.EndSection();
            }
            /* ---------- Saved Levels ---------- */
            const ULevelSelectorDeveloperSettings* Settings = GetDefault<ULevelSelectorDeveloperSettings>();

            if (Settings && Settings->EditorLevels.Num() > 0)
            {
                MenuBuilder.BeginSection("Saved", FText::FromString("Saved Levels"));

                for (const TSoftObjectPtr<UWorld>& Level : Settings->EditorLevels)
                {
                    if (!Level.IsNull())
                    {
                        const FString MapPath = Level.ToSoftObjectPath().GetLongPackageName();

                         MenuBuilder.AddMenuEntry(
                        FText::FromString(Level.GetAssetName()),
                        FText::FromString(MapPath),
                        FSlateIcon(),
                        FUIAction(FExecuteAction::CreateLambda([MapPath]()
                        {
                            FEditorFileUtils::LoadMap(MapPath, false, true);
                        }))
                        );
                    }
                }

                MenuBuilder.EndSection();
            }
            return MenuBuilder.MakeWidget();
        }),
        LOCTEXT("LevelSelector_Label", "Levels")
    );
    Section.AddEntry(Entry);
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FLevelSelectorModule, LevelSelector)
#endif