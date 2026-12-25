# DirectSound playback

[Handbook](../../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../../.agent/rules/windows.md)

`src/System/Common/Sound/Backend/DSound`

## Responsibility

The DS implementation separates device setup, sequence players and streaming buffers. Errors can occur before a sound reaches a buffer.

## Where to start

Inspect SdDS first for device state. Follow an effect through SdSeqPlyDS or a longer stream through SdStrDS. Check each start and stop result.

## What to check

Test a short effect, overlapping effects and stopping a stream on scene exit. Confirm a subsequent request produces sound without a stale loop.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../../src/System/Common/Sound/Backend/DSound)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [SdDS.cpp](../../../../../../../../../../../../src/System/Common/Sound/Backend/DSound/SdDS.cpp) | 5,657 bytes |
| [SdDS.hpp](../../../../../../../../../../../../src/System/Common/Sound/Backend/DSound/SdDS.hpp) | `SdWaveDataHdr_t` |
| [SdSeqPlyDS.cpp](../../../../../../../../../../../../src/System/Common/Sound/Backend/DSound/SdSeqPlyDS.cpp) | 12,425 bytes |
| [SdStrDS.cpp](../../../../../../../../../../../../src/System/Common/Sound/Backend/DSound/SdStrDS.cpp) | 18,951 bytes |
