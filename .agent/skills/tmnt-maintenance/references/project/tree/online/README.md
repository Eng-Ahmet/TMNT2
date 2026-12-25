# Two multiplayer programs

[Handbook](../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../.agent/rules/lan.md)

`online`

## Responsibility

The Cargo package builds tmnt-lan for full installations on each PC and tmnt-session for browser guests sharing one rendered game. The two programs have different clients and bandwidth needs.

## Where to start

Use Cargo.toml to locate the binary targets. The Kora dependency points to a local checkout prepared by scripts/build-online.ps1. Check its pinned revision before debugging dependency errors.

## What to check

Build the intended binary and check its deployed version on both devices. A browser stream test cannot establish that two local simulations stay synchronized.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../online)

## Inside this directory

- [Rooms, transport and remote play](src/README.md) · `src`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [Cargo.lock](../../../../../../../online/Cargo.lock) | 19,930 bytes |
| [Cargo.toml](../../../../../../../online/Cargo.toml) | 430 bytes |
| [guest.html](../../../../../../../online/guest.html) | 3,628 bytes |
