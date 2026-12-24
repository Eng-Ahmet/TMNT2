# PC asset inventory

[Detailed records](../../../../remaster/inventory.csv) · [Character and stage links](../../../../remaster/links.csv) · [Texture and motion errors](../../../../remaster/errors.csv) · [Category table](remaster-progress.md)

Run `python -B scripts/remaster/audit.py` from the repository root with Pillow and assertions enabled. The original scan included hidden files, source, tools and build outputs and skipped its three output CSVs. The current script also skips .git, Phase1 and UltraAudit. Logs and build files change over time.

| Layer | Count | Coverage |
|---|---:|---|
| AFS | 237 + 1 | Main and English archives. Main names come from the NA list. |
| LPAC | 229 inside both archives, 3 standalone | Includes touch, trial and logo packages |
| Texture dictionaries | 2,023 | 10,313 main images and 9 standalone, with mip counts |
| Geometry | 2,376 | 1,000 MODEL, 711 MAP_MODEL, 321 MODEL_BSP, 344 MODEL_TOON. Some are parts of one object. |
| Motion | 8,664 | Headers, key counts and durations. Also 433 UV and 17 2D animations. |
| Effects | 1,260 | EFFECT blocks counted separately from effect images |
| Audio | 3 | KSS containers. Individual recordings were not separated. |

Each row describes a file or a nested component. Avoid summing nested sizes. `file` identifies the container, `package` the logical path, `offset` the byte position, `usage` the inferred block use and `set_or_rig` the dictionary or motion set. Groups are estimates. One image can serve several purposes. Blank dimensions are unavailable or inapplicable.

`duplicate_row` points to the first identical hash. `larger_candidate_row` points to a larger image with matching name, dictionary and aspect ratio. Row one contains headings. Names alone cannot establish interchangeability and a missing candidate does not rule out an alternative. Inspect small images in context, including intentional masks and gradients. No assets were deleted.
