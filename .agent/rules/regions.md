# Select the PC game region

Inspect the original game directory before configuring either platform. The North American and European releases differ in UI and some gameplay details.

| Files in a complete retail installation | CMake setting |
|---|---|
| Any of TMNTF.DAT, TMNTG.DAT, TMNTI.DAT or TMNTS.DAT | EU, `-DOPT_EU_BUILD=ON` |
| None of those language archives | North America, `-DOPT_EU_BUILD=OFF` |

If the installation is incomplete, confirm its region before relying on missing files. Keep the original data intact.
