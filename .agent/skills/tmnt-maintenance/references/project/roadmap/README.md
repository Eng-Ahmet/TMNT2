# Expanded Edition roadmap

[Project handbook](../README.md) · [Campaign and editor design](../../EXPANDED_EDITION_DESIGN.md)

These are proposals from the design brief, organized into independently testable steps. The numbering suggests a reading order. Release dates, staffing and delivery commitments have not been set.

| Proposed step | What would demonstrate progress |
| --- | --- |
| [Asset identity and coverage](01-asset-catalog/README.md) | Each sampled record resolves back to the same bytes. |
| [Model, skeleton and motion inspection](02-models-motion/README.md) | The sample retains its orientation and attachments. |
| [Training and fighter parity](03-training/README.md) | The replay log identifies the actual motion, effect and resulting contact where required. |
| [World Builder prototype](04-world-builder/README.md) | A valid scene survives two round trips without drift. |
| [NYC Underground prototype](05-nyc-underground/README.md) | The player can finish, replay and resume the loop from a supported checkpoint. |
| [Missions, awards and narrative](06-missions/README.md) | The objective order is deterministic, repeated completion cannot duplicate a reward and the next supported load preserves prior progress. |
| [Cooperative story and challenges](07-lan/README.md) | Every seat sees the same roster, stage and result. |
| [Connecting additional regions](08-world-expansion/README.md) | Repeated travel has bounded memory use, no dangling references and stable progress flags. |
| [Compatibility, packaging and future release](09-release/README.md) | Record build and file hashes, the machines tested and unresolved issues. |

## Dependencies

Resolve asset identity before building the model inspector or editing system. Treat the first playable area as the test for the map format. Mission persistence and network recovery need reproducible isolated saves before expanding the number of regions. Compatibility checks apply throughout.

For a progress entry, record the date, build identifier, test input, expected outcome, observed outcome and path to evidence. Keep failed observations visible. A new plan becomes an implementation claim only after an observable change and a matching test.
