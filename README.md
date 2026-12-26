![TMNT 2 Battle Nexus Expanded Edition. A rain-soaked New York rooftop with four ribbons.](docs/branding/banner.png)

# TMNT 2 · Battle Nexus — Expanded Edition

**Windows fan modification by [Ahmet Asaad Hammoud · Eng-Ahmet](https://github.com/Eng-Ahmet)**

[![Estimated README views](https://hits.sh/github.com/Eng-Ahmet/TMNT2.svg?label=README%20views&color=83c732)](https://hits.sh/github.com/Eng-Ahmet/TMNT2/ "Approximate badge loads since v1.0.5")

[Latest release](https://github.com/Eng-Ahmet/TMNT2/releases/latest) · [Installation](#installation) · [التثبيت بالعربية](#arabic) · [Development](#development) · [Builds](https://github.com/Eng-Ahmet/TMNT2/actions/workflows/windows-release.yml)

I worked on this edition to bring friends back to Battle Nexus, whether they share a keyboard or play from separate PCs. My contributions include training and roster tools, local network play, QHD presentation, and the Windows installer and updater. I hope the original team and the rights holders get to see what their work inspired.

This is an independent fan project. The original game, characters, artwork, names and trademarks belong to their respective owners. This project has no official affiliation or endorsement. Credit goes to the original creators, the team at Konami, and the contributors to the [upstream PC project](https://github.com/xntrz/tmnt2). This repository documents the modifications. Please [open an issue](https://github.com/Eng-Ahmet/TMNT2/issues) for a correction or acknowledgement request. Keep personal files out of public reports.

![The Windows title screen at 2560 × 1440, with the mod credit and Multiplayer selected](docs/screenshots/expanded-title.png)

## Installation

<img src="docs/branding/setup.png" align="right" width="82" alt="Setup icon">

**[Download Setup.exe](https://github.com/Eng-Ahmet/TMNT2/releases/latest/download/Setup.exe)** · Windows x64 · Internet required · Allow 1.2 GiB of free space

1. Run **Setup.exe** and choose **English** or **العربية**. The game stays in English.
2. On a new PC, click **Install**. Setup downloads and verifies the [game data](https://github.com/Eng-Ahmet/TMNT2/releases/tag/data-v1), program and images, then extracts them.
3. Click **Play** or open the **TMNT 2 QHD** desktop shortcut. **TMNT2.exe** checks for updates, then opens the game in borderless fullscreen at the desktop resolution of the monitor under the pointer. If an update check fails, the installed game remains available offline.

**Already installed?** Close the game and run the latest Setup.exe. You can put it next to `run_tmnt2.bat` for automatic detection. If needed, use **Browse** to select the existing Expanded Edition folder. Click **Update** to keep your saves, co-op progress, settings and movies in place. Setup reuses verified data, backs up replaced files under `build/updates/backup-*` and reuses the desktop shortcut. A separate new folder starts with fresh progress.

The downloadable data has empty movie volumes and lacks optional music and voice packs. Setup cannot restore those recordings.

![Online installer in English](docs/screenshots/online-setup-en.png)

<a id="arabic"></a>
### التثبيت بالعربية

**تطوير النسخة المعدّلة — Ahmet Asaad Hammoud · Eng-Ahmet**

اختر **العربية** أو **English** أعلى نافذة التثبيت. ستبقى اللعبة بالإنجليزية.

1. حمّل [Setup.exe](https://github.com/Eng-Ahmet/TMNT2/releases/latest/download/Setup.exe) وحده على جهاز ويندوز 64 بت. يلزم اتصال بالإنترنت ومساحة فارغة لا تقل عن 1.2 جيجابايت.
2. على جهاز جديد، اضغط **تثبيت**. سينزّل المثبّت بيانات اللعبة والبرنامج والصور ويتحقق منها ويفك ضغطها تلقائيًا.
3. اضغط **تشغيل اللعبة** أو استخدم اختصار **TMNT 2 QHD** على سطح المكتب. يفحص المشغّل التحديثات ثم يفتح اللعبة بملء الشاشة من دون إطار، بدقة سطح المكتب على الشاشة التي يوجد عليها مؤشر الفأرة. إذا تعذّر فحص التحديثات، يمكنك تشغيل النسخة المثبّتة دون اتصال.

**اللعبة مثبّتة بالفعل؟** أغلقها وشغّل أحدث ملف Setup.exe. يمكنك وضعه بجوار `run_tmnt2.bat` ليتعرّف على النسخة تلقائيًا. إذا لزم الأمر، اضغط **تصفح** واختر مجلد النسخة المعدّلة الحالية. اضغط **تحديث** للاحتفاظ بالحفظ الفردي والجماعي والإعدادات والفيديوهات. يستخدم المثبّت ملفات البيانات السليمة والاختصار الموجود ويحفظ نسخة من الملفات المستبدلة داخل `build/updates/backup-*`. اختيار مجلد جديد يبدأ بحفظ جديد.

يمكن توصيل يد التحكم أثناء تشغيل اللعبة. في شاشة الغرف استخدم الأسهم أو العصا اليسرى، واضغط **A** أو **×** للانضمام وتأكيد الجاهزية. يبدأ المضيف المباراة بزر **Start** أو **Options** بعد جاهزية الجميع.

ملفات الفيديو المتاحة للتنزيل فارغة، والنسخة لا تتضمن حزم الموسيقى والأصوات الاختيارية.

هذا تعديل مستقل غير رسمي. أتمنى أن يصل إلى فريق اللعبة الأصلي، مع حفظ حقوق أصحاب اللعبة والشخصيات والعلامات.

![المثبّت بالعربية مع اختيار وجهة التثبيت واللغة](docs/screenshots/online-setup.png)

## Play

- **Training** offers 87 roster choices, including variants. Some actions are adapted for player control. Fugitoid has movement only. See the [roster](.agent/skills/tmnt-maintenance/references/ALL_CHARACTER_ROSTER.md) and [known limitations](.agent/skills/tmnt-maintenance/references/KNOWN_ISSUES.md).
- **Gamepads** can connect after launch. In Multiplayer use the D-pad or left stick to select a room. Press **A / Cross** to join or toggle readiness, **B / Circle** to go back and **Start / Options** to start as host. Click the right stick for connection details. [USB and controller bindings](.agent/rules/lan.md#controllers-on-windows).
- **Multiplayer** discovers rooms on the same LAN or Wi-Fi. Each PC needs a full matching installation and renders locally. Up to four players can join story sessions. Press **Tab** to inspect the connection and checkpoint status.
- **Coin races** use collected medals to decide the result. A shared top score is a tie. See the [room and control guide](.agent/rules/lan.md).

## Windows v1.0.7

The four turtles have new full-body artwork. The twelve main portraits now use the menu background directly. Training removes the black boxes around 75 additional characters. In mobile CPU modes, opponents can jump toward higher ground, follow airborne players and use a second jump when their move set allows it.

Close the game on both PCs and reopen it while online to receive the same update. A new installation only needs [Setup.exe](https://github.com/Eng-Ahmet/TMNT2/releases/latest/download/Setup.exe).

تضم النسخة رسومات جديدة للسلاحف الأربع وخلفيات شفافة للشخصيات. يستطيع خصم التدريب القفز نحو اللاعب وملاحقته إلى الأماكن المرتفعة بحسب قدرات الشخصية. للحصول على التحديث، أغلق اللعبة على الجهازين ثم شغّلها مجددًا مع الاتصال بالإنترنت.

The game opens borderless on the display under the pointer. Run `TMNT2.exe --safe` to keep fullscreen with extra texture detail, sharpening and multisampling disabled. Windows paths and shortcuts support mixed scripts. This build is unsigned. If Windows blocks the publisher, keep security protections enabled and wait for a trusted signed build.

The Windows update includes [twelve coordinated selection cards](assets/portraits/edition/), [five material sheets](assets/materials/edition/) and color adjustments for 167 matching PC packages. The game applies the adjustments in memory and preserves the original archives. See the [art direction and Blender workflow](.agent/rules/visual-style.md).

تفتح اللعبة بملء الشاشة على الشاشة التي يوجد بها مؤشر الفأرة، وتدعم مسارات التثبيت والاختصارات المجلدات العربية ومتعددة اللغات. يضم التحديث ١٢ بطاقة شخصيات موحّدة وتحسينات للخامات مع الحفاظ على أرشيف اللعبة الأصلي. لمشاكل العرض، استخدم `TMNT2.exe --safe`. هذا الإصدار غير موقّع. إذا منع Windows التطبيق بسبب الناشر، اترك الحماية مفعّلة وانتظر النسخة الموقّعة.

## Project files and future plans

**[Project handbook](.agent/skills/tmnt-maintenance/references/project/README.md)** · [Source tree](.agent/skills/tmnt-maintenance/references/project/tree/README.md) · [Artwork and file locations](assets/README.md) · [Roadmap](.agent/skills/tmnt-maintenance/references/project/roadmap/README.md)

The handbook maps each source directory to its responsibilities, relevant files and checks. The [design brief](.agent/skills/tmnt-maintenance/references/EXPANDED_EDITION_DESIGN.md) and roadmap describe proposed work, including a model inspector, World Builder and the NYC Underground prototype.

On the development PC, open `assets/index.html` for the offline image and model browser. The full editable library lives inside the project at `AssetWorkshop/`. Each character, stage and package folder has an English README with links to its files. The [workshop guide](.agent/rules/asset-workshop.md) lists the required local inputs, which are separate from the public source checkout.

## Development

<img src="docs/branding/shell.png" align="right" width="82" alt="Expanded Edition game icon">

[Source repository](https://github.com/Eng-Ahmet/TMNT2) · [Project guide](AGENTS.md) · [Windows build](.agent/rules/windows.md) · [Network helpers](.agent/rules/online.md) · [Installer and release workflow](.agent/rules/github-setup.md) · [Edition artwork](docs/branding/cover.png)

Builds run on pushes and pull requests to `main`. Stable tags such as `v1.0.1` run the tests and publish the Windows installer, code update and SHA-256 checksums. The updater verifies the release digest and allowed paths. It relies on this GitHub release account. The installer has no separate publisher signature.
