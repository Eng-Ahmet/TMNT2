# Rooms, transport and remote play

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/lan.md)

`online/src`

## Responsibility

lan.rs supplies direct play. main.rs and rooms.rs support the session program. The Windows game presents its own room and connection controls.

## Where to start

For a missing room trace discovery from the local adapter to the in-game list. For a stalled session trace join, seat reservation, ready state and start separately.

## What to check

Use matching builds. Check host and guest on different machines, a reconnect, a duplicate character request, a coin race and story checkpoint persistence.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../online/src)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [lan.rs](../../../../../../../../online/src/lan.rs) | `fail` · `play` · `validate` |
| [main.rs](../../../../../../../../online/src/main.rs) | `Room` · `pad` · `guest` |
| [rooms.rs](../../../../../../../../online/src/rooms.rs) | `Network` · `parse` · `test` |
