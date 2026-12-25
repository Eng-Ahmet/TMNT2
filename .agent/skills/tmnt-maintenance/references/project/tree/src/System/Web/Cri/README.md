# Web archive compatibility

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/web-cri.md)

`src/System/Web/Cri`

## Responsibility

This layer supplies a limited CRI filesystem interface for the web target. Its presence does not establish support for all native media APIs.

## Where to start

Match a requested symbol to a declaration in inc and a definition in src. Distinguish implemented filesystem operations from compatibility stubs.

## What to check

Trace one known archive member through open, seek and read. Check unsupported operations separately before promising browser feature parity.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/System/Web/Cri)

## Inside this directory

- [Web middleware declarations](inc/README.md) · `inc`
- [Web middleware implementation](src/README.md) · `src`
