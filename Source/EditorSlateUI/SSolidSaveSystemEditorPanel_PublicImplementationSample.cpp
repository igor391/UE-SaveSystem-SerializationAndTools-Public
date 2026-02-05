// Author: Igor Szymański
// Portfolio code sample
// Public implementation excerpt. Full implementation available upon request.

// Editor-only Slate panel for managing and debugging the runtime save system.
// Provides save/load control, actor management, screenshot preview,
// and asset validation.

BEGIN_SLATE_FUNCTION_BUILD_OPTIMIZATION

void SSolidSaveSystemEditorPanel::Construct(const FArguments& InArgs)
{
    ChildSlot
    [
        SNew(SScrollBox)
        // wybór slotu
        + SScrollBox::Slot()
        .Padding(10)
        [
            SNew(SHorizontalBox)

                + SHorizontalBox::Slot()
                .AutoWidth()
                .VAlign(VAlign_Center)
                [
                    SNew(STextBlock)
                        .Text(FText::FromString(TEXT("Load slot name:")))
                ]

                + SHorizontalBox::Slot()
                .FillWidth(1.0f)
                .Padding(5, 0)
                [
                    SAssignNew(SaveSlotComboBox, SComboBox<TSharedPtr<FString>>)
                        .OptionsSource(&SaveSlotNames)
                        .OnGenerateWidget_Lambda([](TSharedPtr<FString> InItem)
                            {
                                return SNew(STextBlock).Text(FText::FromString(*InItem));
                            })
                        .OnSelectionChanged(this, &SSolidSaveSystemEditorPanel::OnSaveSlotSelected)
                        .OnComboBoxOpening(this, &SSolidSaveSystemEditorPanel::OnComboBoxOpening)
                        .InitiallySelectedItem(SelectedSaveSlot)
                        [
                            SNew(STextBlock)
                                .Text(this, &SSolidSaveSystemEditorPanel::GetSelectedSlotText)
                        ]
                ]
        ]
        /* Obrazek */
            + SScrollBox::Slot()
            .Padding(10)
            [
                SNew(SBox)
                    .WidthOverride(256)
                    .HeightOverride(144)
                    [
                        SNew(SImage)
                            .Image(&ScreenshotBrush)
                            
                    ]
            ]
            
        + SScrollBox::Slot()
        .Padding(10)
        [
            SNew(SHorizontalBox)

            + SHorizontalBox::Slot()
            .AutoWidth()
            .VAlign(VAlign_Center)
            [
                SNew(STextBlock)
                .Text(FText::FromString(TEXT("Save slot name:")))
            ]

            + SHorizontalBox::Slot()
            .FillWidth(1.0f)
            .Padding(5, 0)
            [
                SAssignNew(SaveNameTextBox, SEditableTextBox)
                .MinDesiredWidth(200)
                .HintText(FText::FromString(TEXT("Enter slot name...")))
            ]
        ]

        + SScrollBox::Slot()
        .Padding(10)
        .HAlign(HAlign_Left)
        [
            SNew(SHorizontalBox)

            + SHorizontalBox::Slot()
            .AutoWidth()
            [
                SNew(SButton)
                .Text(FText::FromString(TEXT("Save")))
                .OnClicked(this, &SSolidSaveSystemEditorPanel::OnSaveClicked)
            ]

            + SHorizontalBox::Slot()
            .AutoWidth()
            .Padding(10, 0)
            [
                SNew(SButton)
                .Text(FText::FromString(TEXT("Load")))
                .OnClicked(this, &SSolidSaveSystemEditorPanel::OnLoadClicked)
            ]
        ]
        // ...
        + SScrollBox::Slot()
        .Padding(10)
        [
            SNew(SSeparator)
                .Orientation(EOrientation::Orient_Horizontal)
        ]
        + SScrollBox::Slot()
        .Padding(10)
        [
            SNew(SButton)
                .Text(INVTEXT("Create Savable Actor Lookup"))
                .OnClicked(this, &SSolidSaveSystemEditorPanel::OnCreateSavableActorLookup)
        ]
        + SScrollBox::Slot()
        .Padding(10)
        [
            SNew(SButton)
                .Text(INVTEXT("Update Savable Actor Lookup "))
                .OnClicked(this, &SSolidSaveSystemEditorPanel::OnUpdateSavableActorLookup)
        ]
        + SScrollBox::Slot()
        .Padding(10)
        [
            SNew(SHorizontalBox)
                + SHorizontalBox::Slot()
                .AutoWidth()
                .Padding(10)[
                    SNew(STextBlock)
                        .Text(INVTEXT("Transform comparation value: "))
                ]
                + SHorizontalBox::Slot()
                .AutoWidth()
                .Padding(10)[
                    SNew(SEditableTextBox)
                        .Text(this, &SSolidSaveSystemEditorPanel::GetTransformComparationValueText)
                        .OnTextCommitted(this, &SSolidSaveSystemEditorPanel::OnTransformComparationValueCommitted)
                ]
            
        ]
        + SScrollBox::Slot()
        .Padding(10)
        [
            SNew(SButton)
                .Text(INVTEXT("Compare Savable Actor Lookup"))
                .OnClicked(this, &SSolidSaveSystemEditorPanel::OnCompareSavableActorLookup)
        ]
    ];
}

END_SLATE_FUNCTION_BUILD_OPTIMIZATION
