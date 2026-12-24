![TMNT 2 Battle Nexus Expanded Edition. A rain-soaked New York rooftop with four ribbons.](docs/branding/banner.png)

# TMNT 2 · Battle Nexus — Expanded Edition

**Windows fan modification by [Ahmet Asaad Hammoud · Eng-Ahmet](https://github.com/Eng-Ahmet)**

[Latest release](https://github.com/Eng-Ahmet/TMNT2/releases/latest) · [Installation](#installation) · [التثبيت بالعربية](#arabic) · [Development](#development) · [Builds](https://github.com/Eng-Ahmet/TMNT2/actions/workflows/windows-release.yml)

I worked on this edition to bring friends back to Battle Nexus, whether they share a keyboard or play from separate PCs. My contributions include training and roster tools, local network play, QHD presentation, and the Windows installer and updater. I hope the original team and the rights holders get to see what their work inspired.

This is an independent fan project. The original game, characters, artwork, names and trademarks belong to their respective owners. This project has no official affiliation or endorsement. Credit goes to the original creators, the team at Konami, and the contributors to the [upstream PC project](https://github.com/xntrz/tmnt2). This repository documents the modifications. Please [open an issue](https://github.com/Eng-Ahmet/TMNT2/issues) for a correction or acknowledgement request. Keep personal files out of public reports.

![The Windows title screen at 2560 × 1440, with the mod credit and Multiplayer selected](docs/screenshots/expanded-title.png)

## Installation

<img src="docs/branding/setup.png" align="right" width="82" alt="Setup icon">

**[Download Setup.exe](https://github.com/Eng-Ahmet/TMNT2/releases/latest/download/Setup.exe)** · Windows x64 · Internet required · Allow 1.2 GiB of free space

1. Run **Setup.exe** and choose **English** or **العربية**. The game stays in English.
2. Keep the suggested new folder or choose a writable destination. Click **Install**. Setup downloads and verifies the [game data](https://github.com/Eng-Ahmet/TMNT2/releases/tag/data-v1), program and images, then extracts them. You need only the installer, even on an empty PC.
3. Click **Play** or open the **TMNT 2 QHD** desktop shortcut. The installed **TMNT2.exe** checks for updates before starting at 2560 × 1440. If an update check fails, the installed game remains available offline.

Existing installations and saves stay in place. The available game data has empty movie volumes and lacks optional music and voice packs. Setup cannot restore those recordings.

![Online installer in English](docs/screenshots/online-setup-en.png)

<a id="arabic"></a>
### التثبيت بالعربية

**تطوير النسخة المعدّلة — Ahmet Asaad Hammoud · Eng-Ahmet**

اختر **العربية** أو **English** أعلى نافذة التثبيت. ستبقى اللعبة بالإنجليزية.

1. حمّل [Setup.exe](https://github.com/Eng-Ahmet/TMNT2/releases/latest/download/Setup.exe) وحده على جهاز ويندوز 64 بت. يلزم اتصال بالإنترنت ومساحة فارغة لا تقل عن 1.2 جيجابايت.
2. اترك مجلد التثبيت المقترح أو اختر مجلدًا جديدًا ثم اضغط **تثبيت**. سينزّل المثبّت بيانات اللعبة والبرنامج والصور ويتحقق منها ويفك ضغطها تلقائيًا. لا تحتاج إلى نسخة سابقة أو تنزيل أرشيف يدويًا.
3. اضغط **تشغيل اللعبة** أو استخدم اختصار **TMNT 2 QHD** على سطح المكتب. يفحص المشغّل التحديثات قبل بدء اللعبة بدقة 2560 × 1440.

يمكن توصيل يد التحكم أثناء تشغيل اللعبة. في شاشة الغرف استخدم الأسهم أو العصا اليسرى، واضغط **A** أو **×** للانضمام وتأكيد الجاهزية. يبدأ المضيف المباراة بزر **Start** أو **Options** بعد جاهزية الجميع.

تبقى النسخة القديمة وملفات الحفظ في مكانها. ملفات الفيديو المتاحة فارغة، والنسخة لا تتضمن حزم الموسيقى والأصوات الاختيارية.

هذا تعديل مستقل غير رسمي. أتمنى أن يصل إلى فريق اللعبة الأصلي، مع حفظ حقوق أصحاب اللعبة والشخصيات والعلامات.

![المثبّت بالعربية مع اختيار وجهة التثبيت واللغة](docs/screenshots/online-setup.png)

## Play

- **Training** offers 87 roster choices, including variants. Some actions are adapted for player control. Fugitoid has movement only. See the [roster](.agent/skills/tmnt-maintenance/references/ALL_CHARACTER_ROSTER.md) and [known limitations](.agent/skills/tmnt-maintenance/references/KNOWN_ISSUES.md).
- **Gamepads** can connect after launch. In Multiplayer use the D-pad or left stick to select a room. Press **A / Cross** to join or toggle readiness, **B / Circle** to go back and **Start / Options** to start as host. Click the right stick for connection details. [USB and controller bindings](.agent/rules/lan.md#controllers-on-windows).
- **Multiplayer** discovers rooms on the same LAN or Wi-Fi. Each PC needs a full matching installation and renders locally. Up to four players can join story sessions. Press **Tab** to inspect the connection and checkpoint status.
- **Coin races** use collected medals to decide the result. A shared top score is a tie. See the [room and control guide](.agent/rules/lan.md).

## Development

<img src="docs/branding/shell.png" align="right" width="82" alt="Expanded Edition game icon">

[Source repository](https://github.com/Eng-Ahmet/TMNT2) · [Project guide](AGENTS.md) · [Windows build](.agent/rules/windows.md) · [Network helpers](.agent/rules/online.md) · [Installer and release workflow](.agent/rules/github-setup.md) · [Edition artwork](docs/branding/cover.png)

Builds run on pushes and pull requests to `main`. Stable tags such as `v1.0.1` run the tests and publish the Windows installer, code update and SHA-256 checksums. The updater verifies the release digest and allowed paths. It relies on this GitHub release account. The installer has no separate publisher signature.
