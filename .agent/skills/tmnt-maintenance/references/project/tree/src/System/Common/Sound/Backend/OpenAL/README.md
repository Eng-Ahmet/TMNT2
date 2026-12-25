# OpenAL playback

[Handbook](../../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../../.agent/rules/web.md)

`src/System/Common/Sound/Backend/OpenAL`

## Responsibility

The AL branch supplies its own device, sequence and stream paths. Behavior depends on target initialization and availability of audio output.

## Where to start

Start in SdAL, then inspect SdSeqPlyAL for sequenced sounds and SdStrAL for streamed buffers. Check the owning device before adjusting shared queues.

## What to check

Observe the first playback after initialization, a pause and a resumed request. Inspect queue cleanup when the scene ends.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../../src/System/Common/Sound/Backend/OpenAL)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [SdAL.cpp](../../../../../../../../../../../../src/System/Common/Sound/Backend/OpenAL/SdAL.cpp) | 3,250 bytes |
| [SdAL.hpp](../../../../../../../../../../../../src/System/Common/Sound/Backend/OpenAL/SdAL.hpp) | `SdWaveDataHdr_t` |
| [SdSeqPlyAL.cpp](../../../../../../../../../../../../src/System/Common/Sound/Backend/OpenAL/SdSeqPlyAL.cpp) | 13,324 bytes |
| [SdStrAL.cpp](../../../../../../../../../../../../src/System/Common/Sound/Backend/OpenAL/SdStrAL.cpp) | 22,788 bytes |
