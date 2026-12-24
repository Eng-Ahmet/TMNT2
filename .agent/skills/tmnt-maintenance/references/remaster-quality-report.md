# Initial quality report

Windows x86 uses RenderWare 3.7 and Direct3D 9 for 2D images, 3D models and skeletal animation. The audit counted 8,007 images with a longest side of at most 128 pixels, 7,340 repeats after the first identical occurrence and 376 candidates with larger images matching name and aspect ratio. Counts overlap and include repeated stage resources. No automatic replacements were made.

## Changes and tests

- Data matched within each group of 16 Elite Guard entries, 3 Hun entries and 4 Splinter entries. Eight IDs previously used generic material. The change selected existing matching layers at 14 locations in eight packages. Geometry, combat and UI stayed unchanged.
- The x86 mock-sheet test in tests/MaterialRouting.cpp passed basic assignments, weapon and wrong-size exclusions, alpha and menu protection. CMake Release and run_tmnt2.bat succeeded. The running file matched build 1EE255DD631E.
- Shredder’s selection image and text were readable. MainFont, Title and charselect logged enhanced=0. Other menu elements remain partially tested.
- Both builds reported 2560×1440 and MSAA 4. Log start to surface creation took 1.502 seconds before and 1.297 seconds after. One pre-character-load sample per build cannot establish a performance gain. No reliable same-fight FPS or memory comparison exists.

## Files and rollback

Changes covered src/Game/System/Texture/MaterialDetail.inl and tests/MaterialRouting.cpp. Additions included scripts/remaster/audit.py, the inventory, mapping, quality, progress and issues reports and remaster outputs. The historical launcher copied Release to game/TMNT2.exe. The current target is game/TMNT2_HD.exe.

The tested Phase1/pre-remaster-routing.zip contained source, test, previous executable DC539A74F41C and log. Recover it from the local preview archive if necessary. To roll back, close the game, compare the two source and test files against local changes, restore the intended revisions, rebuild Release and run run_tmnt2.bat. Use `run_tmnt2.bat native` for comparison alone. Hashes of both archives, three audio files, six video files and TMNT2_original.exe matched Phase1/runtime-inventory.csv.

## Gameplay sample

[Session excerpt](../../../../remaster/session-1.txt). The red Elite Guard, darker clones and player indicators were visible. Logs showed 52 enhanced map textures, 17,733 KiB on the texture counter and unscaled gg_guage. IDs 090, 085, 092, 076 and 083 loaded successfully. This sample cannot verify the eight additional variants.

At 23:14:57 Hun did not dash after 0.12 seconds and 0.77 distance units. At 23:15:16 Elite Guard dashed after 1.32 seconds and 7.94 units. Shadows recorded hits and misses. Repeated contact tests for one strike prevent direct miss-rate calculation.
