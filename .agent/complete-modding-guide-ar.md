# الدليل الشامل للمشروع والتعديل والحركات — TMNT 2: Battle Nexus (Expanded Edition)

هذا الدليل يجمع في مكان واحد: **كل ما تم تنفيذه**، **تقسيم الملفات**، **كل الحركات والأكشن المتاحة في اللعبة**، **نظام الكرات والتصادم والقدرات السحرية**، و**دليل عملي سريع لمعرفة أين وكيف تعدّل أي جزء في اللعبة**.

---

## 1. ملخص ما تم تنفيذه وتحديثه في المشروع

1. **إصلاح نظام الدفش (`STATUS_PUSH`) لـ Hun وباقي الشخصيات القوية:**
   - إصلاح خطأ في `src/Game/Component/Module/ToGimmickMessageModule.cpp` حيث كان الشرط يتحقق من متغير قديم `bIsPushStatus` بعد الخروج إلى `STATUS_IDLE` مما يترك سرعة الركض `6.5` فعالة ويجعل الشخصية تنزلق تلقائياً بدون ضغط أي زر.
   - تقليص نصف قطر كرة التصادم الجسدي (`BodyHit`) لـ Hun في `src/Game/Component/Player/ConcretePlayerCharacter/Hun.cpp` من `1.00m` إلى `0.60m` (مطابق لرافائيل وكيسي) حتى يلامس جدار الصخرة مباشرةً دون أن تدفعه كرة التصادم جانبياً.
   - ضبط `Hun::CPush` لتثبيت الاتجاه عمودياً على وجه الصخرة ضمن زاوية السماح (`29.88°`) وتصفير السرعة فور إفلات الزر أو الالتفاف.
2. **تحديث شاشة اختيار الشخصيات بخامات أصلية مطابقة للعبة:**
   - إنشاء `src/Game/Sequence/Menu/CustomCharSelectData.hpp` يحوي:
     - `s_auCustomTurnBGRA[4][128*256]`: أشرطة الخانات `1..4` الملونة المائلة (بنفسجي لـ Shredder، أزرق لـ Usagi، برتقالي لـ Elite Guard، أحمر لـ Hun) مبنية من قوالب الأشرطة الأصلية مع أسماء بخط هندسي أسود مائل بنفس زوايا اللعبة (`-12.1°`, `+0.3°`, `-4.1°`, `+1.7°`).
     - `s_auCustomNameBGRA[4][128*16]`: لوحات الأسماء العلوية بنفس تدرج الألوان والحدود والظل لأسماء السلاحف الأصلية.
   - ربطها في `src/Game/Sequence/Menu/CharacterSelectSequence.cpp` وحذف رسم النص العادي القديم (`CGameFont::Show`).
3. **توحيد مجلدات التشغيل في مكان واحد:**
   - نسخ ملفات التشغيل الأصلية النظيفة إلى `tmnt2\game\` وإضافة `/game/` و`*.log` إلى `.gitignore`.
   - تحديث `run_tmnt2.bat` لاستخدام مسارات نسبية (`%~dp0game`) بدل المسار الخارجي الطويل.
   - تحديث عنوان نافذة اللعبة في `src/System/PC/PCSystem.cpp` إلى `TMNT 2: Battle Nexus - Expanded Edition`.
   - تحديث `README.md` وجميع ملفات `.agent/`.

---

## 2. تقسيم ملفات المشروع (أين يوجد كل شيء)

```text
tmnt2/
├── game/                              # مجلد تشغيل اللعبة الموحّد (مُستبعد من Git)
│   ├── TMNT.DAT / TMNTE.DAT           # الأرشيفات الأصلية للعبة (للقراءة فقط!)
│   ├── WaveData.bin / SeData.bin      # ملفات الأصوات الأصلية
│   ├── TMNT2V00..05.DAT / TMNT2.ini   # بيانات وإعدادات اللعبة
│   ├── tmntsave.dat                   # ملف الحفظ
│   ├── TMNT2_original.exe             # نسخة احتياطية من ملف التشغيل الأصلي
│   ├── TMNT2.exe                      # يُنسخ تلقائياً بواسطة run_tmnt2.bat
│   └── tmnt2_debug.log                # سجل التشخيص الحي عند التشغيل بـ -dbg
│
├── bin/win/d3d9/release/TMNT2.exe     # ناتج البناء (Release)
├── build/win_vs2026/                  # ملفات مشروع CMake / Visual Studio
├── run_tmnt2.bat                      # سكربت النسخ والتشغيل بضغطة واحدة
├── data/portraits/                    # الصور المصدرية JPG لوجوه الشخصيات الجديدة
│
├── src/
│   ├── System/PC/
│   │   ├── main.cpp                   # نقطة البداية ومعالجة وسائط التشغيل (-wnd -noeval -dbg)
│   │   ├── PCSystem.cpp               # إنشاء النافذة واسم التطبيق (WND_NAME / WND_CLASS)
│   │   └── PCDebug.cpp                # نافذة الكونسول وتسجيل tmnt2_debug.log
│   │
│   ├── Game/System/
│   │   ├── Character/Character.cpp    # الفيزياء، التصادم، تشغيل الحركات، وخريطة تحويل أسماء الحركات (ChangeMotion)
│   │   ├── Hit/
│   │   │   ├── BodyHitManager.cpp     # تصادم كرات الأجسام (BodyHit) بين الشخصيات والصخور
│   │   │   ├── BodyHitData.hpp/.cpp   # بيانات كرة الجسم (نصف القطر والموقع)
│   │   │   └── HitAttackManager.cpp   # نظام حساب ضربات الهجوم والضرر (HitAttack / HitCatch)
│   │   └── DataLoader/                # تحميل حزم .lpac من TMNT.DAT (وميزة RegistEntityOnly)
│   │
│   ├── Game/Component/Player/
│   │   ├── PlayerID.hpp/.cpp          # أرقام وأسماء جميع الشخصيات الـ 12 (ID_MAX = 12)
│   │   ├── PlayerTypes.hpp            # كل حالات STATUS وأعلام FLAG وأسماء MOTIONNAMES
│   │   ├── PlayerCharacter.cpp        # إنشاء الشخصيات، CalcAttackPower، CheckAttackConnect، السجل التشخيصي
│   │   ├── PlayerStateMachine.cpp     # ماكينة الحالات (تبديل وتنفيذ الـ Status)
│   │   ├── PlayerUtil.cpp             # تحديد الشخصيات القوية (Push) والتقنية (Console) والأصوات
│   │   ├── CarryConfig.hpp            # إعدادات عظمة الرأس وارتفاع الحمل لكل شخصية إضافية
│   │   ├── Manipulator.cpp            # قراءة أزرار اللاعب وتحويلها لحالات (حركة، هجوم، داش، قفز، دفاع، دفش)
│   │   ├── ConcretePlayerStatus/
│   │   │   ├── PlayerStatusBasic.cpp  # Idle, Walk, Run, Dash, DashCancel, DashFinish, Down, Tumbler
│   │   │   ├── PlayerStatusJump.cpp   # JumpReady, Jump, Jump2nd, JumpWall, Aerial, Touchdown
│   │   │   ├── PlayerStatusGuard.cpp  # GuardReady, Guard, GuardBack, GuardImpact, GuardFinish
│   │   │   ├── PlayerStatusAttack.cpp # كل حالات الكومبو A..AABBC, AttackBCharge, AttackB, AttackRun, AttackKnife
│   │   │   ├── PlayerStatusThrow.cpp  # LiftChallenge, LiftSuccess, Lift, LiftWalk, Throw, ThrowBack
│   │   │   └── PlayerStatusDamage.cpp # Knock, Flyaway, CrashWall, Dindle, Stun, Sleep, Bind, Freeze
│   │   └── ConcretePlayerCharacter/
│   │       ├── BossAbilityUtil.hpp    # أدوات مشتركة: FireMagic، FindNearestEnemy، CBossChainAttack، HideChargeAura
│   │       ├── Shredder.hpp/.cpp      # شريدر (ID_HOMELANDER)
│   │       ├── MiyamotoUsagi.hpp/.cpp # أوساغي (ID_USAGI)
│   │       ├── EliteGuard.hpp/.cpp    # حارس النخبة (ID_ELITE_GUARD)
│   │       ├── Hun.hpp/.cpp           # هَن (ID_HUN)
│   │       └── Leonardo/Raphael/Michelangero/Donatello/Slashuur/Casey/Karai/Splinter
│   │
│   ├── Game/Component/Module/
│   │   ├── ToGimmickMessageModule.cpp # تفعيل الدفش (Powerfull) وتفعيل الكونسول (Console) والأرضيات التفاعلية
│   │   └── AccumulateModule.cpp       # هالة الشحن (Charge Aura)
│   │
│   ├── Game/Component/Effect/
│   │   ├── Magic.cpp / MagicManager.cpp # الكرات السحرية والمقذوفات والموجات (إعادة توجيه ضربات اللاعب للعدو)
│   │   └── EffectManager.cpp          # المؤثرات البصرية (دخان، وميض سيف، انتقال آني)
│   │
│   ├── Game/Component/Gimmick/
│   │   ├── ConcreteGimmick/PushingGimmick.cpp     # الصخور القابلة للدفع (2x2 و 3x3)
│   │   ├── MoveStrategy/PushingGimmickMove.cpp    # فيزياء دفع الصخرة وزاوية الدفع (15°)
│   │   └── ConcreteGimmick/ConsoleGimmick.cpp     # أجهزة الكونسول القابلة للاختراق
│   │
│   └── Game/Sequence/
│       ├── Menu/CharacterSelectSequence.cpp       # شاشة اختيار الشخصيات
│       ├── Menu/ShredderPortraitData.hpp          # بكسلات صور الشخصيات (128x256)
│       ├── Menu/CustomCharSelectData.hpp          # بكسلات أشرطة الخانات (128x256) ولوحات الأسماء (128x16)
│       └── Result/ResultSequence.cpp + ResultFaceData.hpp # شاشة النتائج ووجوه الشخصيات
│
└── .agent/                            # وثائق وقواعد المشروع (هذا المجلد)
```

---

## 3. كل الحركات والأكشن المتاحة في اللعبة (Actions & Statuses)

### أ) خريطة الأزرار والأكشن العامة (`Manipulator.cpp` + `PlayerTypes.hpp`)

| الأكشن / الحالة | الحالة (`PLAYERTYPES::STATUS`) | كيف تُفعَّل | الملف المسؤول |
|---|---|---|---|
| **وقوف / مشي / ركض** | `STATUS_IDLE`, `STATUS_WALK`, `STATUS_RUN` | أسهم الحركة / العصا | `PlayerStatusBasic.cpp` |
| **داش / إلغاء الهجوم بداش** | `STATUS_DASH`, `STATUS_DASH_CANCEL`, `STATUS_DASH_FINISH` | زر `DASH` (أثناء الحركة أو الهجوم) | `PlayerStatusBasic.cpp` |
| **قفز / قفز مزدوج / قفز جداري** | `STATUS_JUMP_READY`, `STATUS_JUMP`, `STATUS_JUMP_2ND`, `STATUS_JUMP_WALL` | زر `JUMP` (على الأرض / بالهواء / عند جدار) | `PlayerStatusJump.cpp` |
| **دفاع وصد مثالي** | `STATUS_GUARD_READY`, `STATUS_GUARD`, `STATUS_GUARD_IMPACT` | زر `GUARD` | `PlayerStatusGuard.cpp` |
| **كومبو هجوم خفيف/قوي** | `A -> AA -> AAB / AAC -> AABB / AABC -> AABBB / AABBC` | تتابع أزرار الهجوم `A` و `B` (في الكيبورد غالباً `A/S/D`) | `PlayerStatusAttack.cpp` |
| **هجوم أثناء الركض** | `STATUS_ATTACK_RUN` | زر الهجوم بعد الركض `>= 1.0s` | `PlayerCharacter.cpp` (`RequestStatusMorphing`) |
| **هجوم جوي** | `STATUS_ATTACK_JUMP` | زر الهجوم أثناء القفز/الهواء | ملف كل شخصية (`CAttackJump`) |
| **هجوم الشحن (`D`)** | `STATUS_ATTACK_B_CHARGE` ثم `STATUS_ATTACK_B` | نقرة سريعة (Phase 0) أو ضغط مطوّل: 1 ثانية (Phase 1)، 2 ثانية (Phase 2)، 3 ثوانٍ (Phase 3) | `PlayerCharacter::CheckChargeTime` + `CAttackB` لكل شخصية |
| **القدرة الخاصة / الشوريكن (`R`)** | `STATUS_ATTACK_KNIFE` / `STATUS_ATTACK_KNIFE_JUMP` | زر `SHOT` (دائماً متاح للشخصيات الإضافية بدون ذخيرة) | `PlayerCharacter::IsEnableAttackKnife` + كل شخصية |
| **الرفع والحمل والرمي** | `STATUS_LIFT_CHALLENGE -> LIFT_SUCCESS -> LIFT / LIFT_WALK -> THROW` | `GUARD` + `ATTACK_B` قرب صندوق/عدو قابل للحمل، ثم `ATTACK_B` للرمي | `PlayerStatusThrow.cpp` + `CarryConfig.hpp` |
| **دفع الصخور الثقيلة** | `STATUS_PUSH` | الركض باتجاه وجه الصخرة (لشخصيات `IsPowerfullCharacter`: رافائيل، كيسي، هَن) | `ToGimmickMessageModule.cpp` + `CPush` |
| **اختراق الكونسول** | `STATUS_CONSOLE` | زر الهجوم أمام جهاز كونسول (لشخصيات `IsConsoleCharacter`: دوناتيلو، شريدر) | `ToGimmickMessageModule.cpp` + `CConsole` |

---

### ب) كل حركات وقدرات الشخصيات الإضافية الأربع (الوضع الفعلي الحالي في الكود)

#### 1. **شريدر (`Shredder` — `enemy090` — تخصص تقني / كونسول)**
- **السرعات:** مشي `2.6` | حمل `4.0` | ركض `6.6` | داش `17.5` (`0.22s`) | قفز `7.5` | هواء `5.6`
- **الهجوم الجوي (`Jump + Attack`):** حركة `"F2"` هبوط قطري، وعند لمس الأرض (`CTouchdown`) ينفذ `"F3"` + موجة `ID_WINDPRESS` (حجم `2.0`).
- **إنهاء الكومبو (`AABBC`):** حركة `"F3"` + موجة `ID_WINDPRESS` (حجم `3.0`).
- **قدرة `D` (`CAttackB`):**
  - نقرة سريعة (`Level 0`): ضربة سيف `"AA"` بدون سحر.
  - شحن 1 (`Level 1`): حركة `"E"` ← يطلق برق `ID_THUNDER` عند نهاية الحركة على أقرب 3 أعداء (أو أمامه بـ `3.5m`).
  - شحن 2 (`Level 2`): حركة `"C"` ← عند علامة التوقيت الـ3 يطلق **كرتين كهربائيتين** `ID_SHRD_ELBALL` من اليدين (عظمة 3 و4، حجم `4.0`، سرعة `23.0`، ضرر `12`).
  - شحن 3 (`Level 3`): حركة `"AA"` ← عند علامة التوقيت يطلق **3 موجات سيف Tengu** `ID_TENGSWORD` (يمين/وسط/يسار، سرعة `25.0`) من عظمة السيف `7`.
- **الزر الخاص `R` (`STATUS_ATTACK_KNIFE`):** سلسلة اندفاع `"B1"` ← `"B2"` (سرعة `15`) ← `"B3"` (سرعة `20`) ← `"B4"`.
- **القدرة التخصصية:** اختراق الكونسول (`CConsole` — حركة `"C"` لمدة `1.2s`).

#### 2. **مياموتو أوساغي (`MiyamotoUsagi` — `enemy085` — ساموراي سريع)**
- **السرعات:** مشي `3.0` | حمل `4.4` | ركض `7.6` | داش `21.0` (`0.22s`) | قفز `7.7` | هواء `6.0` (الأسرع)
- **الهجوم الجوي (`Jump + Attack`):** حركة `"JAttack"`.
- **إنهاء الكومبو (`AABBC`):** حركة `"DAttack3"` (ضرر قريب من كرات الضرب الأصلية للحركة).
- **قدرة `D` (`CAttackB`):**
  - نقرة سريعة (`Level 0`): حركة `"Counter"` السريعة بدون سحر.
  - شحن 1 (`Level 1`): حركة `"BB"` ← وميض سيف `ID_BLADE_FLASh` عند `0.6s` + موجة `ID_WINDPRESS` عند `1.0s`.
  - شحن 2 (`Level 2`): حركة `"AAAAA"` (سلسلة 5 ضربات سيف).
  - شحن 3 (`Level 3`): حركة `"BB"` ← وميض سيف عند `0.6s` + موجة `ID_WINDPRESS` واسعة (حجم `1.6`) عند `1.0s`.
- **الزر الخاص `R` (`STATUS_ATTACK_KNIFE`):** سلسلة اندفاع ساموراي `"DAttack1"` ← `"DAttack2"` (اندفاع بسرعة `16` حتى أقرب عدو) ← `"DAttack3"`.

#### 3. **حارس النخبة (`EliteGuard` — `enemy076` + `enemy092` — نينجا ظل)**
- **السرعات:** مشي `2.6` | حمل `4.0` | ركض `6.6` | داش `16.5` (`0.22s`) | قفز `7.5` | هواء `5.6`
- **الهجوم الجوي (`Jump + Attack`):** حركة `"B"`.
- **إنهاء الكومبو (`AABBC`):** حركة دوران `"AAA"` مع اندفاع أمامي (`RunSpeed * 1.2`) لمدة `1.0s`.
- **قدرة `D` (`CAttackB`):**
  - نقرة سريعة (`Level 0`): ضربة دوران `"AAA"` للأمام لمدة `0.65s` (بدون نسخ).
  - شحن 1 / 2 / 3: استدعاء **1 أو 2 أو 3 نسخ ظل حليفة** (`ENEMYID::ID_ELITE_FOOT_DUMMY_A` / `enemy092`) تقاتل الأعداء لمدة `12` ثانية وتختفي تلقائياً.
- **الزر الخاص `R` (`STATUS_ATTACK_KNIFE`):** انتقال آني (`ID_WARP_START`) مباشرة **خلف أقرب عدو** (بمدى `12m`) ثم تنفيذ ضربة `"A"`.

#### 4. **هَن (`Hun` — `enemy083` — تخصص قوة / دفع الصخور)**
- **السرعات:** مشي `2.4` | حمل `3.8` | ركض `6.5` | داش `15.5` (`0.25s`) | قفز `7.5` | هواء `5.4`
- **الهجوم الجوي (`Jump + Attack`):** حركة `"JAttack2"`.
- **إنهاء الكومبو (`AABBC`):** حركة `"D"` (ضربة دائرية قوية).
- **قدرة `D` (`CAttackB`):**
  - نقرة سريعة (`Level 0`): حركة `"D"` بدون سحر.
  - شحن 1 (`Level 1`): حركة `"B"` ← عند علامة التوقيت يطلق موجة صدمة `ID_WINDPRESS` (حجم `1.0`، حالة `STATUS_FLYAWAY`، اهتزاز كاميرا).
  - شحن 2 (`Level 2`): حركة `"C"` (سحق ثقيل).
  - شحن 3 (`Level 3`): حركة `"B"` ← موجة صدمة عملاقة `ID_WINDPRESS` (حجم `1.6`، `STATUS_FLYAWAY`، اهتزاز كاميرا).
- **الزر الخاص `R` (`STATUS_ATTACK_KNIFE`):** لكمة `"A"` مع خطوة تقرّب للأمام (`speed = 6.5`, `delay = 0.10s`).
- **القدرة التخصصية:** دفع الصخور الثقيلة (`CPush` + `PlayerUtil::IsPowerfullCharacter`).

---

## 4. كيف تعمل «الكرات» (Spheres) والتصادم في اللعبة وكيف تغيّرها

يوجد في المحرك **5 أنواع مختلفة من الكرات** (مهم التفريق بينها عند التعديل):

### 1) كرة تصادم الجسم (`BodyHit` — `m_apBodyHitData`)
- **وظيفتها:** منع الشخصيات والصخور من التداخل الفيزيائي (الدفع المتبادل).
- **أين تُحمَّل؟** من ملف `TMNTCHR` داخل `TMNT.DAT` في `CCharacter::Initialize()` (`src/Game/System/Character/Character.cpp`).
- **كيف تغيّر حجمها برمجياً لأي شخصية؟** بعد `Initialize(&parameter);` في مُنشئ الشخصية (كما فعلنا في `Hun.cpp`):
  ```cpp
  for (int32 i = 0; i < m_nNumBodyHitData; ++i)
  {
      if (m_apBodyHitData[i])
          m_apBodyHitData[i]->SetHitRadius(0.60f); // نصف القطر الجديد بالمتر
  };
  ```
- **قاعدة ذهبية:** يجب أن يكون `BodyHitRadius <= MapCollisionRadius` (`0.60f`) للشخصيات التي تدفع الصخور، وإلا ستصطدم كرة الجسم بكرة الصخرة وتُبعد الشخصية جانبياً!

### 2) أسطوانة تصادم الجدران والأرضية (`m_collision.m_fRadius` و `m_collision.m_fHeight`)
- **وظيفتها:** التصادم مع الجدران والمنصات والأرضية ووجه الصخور (`WorldMap::CheckCollisionCharacterMove`).
- **كيف تغيّرها؟** `m_collision` هو عضو `protected` في `CCharacter`، يمكنك تعديله بعد `Initialize(&parameter);`:
  ```cpp
  m_collision.m_fRadius = 0.60f;
  m_collision.m_fHeight = 1.80f;
  ```

### 3) كرات استقبال الضرر (`HitCatch` — Hurtboxes)
- **وظيفتها:** تحديد الأماكن التي يتلقى فيها اللاعب الضرر عند ضربه.
- **أين تُدار؟** في `CCharacter::UpdateCollisionParameterForCatch()` (`Character.cpp`)، ويمكن تعطيلها مؤقتاً (مثل وقت السقوط أو الـ Invincibility) عبر `Character().SetEnableCatchHit(false)`.

### 4) كرات الهجوم (`HitAttack` — Attack Hitboxes)
- **وظيفتها:** الضرر المباشر لكل حركة سيف/لكمة (مخزنة داخل بيانات الحركة في `TMNT.DAT`).
- **كيف تعدّل ضررها أو هدفها؟** في `CPlayerCharacter::CalcAttackPower(CHitAttackData& rAttack)` داخل `src/Game/Component/Player/PlayerCharacter.cpp`:
  - تعديل الضرر: `rAttack.SetPower(iPower);`
  - تعديل الهدف: `rAttack.SetTarget(CHitAttackData::TARGET_ENEMY_GIMMICK);` (مهم لأن حركات البوسات تستهدف اللاعبين أصلاً!).

### 5) الكرات والمقذوفات السحرية (`CMagic` / `FireMagic`)
- **وظيفتها:** كرات الكهرباء (`ID_SHRD_ELBALL`)، موجات الضغط (`ID_WINDPRESS`)، البرق (`ID_THUNDER`)، موجات السيف (`ID_TENGSWORD`)، إلخ.
- **كيف تُطلقها وتغيّر حجمها وسرعتها وضررها؟** عبر `BossAbilityUtil::FireMagic(...)` في `src/Game/Component/Player/ConcretePlayerCharacter/BossAbilityUtil.hpp`:
  ```cpp
  // FireMagic(نوع_السحر, موقع_الاطلاق, متجه_الاتجاه, صاحب_الهجوم, السرعة, الحجم, الضرر)
  // وضع 0 في الحجم أو الضرر يعني استخدام القيمة الأصلية للـ Magic
  uint32 hMagic = FireMagic(MAGICID::ID_SHRD_ELBALL, &vPos, &vDir, m_pPlayerChr, 23.0f, 4.0f, 12);
  if (hMagic)
      CMagicManager::SetChangeStatus(hMagic, CHitAttackData::STATUS_FLYAWAY); // إطاحة العدو
  ```
- **أين توجد قائمة كل أنواع السحر والمؤثرات؟**
  - السحر: `src/Game/Component/Effect/MagicID.hpp` (وإعداداته الأساسية في `MagicSetup.cpp`).
  - المؤثرات البصرية فقط (بدون ضرر): `src/Game/Component/Effect/EffectID.hpp`.

---

## 5. دليل «إذا أردت التعديل في مكان ما — أين أذهب؟»

| ماذا تريد أن تعدّل؟ | الملف الدقيق | ماذا تغيّر بالضبط؟ |
|---|---|---|
| **سرعة المشي / الركض / الداش / القفز لشخصية** | `ConcretePlayerCharacter/<Char>.cpp` (في الـ Constructor) | عدّل `parameter.m_feature.m_fWalkMoveSpeed`, `m_fRunMoveSpeed`, `m_fDashMoveSpeed`, `m_fJumpInitializeSpeed` |
| **تغيير حركة أي زر في الكومبو (`A`, `AA`, `AAB`, `RunAttack`...)** | `src/Game/System/Character/Character.cpp` داخل `ChangeMotion()` | عدّل خريطة التحويل تحت اسم الشخصية (`"shredder"`, `"usagi"`, `"eliteguard"`, `"hun"`) — يجب أن يكون اسم الحركة الهدف موجوداً في حزمة البوس الأصلية! |
| **تغيير قدرة `D` (نقرة / شحن 1 / 2 / 3)** | `CAttackB` داخل `<Char>.cpp` | عدّل `s_apszMotion[4]` ومنطق `OnRun()` (إما عند `FLAG_OCCURED_TIMING` أو عند `GetMotionTime() >= ...`) |
| **تغيير حركة الزر `R`** | `s_a*Chain[]` أو `STATUS_ATTACK_KNIFE` في `<Char>.cpp` | عدّل مصفوفة `BOSSCHAINSTEP`: `{ "اسم_الحركة", السرعة, تأخير_الحركة, مدة_الحركة }` |
| **تغيير توقيت الشحن (1s / 2s / 3s)** | `src/Game/Component/Player/PlayerCharacter.cpp` | دالة `CheckChargeTime(float fTime, ...)` |
| **تغيير سرعة أنيميشن معينة** | داخل `OnAttach()` للحالة | `Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL); Character().SetMotionSpeed(1.15f);` ثم مسح العلم في `OnDetach()` |
| **إعطاء شخصية قدرة دفع الصخور (Push)** | `PlayerUtil.cpp` (`IsPowerfullCharacter`) + تسجيل `STATUS_PUSH` في `<Char>.cpp` | أضف `PLAYERID::ID_...` في `IsPowerfullCharacter`، وسجّل `CPush` في `RegistStatus`، وتأكد من `BodyHitRadius <= 0.60f` |
| **إعطاء شخصية قدرة الكونسول (Console)** | `PlayerUtil.cpp` (`IsConsoleCharacter`) + تسجيل `STATUS_CONSOLE` في `<Char>.cpp` | أضف `PLAYERID::ID_...` في `IsConsoleCharacter` وسجّل `CConsole` في `RegistStatus` |
| **تعديل ارتفاع/عظمة حمل الصناديق** | `src/Game/Component/Player/CarryConfig.hpp` | عدّل رقم عظمة الرأس `nHeadBone` أو الإزاحة الرأسية `fAboveHeadBone` |
| **تغيير صور الشخصيات في شاشة الاختيار** | `data/portraits/*.jpg` ← `ShredderPortraitData.hpp` | استبدل الصورة وأعد توليد مصفوفة `s_auCustomPortraitsBGRA[4][128*256]` بصيغة `0xAARRGGBB` |
| **تغيير ألوان أو نصوص أشرطة `1..4` وأسماء شاشة الاختيار** | `CustomCharSelectData.hpp` + `CharacterSelectSequence.cpp` | عدّل الألوان/الأسماء وأعد توليد `s_auCustomTurnBGRA` و`s_auCustomNameBGRA` (أو عدّل ألوان الخلفية والنقاط في `s_aPage2ColorIdx` و`s_aPage2IconIdx` في `CharacterSelectSequence.cpp`) |
| **تغيير اسم نافذة اللعبة** | `src/System/PC/PCSystem.cpp` | عدّل `CPCSystem::WND_NAME` |
| **تغيير حجم الصخرة أو سرعة دفعها أو زاوية الدفع** | `PushingGimmick.cpp` و `PushingGimmickMove.cpp` | جدول `m_aPushingGimmickKindInfoList` (السرعة/نصف القطر) ودالة `RequestPlayerPushGimmick` (زاوية `15°`) |
| **متابعة ما يحدث لحظة بلحظة أثناء اللعب** | `game\tmnt2_debug.log` | ابحث عن `[DBG][State]`، `[DBG][Motion]`، `[DBG][Boss]`، `[DBG][Hit]`، `[DBG][Carry]`، `[DBG][Damage]` |

---

## 6. خطوات البناء والتشغيل بعد أي تعديل

1. **البناء (`Release`):**
   ```powershell
   cmake --build build\win_vs2026 --config Release --target TMNT2
   ```
2. **التشغيل والاختبار:**
   - أغلق أي نافذة مفتوحة للعبة أولاً.
   - شغّل `.\run_tmnt2.bat` (ينسخ `TMNT2.exe` تلقائياً إلى `game\` ويفتح اللعبة مع نافذة السجل `game\tmnt2_debug.log`).
3. **قواعد مهمة قبل أي تعديل:** راجع `.agent/rules/project-rules.md` (لا تعدّل ملفات `TMNT.DAT` الأصلية، وحافظ على تزامن جداول `PLAYERID::ID_MAX` دائماً).
