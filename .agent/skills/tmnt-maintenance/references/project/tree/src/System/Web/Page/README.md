# Browser launch page

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/web.md)

`src/System/Web/Page`

## Responsibility

The page supplies the HTML and CSS around the game canvas and loads scripts that prepare the WebAssembly runtime.

## Where to start

Inspect index.html to see which scripts run before the module starts. Compare the generated release output with source styles and the build configuration.

## What to check

Check a fresh page load, local asset selection, canvas focus and resize. Confirm that a failed data request leaves a useful indication to the user.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/System/Web/Page)

## Inside this directory

- [Browser identity images](img/README.md) · `img`
- [Browser bootstrap scripts](js/README.md) · `js`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [index.html](../../../../../../../../../../src/System/Web/Page/index.html) | 1,457 bytes |
| [styles.css](../../../../../../../../../../src/System/Web/Page/styles.css) | 2,020 bytes |
