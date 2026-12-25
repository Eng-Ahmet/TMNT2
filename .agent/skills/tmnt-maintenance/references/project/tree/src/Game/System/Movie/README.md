# Cutscene data and fallback

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/windows.md)

`src/Game/System/Movie`

## Responsibility

MovieDataManager and regional tables select video resources. MovieManager and MoviePreprocess coordinate playback and MovieText handles related text.

## Where to start

Check the active region, requested volume and its availability before inspecting decoding. Follow MovieSequence for the transition when playback cannot begin.

## What to check

Test a present volume and an isolated install without optional movies. Check that the next scene appears and the game remains responsive after skipping.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/Movie)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [MovieDataManager.cpp](../../../../../../../../../../src/Game/System/Movie/MovieDataManager.cpp) | `CMovieDataManager::Initialize` · `CMovieDataManager::Terminate` · `CMovieDataManager::LoadAfsPartition` |
| [MovieDataManager.hpp](../../../../../../../../../../src/Game/System/Movie/MovieDataManager.hpp) | `CMovieDataManager` · `AFS_DATA` · `MOVIE_ATTRIBUTE` |
| [MovieDataManagerTable_PC_EU.hpp](../../../../../../../../../../src/Game/System/Movie/MovieDataManagerTable_PC_EU.hpp) | 2,976 bytes |
| [MovieDataManagerTable_PC_NA.hpp](../../../../../../../../../../src/Game/System/Movie/MovieDataManagerTable_PC_NA.hpp) | 2,976 bytes |
| [MovieManager.cpp](../../../../../../../../../../src/Game/System/Movie/MovieManager.cpp) | `CMovieManager::Initialize` · `CMovieManager::Terminate` · `CMovieManager::PreCreateMovieInstance` |
| [MovieManager.hpp](../../../../../../../../../../src/Game/System/Movie/MovieManager.hpp) | `CMovie` · `CMovieManager` |
| [MoviePreprocess.hpp](../../../../../../../../../../src/Game/System/Movie/MoviePreprocess.hpp) | 551 bytes |
| [MovieText.cpp](../../../../../../../../../../src/Game/System/Movie/MovieText.cpp) | `CMovieText::Initialize` · `CMovieText::Terminate` · `CMovieText::Read` |
| [MovieText.hpp](../../../../../../../../../../src/Game/System/Movie/MovieText.hpp) | `CMovieText` · `UPDATEINFO` |
