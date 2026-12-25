# Cooperative story and challenges

[Roadmap](../README.md) · [Project handbook](../../README.md) · [Design brief](../../../EXPANDED_EDITION_DESIGN.md)

**Proposed work** · [online/src](../../tree/online/src/README.md) · [src/Game/Sequence/Ride](../../tree/src/Game/Sequence/Ride/README.md)

## Starting point

Direct LAN play uses full installations on each computer. The browser session program uses a separate rendering path. Cooperative checkpoint replacement can fail on an individual machine.

## Proposed change

Define a matrix for two, three and four PCs. Cover wired and wireless discovery, version mismatch, simultaneous picks, late controller connection, host start, displayed connection details and a guest leaving.

## Trial

Run a story checkpoint and compare the saved records across hosts and guests. In a separate fixture interrupt a write and test recovery using preserved data. Run a coin race with a tie and a clear winner.

## Evidence for completion

Every seat sees the same roster, stage and result. The host can explain checkpoint status from the UI, failures retain recoverable evidence and solo profiles remain separate. Keep results by device count.
