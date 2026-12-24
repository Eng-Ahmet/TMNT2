![TMNT 2 Battle Nexus Expanded Edition. A rain-soaked New York rooftop with four ribbons.](docs/branding/banner.png)

# TMNT 2 · Battle Nexus — Expanded Edition

**Windows fan modification by [Ahmet Asaad Hammoud · Eng-Ahmet](https://github.com/Eng-Ahmet)**

[Latest release](https://github.com/Eng-Ahmet/TMNT2/releases/latest) · [Installation](#installation) · [التثبيت بالعربية](#arabic) · [Development](#development) · [Builds](https://github.com/Eng-Ahmet/TMNT2/actions/workflows/windows-release.yml)

I worked on this edition to bring friends back to Battle Nexus, whether they share a keyboard or play from separate PCs. My contributions include training and roster tools, local network play, QHD presentation, and the Windows installer and updater. I hope the original team and the rights holders get to see what their work inspired.

This is an independent fan project. The original game, characters, artwork, names and trademarks belong to their respective owners. This project has no official affiliation or endorsement. Credit goes to the original creators, the team at Konami, and the contributors to the [upstream PC project](https://github.com/xntrz/tmnt2). This repository documents the modifications. Please [open an issue](https://github.com/Eng-Ahmet/TMNT2/issues) for a correction or acknowledgement request. Keep personal files out of public reports.

![The Windows title screen at 2560 × 1440, with the mod credit and Multiplayer selected](docs/screenshots/expanded-title.png)

## Installation

<img src="docs/branding/setup.png" align="right" width="82" alt="Setup icon">

Choose **English** or **العربية** at the top of any installer. This changes only the installer. The game stays in English.

Use Windows x64, a writable local folder and at least 1 GiB of free space. Choose a **new destination**. A new installation leaves previous saves in their original folder.

| What you have | What to do |
| --- | --- |
| An empty PC and your personal full installer | Copy **TMNT2-Setup.exe** alone. Run it and choose **Install**. It includes game data and can install offline. |
| Your personal portable ZIP | Extract it and run **run_tmnt2.bat**. Its **Setup.exe** can also verify the package or install it to a new folder. |
| Your original game files and internet | Run [Setup-Online.exe](https://github.com/Eng-Ahmet/TMNT2/releases/latest/download/Setup-Online.exe). Confirm or select the folder containing `TMNT.DAT` or its parent. The installer downloads the program and missing images from GitHub automatically. No manual archive download is required. |
| An existing installation with startup updates | Launch **run_tmnt2.bat** to check for a newer stable release before play. If the check fails, the last working version is available offline. |

The public downloads exclude retail game data, saves and personal bundles. The public installer cannot supply missing retail content. To prepare your own full installer from a compatible local copy, follow the [packaging guide](.agent/rules/github-setup.md). Some personal builds have empty movie volumes or lack optional voice and music files. The updater cannot restore missing media.

![Online installer in English](docs/screenshots/online-setup-en.png)

<a id="arabic"></a>
### التثبيت بالعربية

**تطوير النسخة المعدّلة — Ahmet Asaad Hammoud · Eng-Ahmet**

اختر **العربية** أو **English** أعلى نافذة التثبيت. ستبقى اللعبة بالإنجليزية.

على جهاز جديد، انقل المثبّت الشخصي الكامل `TMNT2-Setup.exe` وحده، واختر مجلدًا جديدًا ثم اضغط **تثبيت**. يمكنك إلغاء تنزيل التحديث أثناء التثبيت إذا لم يتوفر الإنترنت.

إذا كانت ملفات اللعبة الأصلية موجودة عندك، افتح [المثبّت عبر الإنترنت](https://github.com/Eng-Ahmet/TMNT2/releases/latest/download/Setup-Online.exe). تأكد من مسار المجلد الذي يحتوي على `TMNT.DAT` ثم اضغط **تثبيت**. ينزّل المثبّت ملفات التشغيل وأرشيف الصور الناقص من GitHub تلقائيًا. لا تحتاج إلى تنزيل ملف مضغوط بنفسك. افتح `run_tmnt2.bat` لتحديث اللعبة قبل التشغيل.

هذا تعديل مستقل غير رسمي. أتمنى أن يصل إلى فريق اللعبة الأصلي، مع حفظ حقوق أصحاب اللعبة والشخصيات والعلامات.

![المثبّت بالعربية مع اختيار مجلد اللعبة واللغة](docs/screenshots/online-setup.png)

## Play

- **Training** offers 87 roster choices, including variants. Some actions are adapted for player control. Fugitoid has movement only. See the [roster](.agent/skills/tmnt-maintenance/references/ALL_CHARACTER_ROSTER.md) and [known limitations](.agent/skills/tmnt-maintenance/references/KNOWN_ISSUES.md).
- **Multiplayer** discovers rooms on the same LAN or Wi-Fi. Each PC needs a full matching installation and renders locally. Up to four players can join story sessions. Press **Tab** to inspect the connection and checkpoint status.
- **Coin races** use collected medals to decide the result. A shared top score is a tie. See the [room and control guide](.agent/rules/lan.md).

## Development

<img src="docs/branding/shell.png" align="right" width="82" alt="Expanded Edition game icon">

[Source repository](https://github.com/Eng-Ahmet/TMNT2) · [Project guide](AGENTS.md) · [Windows build](.agent/rules/windows.md) · [Network helpers](.agent/rules/online.md) · [Installer and release workflow](.agent/rules/github-setup.md) · [Edition artwork](docs/branding/cover.png)

Builds run on pushes and pull requests to `main`. Stable tags such as `v1.0.1` run the tests and publish the Windows installer, code update and SHA-256 checksums. The updater verifies the release digest and allowed paths. It relies on this GitHub release account. The installer has no separate publisher signature.
