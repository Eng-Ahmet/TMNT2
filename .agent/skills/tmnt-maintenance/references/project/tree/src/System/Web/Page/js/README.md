# Browser bootstrap scripts

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/rules/web.md)

`src/System/Web/Page/js`

## Responsibility

args.js converts URL options into game arguments. The remaining scripts prepare module configuration, archive data and filesystem access.

## Where to start

Follow script order in the page. Inspect build.js.in for substituted build values, then trace init, module, wfs and wfsmgr for the selected provider.

## What to check

Start with no query options and then with range mode enabled. Check when the module starts relative to file preparation and inspect failure handling.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/System/Web/Page/js)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [args.js](../../../../../../../../../../../src/System/Web/Page/js/args.js) | 517 bytes |
| [build.js.in](../../../../../../../../../../../src/System/Web/Page/js/build.js.in) | 308 bytes |
| [datpac.js](../../../../../../../../../../../src/System/Web/Page/js/datpac.js) | `datpacLog` · `datpacNoteLoad` · `datpacLoad` |
| [init.js](../../../../../../../../../../../src/System/Web/Page/js/init.js) | `getWorkerFSMountPath` · `onWorkerFSReady` · `onWorkerFSMountReady` |
| [module.js](../../../../../../../../../../../src/System/Web/Page/js/module.js) | 1,974 bytes |
| [wfs.js](../../../../../../../../../../../src/System/Web/Page/js/wfs.js) | `getFS` · `getWORKERFS` · `onInitDummy` |
| [wfsmgr.js](../../../../../../../../../../../src/System/Web/Page/js/wfsmgr.js) | `allocWorkerFSDataBuff` · `freeWorkerFSDataBuff` · `initializeDummyWorkerFS` |
