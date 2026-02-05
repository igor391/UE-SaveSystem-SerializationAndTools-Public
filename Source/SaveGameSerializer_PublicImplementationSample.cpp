// Author: Igor Szymański
// Portfolio code sample
// Public implementation excerpt. Full implementation available upon request.

// Core level serialization logic.
// Handles:
// - binary & text save formats
// - backward-compatible level loading
// - actor & component reconstruction
// - version-aware data conversion

template<bool bIsLoading, bool bIsTextFormat>
void TSolidSaveGameSerializer<bIsLoading, bIsTextFormat>::SerializeLevel(FStructuredArchive::FSlot& LevelSlot, FString& LevelName)
{
	QUICK_SCOPE_CYCLE_COUNTER(STAT_SaveGame_SerializeLevel);

	FArchive& LevelSlotArchive = LevelSlot.GetUnderlyingArchive();
	uint64 DataSize = 0;
	uint64 BeginDataPosition = 0;

	FStructuredArchive::FRecord LevelRecord = LevelSlot.EnterRecord();

	if (!bIsTextFormat)
	{
		// Pre-write how much data (in bytes) was serialized for this level
		BeginDataPosition = LevelSlotArchive.Tell();
		LevelSlotArchive << DataSize;
	}

	FArchiveFieldName LevelVersionName(TEXT("LevelVersion"));
	FArchiveFieldName PersistantActorsRedirectorName(TEXT("PersistantActorsRedirector"));
	FArchiveFieldName ActorsDataName(TEXT("ActorsData"));
	FArchiveFieldName DestroyedActorsDataName(TEXT("DestroyedActorsData"));
	FArchiveFieldName FoliageActorsDataName(TEXT("FoliageActorsData"));
	FArchiveFieldName PlayerPawnTransformDataName(TEXT("PlayerPawnTransform"));
	FArchiveFieldName PlayerPawnRotationDataName(TEXT("PlayerPawnRotation"));
	FArchiveFieldName StreamingLevelsDataName(TEXT("StreamingLevels"));

	{
		TMap<FName, FGuid>& Redirector = SaveGameSubsystem->PersistantSaveableActorsRedirector;
		TMap<FGuid, AActor*> SolidSaveableActors;

		FGameVersion LevelVersion;
		if (!bIsLoading)
			LevelVersion = SolidHeader.BuildNumber;

		{
			FStructuredArchive::FSlot LevelVersionSlot = LevelRecord.EnterField(LevelVersionName);
			LevelVersionSlot << LevelVersion;
		}

		if (!bIsLoading) {
			PlayerTransform = PlayerPawn->GetTransform();
			ControllerRotation = PlayerPawn->GetController()->GetControlRotation();
		}	

		{
			FStructuredArchive::FSlot PlayerPawnTransformSlot = LevelRecord.EnterField(PlayerPawnTransformDataName);
			PlayerPawnTransformSlot << PlayerTransform;
		}

		{
			FStructuredArchive::FSlot PlayerPawnRotationSlot = LevelRecord.EnterField(PlayerPawnRotationDataName);
			PlayerPawnRotationSlot << ControllerRotation;
		}

		if (bIsLoading && SaveGameSubsystem->GetGameVersion() > LevelVersion)//SaveGameSubsystem->GetGameVersion().MajorNumber > LevelVersion.MajorNumber)
			bConvertingLevel = true;

		{
			FStructuredArchive::FSlot FoliageActors = LevelRecord.EnterField(FoliageActorsDataName);
			SerializeFoliage(FoliageActors);
		}

		{
			FStructuredArchive::FSlot PersistantActorsRedirectorSlot = LevelRecord.EnterField(PersistantActorsRedirectorName);
			InitializeActors(PersistantActorsRedirectorSlot, Redirector, SolidSaveableActors);
		}

		{
			FStructuredArchive::FSlot ActorsDataSlot = LevelRecord.EnterField(ActorsDataName);
			SerializeActors(ActorsDataSlot, Redirector, SolidSaveableActors, LevelVersion);
		}

		// LEVEL CONVERTER CALL
		if (bConvertingLevel)
			SaveGameSubsystem->GetLevelConverter()->ProcessLoadedActors(*LevelName, LevelVersion, Redirector, SolidSaveableActors);

		{
			FStructuredArchive::FSlot DestroyedActorsDataSlot = LevelRecord.EnterField(DestroyedActorsDataName);
			SerializeDestroyedActors(DestroyedActorsDataSlot, SolidSaveableActors, bConvertingLevel);
		}
		//Serialization of streaming levels with old levels causes offset of blob data during save and corrupted data for other levels
		//Disable for non WP Levels
		if (LevelName.Contains("_WP"))
		{
			if (!bIsLoading || Archive.GetCustomVersions().GetVersion(FSolidSaveGameVersion::GUID)->Version >= FSolidSaveGameVersion::LevelStreamingSupport) {
				FStructuredArchive::FSlot DestroyedActorsDataSlot = LevelRecord.EnterField(StreamingLevelsDataName);
				SerializeStreamingLevels(DestroyedActorsDataSlot);
			}
		}
	}

	if (!bIsLoading && !bIsTextFormat) {
		const uint64 EndDataPosition = LevelSlotArchive.Tell();
		DataSize = EndDataPosition - BeginDataPosition;

		// Store the amount of data we've serialized (in bytes), back before the actual data
		LevelSlotArchive.Seek(BeginDataPosition);
		LevelSlotArchive << DataSize;

		// Go back to our current position
		LevelSlotArchive.Seek(EndDataPosition);
	}

	if (bIsLoading) {
		bFirstTimeOnLevel = false;
		SaveGameSubsystem->SetFirstTimeOnLevel(bFirstTimeOnLevel);
	}
}