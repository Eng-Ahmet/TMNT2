# Playback backend selection

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/rules/game-architecture.md)

`src/System/Common/Sound/Backend`

## Responsibility

The backend directories group device-specific sequence and stream implementations. The selected build decides which implementation is active.

## Where to start

Check CMake and the platform sound device before opening the matching SdSeqPly or SdStr code. Determine whether the request represents a short sound or a stream.

## What to check

Measure whether a request reaches the selected backend and whether the handle is released. Compare pause and resume behavior across the two playback paths.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/System/Common/Sound/Backend)

## Inside this directory

- [DirectSound playback](DSound/README.md) · `DSound`
- [OpenAL playback](OpenAL/README.md) · `OpenAL`
