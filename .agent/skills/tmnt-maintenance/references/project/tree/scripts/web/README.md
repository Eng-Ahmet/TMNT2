# Local web serving

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/web.md)

`scripts/web`

## Responsibility

serve-range.bat provides the serving entry point for browser builds that access resources by byte range.

## Where to start

Locate the web output directory and inspect the server arguments. Compare the requested asset paths with the actual files under the served root.

## What to check

Inspect a partial data request and verify it returns the requested byte range. Test a new browser session so a cache cannot hide a missing file.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../scripts/web)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [serve-range.bat](../../../../../../../../scripts/web/serve-range.bat) | 453 bytes |
