// Functions of shared/misc/TESCalendar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b3c10  shared/misc/TESCalendar.cpp:141
// src: PC_PDB_2019 0x1429b3c10: fTimeSpanAfternoonEnd. One definition, two functions: its dynamic initializer 0x1429b3c10 and its atexit
// destructor 0x142b5b4a0.
SettingT<GameSettingCollection> fTimeSpanAfternoonEnd("fTimeSpanAfternoonEnd", 16.0f);

// @f4 0x1429b3c80  shared/misc/TESCalendar.cpp:140
// src: PC_PDB_2019 0x1429b3c80: fTimeSpanAfternoonStart. One definition, two functions: its dynamic initializer 0x1429b3c80 and its atexit
// destructor 0x142b5b4e0.
SettingT<GameSettingCollection> fTimeSpanAfternoonStart("fTimeSpanAfternoonStart", 12.0f);

// @f4 0x1429b3cf0  shared/misc/TESCalendar.cpp:144
// src: PC_PDB_2019 0x1429b3cf0: fTimeSpanEveningEnd. One definition, two functions: its dynamic initializer 0x1429b3cf0 and its atexit
// destructor 0x142b5b520.
SettingT<GameSettingCollection> fTimeSpanEveningEnd("fTimeSpanEveningEnd", 18.5f);

// @f4 0x1429b3d60  shared/misc/TESCalendar.cpp:143
// src: PC_PDB_2019 0x1429b3d60: fTimeSpanEveningStart. One definition, two functions: its dynamic initializer 0x1429b3d60 and its atexit
// destructor 0x142b5b560.
SettingT<GameSettingCollection> fTimeSpanEveningStart("fTimeSpanEveningStart", 16.0f);

// @f4 0x1429b3dd0  shared/misc/TESCalendar.cpp:153
// src: PC_PDB_2019 0x1429b3dd0: fTimeSpanMidnightEnd. One definition, two functions: its dynamic initializer 0x1429b3dd0 and its atexit
// destructor 0x142b5b5a0.
SettingT<GameSettingCollection> fTimeSpanMidnightEnd("fTimeSpanMidnightEnd", 6.0f);

// @f4 0x1429b3e40  shared/misc/TESCalendar.cpp:152
// src: PC_PDB_2019 0x1429b3e40: fTimeSpanMidnightStart. One definition, two functions: its dynamic initializer 0x1429b3e40 and its atexit
// destructor 0x142b5b5e0.
SettingT<GameSettingCollection> fTimeSpanMidnightStart("fTimeSpanMidnightStart", 0.0f);

// @f4 0x1429b3eb0  shared/misc/TESCalendar.cpp:138
// src: PC_PDB_2019 0x1429b3eb0: fTimeSpanMorningEnd. One definition, two functions: its dynamic initializer 0x1429b3eb0 and its atexit
// destructor 0x142b5b620.
SettingT<GameSettingCollection> fTimeSpanMorningEnd("fTimeSpanMorningEnd", 12.0f);

// @f4 0x1429b3f20  shared/misc/TESCalendar.cpp:137
// src: PC_PDB_2019 0x1429b3f20: fTimeSpanMorningStart. One definition, two functions: its dynamic initializer 0x1429b3f20 and its atexit
// destructor 0x142b5b660.
SettingT<GameSettingCollection> fTimeSpanMorningStart("fTimeSpanMorningStart", 9.0f);

// @f4 0x1429b3f90  shared/misc/TESCalendar.cpp:150
// src: PC_PDB_2019 0x1429b3f90: fTimeSpanNightEnd. One definition, two functions: its dynamic initializer 0x1429b3f90 and its atexit
// destructor 0x142b5b6a0.
SettingT<GameSettingCollection> fTimeSpanNightEnd("fTimeSpanNightEnd", 0.0f);

// @f4 0x1429b4000  shared/misc/TESCalendar.cpp:149
// src: PC_PDB_2019 0x1429b4000: fTimeSpanNightStart. One definition, two functions: its dynamic initializer 0x1429b4000 and its atexit
// destructor 0x142b5b6e0.
SettingT<GameSettingCollection> fTimeSpanNightStart("fTimeSpanNightStart", 21.0f);

// @f4 0x1429b4070  shared/misc/TESCalendar.cpp:135
// src: PC_PDB_2019 0x1429b4070: fTimeSpanSunriseEnd. One definition, two functions: its dynamic initializer 0x1429b4070 and its atexit
// destructor 0x142b5b720.
SettingT<GameSettingCollection> fTimeSpanSunriseEnd("fTimeSpanSunriseEnd", 9.0f);

// @f4 0x1429b40e0  shared/misc/TESCalendar.cpp:134
// src: PC_PDB_2019 0x1429b40e0: fTimeSpanSunriseStart. One definition, two functions: its dynamic initializer 0x1429b40e0 and its atexit
// destructor 0x142b5b760.
SettingT<GameSettingCollection> fTimeSpanSunriseStart("fTimeSpanSunriseStart", 6.0f);

// @f4 0x1429b4150  shared/misc/TESCalendar.cpp:147
// src: PC_PDB_2019 0x1429b4150: fTimeSpanSunsetEnd. One definition, two functions: its dynamic initializer 0x1429b4150 and its atexit
// destructor 0x142b5b7a0.
SettingT<GameSettingCollection> fTimeSpanSunsetEnd("fTimeSpanSunsetEnd", 21.0f);

// @f4 0x1429b41c0  shared/misc/TESCalendar.cpp:146
// src: PC_PDB_2019 0x1429b41c0: fTimeSpanSunsetStart. One definition, two functions: its dynamic initializer 0x1429b41c0 and its atexit
// destructor 0x142b5b7e0.
SettingT<GameSettingCollection> fTimeSpanSunsetStart("fTimeSpanSunsetStart", 18.0f);
