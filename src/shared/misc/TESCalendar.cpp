// Functions of shared/misc/TESCalendar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b4230  shared/misc/TESCalendar.cpp:56
namespace ns_init_sDayFriday {
// src: PC_PDB_2019 0x1429b4230: sDayFriday. One definition, two functions: its dynamic initializer 0x1429b4230 and its atexit
// destructor 0x142b5b820.
SettingT<GameSettingCollection> sDayFriday("sDayFriday", "Fredas");
}   // namespace ns_init_sDayFriday

// @f4 0x1429b4290  shared/misc/TESCalendar.cpp:52
namespace ns_init_sDayMonday {
// src: PC_PDB_2019 0x1429b4290: sDayMonday. One definition, two functions: its dynamic initializer 0x1429b4290 and its atexit
// destructor 0x142b5b860.
SettingT<GameSettingCollection> sDayMonday("sDayMonday", "Morndas");
}   // namespace ns_init_sDayMonday

// @f4 0x1429b42f0  shared/misc/TESCalendar.cpp:57
namespace ns_init_sDaySaturday {
// src: PC_PDB_2019 0x1429b42f0: sDaySaturday. One definition, two functions: its dynamic initializer 0x1429b42f0 and its atexit
// destructor 0x142b5b8a0.
SettingT<GameSettingCollection> sDaySaturday("sDaySaturday", "Loredas");
}   // namespace ns_init_sDaySaturday

// @f4 0x1429b4350  shared/misc/TESCalendar.cpp:51
namespace ns_init_sDaySunday {
// src: PC_PDB_2019 0x1429b4350: sDaySunday. One definition, two functions: its dynamic initializer 0x1429b4350 and its atexit
// destructor 0x142b5b8e0.
SettingT<GameSettingCollection> sDaySunday("sDaySunday", "Sundas");
}   // namespace ns_init_sDaySunday

// @f4 0x1429b43b0  shared/misc/TESCalendar.cpp:55
// src: PC_PDB_2019 0x1429b43b0: sDayThursday. One definition, two functions: its dynamic initializer 0x1429b43b0 and its atexit
// destructor 0x142b5b920.
SettingT<GameSettingCollection> sDayThursday("sDayThursday", "Turdas");

// @f4 0x1429b4410  shared/misc/TESCalendar.cpp:53
namespace ns_init_sDayTuesday {
// src: PC_PDB_2019 0x1429b4410: sDayTuesday. One definition, two functions: its dynamic initializer 0x1429b4410 and its atexit
// destructor 0x142b5b960.
SettingT<GameSettingCollection> sDayTuesday("sDayTuesday", "Tirdas");
}   // namespace ns_init_sDayTuesday

// @f4 0x1429b4470  shared/misc/TESCalendar.cpp:54
namespace ns_init_sDayWednesday {
// src: PC_PDB_2019 0x1429b4470: sDayWednesday. One definition, two functions: its dynamic initializer 0x1429b4470 and its atexit
// destructor 0x142b5b9a0.
SettingT<GameSettingCollection> sDayWednesday("sDayWednesday", "Middas");
}   // namespace ns_init_sDayWednesday

// @f4 0x1429b44d0  shared/misc/TESCalendar.cpp:130
namespace ns_init_sDefaultOrdSuffix {
// src: PC_PDB_2019 0x1429b44d0: sDefaultOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b44d0 and its atexit
// destructor 0x142b5b9e0.
SettingT<GameSettingCollection> sDefaultOrdSuffix("sDefaultOrdSuffix", "th");
}   // namespace ns_init_sDefaultOrdSuffix

// @f4 0x1429b4530  shared/misc/TESCalendar.cpp:127
// src: PC_PDB_2019 0x1429b4530: sFirstOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b4530 and its atexit
// destructor 0x142b5ba20.
SettingT<GameSettingCollection> sFirstOrdSuffix("sFirstOrdSuffix", "st");

// @f4 0x1429b4590  shared/misc/TESCalendar.cpp:82
namespace ns_init_sHolidayEmperorsBirthday {
// src: PC_PDB_2019 0x1429b4590: sHolidayEmperorsBirthday. One definition, two functions: its dynamic initializer 0x1429b4590 and its atexit
// destructor 0x142b5ba60.
SettingT<GameSettingCollection> sHolidayEmperorsBirthday("sHolidayEmperorsBirthday", "Emperor's Birthday");
}   // namespace ns_init_sHolidayEmperorsBirthday

// @f4 0x1429b45f0  shared/misc/TESCalendar.cpp:73
namespace ns_init_sHolidayFirstPlanting {
// src: PC_PDB_2019 0x1429b45f0: sHolidayFirstPlanting. One definition, two functions: its dynamic initializer 0x1429b45f0 and its atexit
// destructor 0x142b5baa0.
SettingT<GameSettingCollection> sHolidayFirstPlanting("sHolidayFirstPlanting", "First Planting");
}   // namespace ns_init_sHolidayFirstPlanting

// @f4 0x1429b4650  shared/misc/TESCalendar.cpp:79
namespace ns_init_sHolidayHarvestsEnd {
// src: PC_PDB_2019 0x1429b4650: sHolidayHarvestsEnd. One definition, two functions: its dynamic initializer 0x1429b4650 and its atexit
// destructor 0x142b5bae0.
SettingT<GameSettingCollection> sHolidayHarvestsEnd("sHolidayHarvestsEnd", "Harvest's End");
}   // namespace ns_init_sHolidayHarvestsEnd

// @f4 0x1429b46b0  shared/misc/TESCalendar.cpp:74
// src: PC_PDB_2019 0x1429b46b0: sHolidayJestersDay. One definition, two functions: its dynamic initializer 0x1429b46b0 and its atexit
// destructor 0x142b5bb20.
SettingT<GameSettingCollection> sHolidayJestersDay("sHolidayJestersDay", "Jester's Day");

// @f4 0x1429b4710  shared/misc/TESCalendar.cpp:77
namespace ns_init_sHolidayMerchantsFestival {
// src: PC_PDB_2019 0x1429b4710: sHolidayMerchantsFestival. One definition, two functions: its dynamic initializer 0x1429b4710 and its atexit
// destructor 0x142b5bb60.
SettingT<GameSettingCollection> sHolidayMerchantsFestival("sHolidayMerchantsFestival", "Merchant's Festival");
}   // namespace ns_init_sHolidayMerchantsFestival

// @f4 0x1429b4770  shared/misc/TESCalendar.cpp:76
namespace ns_init_sHolidayMidYearCelebration {
// src: PC_PDB_2019 0x1429b4770: sHolidayMidYearCelebration. One definition, two functions: its dynamic initializer 0x1429b4770 and its atexit
// destructor 0x142b5bba0.
SettingT<GameSettingCollection> sHolidayMidYearCelebration("sHolidayMidYearCelebration", "Mid Year Celebration");
}   // namespace ns_init_sHolidayMidYearCelebration

// @f4 0x1429b47d0  shared/misc/TESCalendar.cpp:71
namespace ns_init_sHolidayNewLifeFestival {
// src: PC_PDB_2019 0x1429b47d0: sHolidayNewLifeFestival. One definition, two functions: its dynamic initializer 0x1429b47d0 and its atexit
// destructor 0x142b5bbe0.
SettingT<GameSettingCollection> sHolidayNewLifeFestival("sHolidayNewLifeFestival", "New Life Festival");
}   // namespace ns_init_sHolidayNewLifeFestival

// @f4 0x1429b4830  shared/misc/TESCalendar.cpp:84
// src: PC_PDB_2019 0x1429b4830: sHolidayNorthWindsPrayer. One definition, two functions: its dynamic initializer 0x1429b4830 and its atexit
// destructor 0x142b5bc20.
SettingT<GameSettingCollection> sHolidayNorthWindsPrayer("sHolidayNorthWindsPrayer", "North Wind's Prayer");

// @f4 0x1429b4890  shared/misc/TESCalendar.cpp:85
namespace ns_init_sHolidayOldLifeFestival {
// src: PC_PDB_2019 0x1429b4890: sHolidayOldLifeFestival. One definition, two functions: its dynamic initializer 0x1429b4890 and its atexit
// destructor 0x142b5bc60.
SettingT<GameSettingCollection> sHolidayOldLifeFestival("sHolidayOldLifeFestival", "Old Life Festival");
}   // namespace ns_init_sHolidayOldLifeFestival

// @f4 0x1429b48f0  shared/misc/TESCalendar.cpp:75
namespace ns_init_sHolidaySecondPlanting {
// src: PC_PDB_2019 0x1429b48f0: sHolidaySecondPlanting. One definition, two functions: its dynamic initializer 0x1429b48f0 and its atexit
// destructor 0x142b5bca0.
SettingT<GameSettingCollection> sHolidaySecondPlanting("sHolidaySecondPlanting", "Second Planting");
}   // namespace ns_init_sHolidaySecondPlanting

// @f4 0x1429b4950  shared/misc/TESCalendar.cpp:72
namespace ns_init_sHolidaySouthWindsPrayer {
// src: PC_PDB_2019 0x1429b4950: sHolidaySouthWindsPrayer. One definition, two functions: its dynamic initializer 0x1429b4950 and its atexit
// destructor 0x142b5bce0.
SettingT<GameSettingCollection> sHolidaySouthWindsPrayer("sHolidaySouthWindsPrayer", "South Wind's Prayer");
}   // namespace ns_init_sHolidaySouthWindsPrayer

// @f4 0x1429b49b0  shared/misc/TESCalendar.cpp:78
// src: PC_PDB_2019 0x1429b49b0: sHolidaySunsRest. One definition, two functions: its dynamic initializer 0x1429b49b0 and its atexit
// destructor 0x142b5bd20.
SettingT<GameSettingCollection> sHolidaySunsRest("sHolidaySunsRest", "Sun's Rest");

// @f4 0x1429b4a10  shared/misc/TESCalendar.cpp:80
namespace ns_init_sHolidayTalesAndTallows {
// src: PC_PDB_2019 0x1429b4a10: sHolidayTalesAndTallows. One definition, two functions: its dynamic initializer 0x1429b4a10 and its atexit
// destructor 0x142b5bd60.
SettingT<GameSettingCollection> sHolidayTalesAndTallows("sHolidayTalesAndTallows", "Tales and Tallows");
}   // namespace ns_init_sHolidayTalesAndTallows

// @f4 0x1429b4a70  shared/misc/TESCalendar.cpp:83
namespace ns_init_sHolidayWarriorsFestival {
// src: PC_PDB_2019 0x1429b4a70: sHolidayWarriorsFestival. One definition, two functions: its dynamic initializer 0x1429b4a70 and its atexit
// destructor 0x142b5bda0.
SettingT<GameSettingCollection> sHolidayWarriorsFestival("sHolidayWarriorsFestival", "Warrior's Festival");
}   // namespace ns_init_sHolidayWarriorsFestival

// @f4 0x1429b4ad0  shared/misc/TESCalendar.cpp:81
namespace ns_init_sHolidayWitchesFestival {
// src: PC_PDB_2019 0x1429b4ad0: sHolidayWitchesFestival. One definition, two functions: its dynamic initializer 0x1429b4ad0 and its atexit
// destructor 0x142b5bde0.
SettingT<GameSettingCollection> sHolidayWitchesFestival("sHolidayWitchesFestival", "Witches' Festival");
}   // namespace ns_init_sHolidayWitchesFestival

// @f4 0x1429b4b30  shared/misc/TESCalendar.cpp:24
// src: PC_PDB_2019 0x1429b4b30: sMonthApril. One definition, two functions: its dynamic initializer 0x1429b4b30 and its atexit
// destructor 0x142b5be20.
SettingT<GameSettingCollection> sMonthApril("sMonthApril", "Rains Hand");

// @f4 0x1429b4b90  shared/misc/TESCalendar.cpp:28
namespace ns_init_sMonthAugust {
// src: PC_PDB_2019 0x1429b4b90: sMonthAugust. One definition, two functions: its dynamic initializer 0x1429b4b90 and its atexit
// destructor 0x142b5be60.
SettingT<GameSettingCollection> sMonthAugust("sMonthAugust", "Last Seed");
}   // namespace ns_init_sMonthAugust

// @f4 0x1429b4bf0  shared/misc/TESCalendar.cpp:32
namespace ns_init_sMonthDecember {
// src: PC_PDB_2019 0x1429b4bf0: sMonthDecember. One definition, two functions: its dynamic initializer 0x1429b4bf0 and its atexit
// destructor 0x142b5bea0.
SettingT<GameSettingCollection> sMonthDecember("sMonthDecember", "Evening Star");
}   // namespace ns_init_sMonthDecember

// @f4 0x1429b4c50  shared/misc/TESCalendar.cpp:22
namespace ns_init_sMonthFebruary {
// src: PC_PDB_2019 0x1429b4c50: sMonthFebruary. One definition, two functions: its dynamic initializer 0x1429b4c50 and its atexit
// destructor 0x142b5bee0.
SettingT<GameSettingCollection> sMonthFebruary("sMonthFebruary", "Sun's Dawn");
}   // namespace ns_init_sMonthFebruary

// @f4 0x1429b4cb0  shared/misc/TESCalendar.cpp:21
// src: PC_PDB_2019 0x1429b4cb0: sMonthJanuary. One definition, two functions: its dynamic initializer 0x1429b4cb0 and its atexit
// destructor 0x142b5bf20.
SettingT<GameSettingCollection> sMonthJanuary("sMonthJanuary", "Morning Star");

// @f4 0x1429b4d10  shared/misc/TESCalendar.cpp:27
namespace ns_init_sMonthJuly {
// src: PC_PDB_2019 0x1429b4d10: sMonthJuly. One definition, two functions: its dynamic initializer 0x1429b4d10 and its atexit
// destructor 0x142b5bf60.
SettingT<GameSettingCollection> sMonthJuly("sMonthJuly", "Sun's Height");
}   // namespace ns_init_sMonthJuly

// @f4 0x1429b4d70  shared/misc/TESCalendar.cpp:26
namespace ns_init_sMonthJune {
// src: PC_PDB_2019 0x1429b4d70: sMonthJune. One definition, two functions: its dynamic initializer 0x1429b4d70 and its atexit
// destructor 0x142b5bfa0.
SettingT<GameSettingCollection> sMonthJune("sMonthJune", "Mid Year");
}   // namespace ns_init_sMonthJune

// @f4 0x1429b4dd0  shared/misc/TESCalendar.cpp:23
namespace ns_init_sMonthMarch {
// src: PC_PDB_2019 0x1429b4dd0: sMonthMarch. One definition, two functions: its dynamic initializer 0x1429b4dd0 and its atexit
// destructor 0x142b5bfe0.
SettingT<GameSettingCollection> sMonthMarch("sMonthMarch", "First Seed");
}   // namespace ns_init_sMonthMarch

// @f4 0x1429b4e30  shared/misc/TESCalendar.cpp:25
// src: PC_PDB_2019 0x1429b4e30: sMonthMay. One definition, two functions: its dynamic initializer 0x1429b4e30 and its atexit
// destructor 0x142b5c020.
SettingT<GameSettingCollection> sMonthMay("sMonthMay", "Second Seed");

// @f4 0x1429b4e90  shared/misc/TESCalendar.cpp:31
namespace ns_init_sMonthNovember {
// src: PC_PDB_2019 0x1429b4e90: sMonthNovember. One definition, two functions: its dynamic initializer 0x1429b4e90 and its atexit
// destructor 0x142b5c060.
SettingT<GameSettingCollection> sMonthNovember("sMonthNovember", "Sun's Dusk");
}   // namespace ns_init_sMonthNovember

// @f4 0x1429b4ef0  shared/misc/TESCalendar.cpp:30
namespace ns_init_sMonthOctober {
// src: PC_PDB_2019 0x1429b4ef0: sMonthOctober. One definition, two functions: its dynamic initializer 0x1429b4ef0 and its atexit
// destructor 0x142b5c0a0.
SettingT<GameSettingCollection> sMonthOctober("sMonthOctober", "Frost Fall");
}   // namespace ns_init_sMonthOctober

// @f4 0x1429b4f50  shared/misc/TESCalendar.cpp:29
namespace ns_init_sMonthSeptember {
// src: PC_PDB_2019 0x1429b4f50: sMonthSeptember. One definition, two functions: its dynamic initializer 0x1429b4f50 and its atexit
// destructor 0x142b5c0e0.
SettingT<GameSettingCollection> sMonthSeptember("sMonthSeptember", "Heart Fire");
}   // namespace ns_init_sMonthSeptember

// @f4 0x1429b4fb0  shared/misc/TESCalendar.cpp:110
// src: PC_PDB_2019 0x1429b4fb0: sSeasonFall. One definition, two functions: its dynamic initializer 0x1429b4fb0 and its atexit
// destructor 0x142b5c120.
SettingT<GameSettingCollection> sSeasonFall("sSeasonFall", "Fall");

// @f4 0x1429b5010  shared/misc/TESCalendar.cpp:108
namespace ns_init_sSeasonSpring {
// src: PC_PDB_2019 0x1429b5010: sSeasonSpring. One definition, two functions: its dynamic initializer 0x1429b5010 and its atexit
// destructor 0x142b5c160.
SettingT<GameSettingCollection> sSeasonSpring("sSeasonSpring", "Spring");
}   // namespace ns_init_sSeasonSpring

// @f4 0x1429b5070  shared/misc/TESCalendar.cpp:109
namespace ns_init_sSeasonSummer {
// src: PC_PDB_2019 0x1429b5070: sSeasonSummer. One definition, two functions: its dynamic initializer 0x1429b5070 and its atexit
// destructor 0x142b5c1a0.
SettingT<GameSettingCollection> sSeasonSummer("sSeasonSummer", "Summer");
}   // namespace ns_init_sSeasonSummer

// @f4 0x1429b50d0  shared/misc/TESCalendar.cpp:111
namespace ns_init_sSeasonWinter {
// src: PC_PDB_2019 0x1429b50d0: sSeasonWinter. One definition, two functions: its dynamic initializer 0x1429b50d0 and its atexit
// destructor 0x142b5c1e0.
SettingT<GameSettingCollection> sSeasonWinter("sSeasonWinter", "Winter");
}   // namespace ns_init_sSeasonWinter

// @f4 0x1429b5130  shared/misc/TESCalendar.cpp:128
// src: PC_PDB_2019 0x1429b5130: sSecondOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b5130 and its atexit
// destructor 0x142b5c220.
SettingT<GameSettingCollection> sSecondOrdSuffix("sSecondOrdSuffix", "nd");

// @f4 0x1429b5190  shared/misc/TESCalendar.cpp:129
namespace ns_init_sThirdOrdSuffix {
// src: PC_PDB_2019 0x1429b5190: sThirdOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b5190 and its atexit
// destructor 0x142b5c260.
SettingT<GameSettingCollection> sThirdOrdSuffix("sThirdOrdSuffix", "rd");
}   // namespace ns_init_sThirdOrdSuffix

// @f4 0x1429b51f0  shared/misc/TESCalendar.cpp:121
namespace ns_init_sTimeAM {
// src: PC_PDB_2019 0x1429b51f0: sTimeAM. One definition, two functions: its dynamic initializer 0x1429b51f0 and its atexit
// destructor 0x142b5c2a0.
SettingT<GameSettingCollection> sTimeAM("sTimeAM", "AM");
}   // namespace ns_init_sTimeAM

// @f4 0x1429b5250  shared/misc/TESCalendar.cpp:123
namespace ns_init_sTimeHours {
// src: PC_PDB_2019 0x1429b5250: sTimeHours. One definition, two functions: its dynamic initializer 0x1429b5250 and its atexit
// destructor 0x142b5c2e0.
SettingT<GameSettingCollection> sTimeHours("sTimeHours", "Hours");
}   // namespace ns_init_sTimeHours

// @f4 0x1429b52b0  shared/misc/TESCalendar.cpp:124
// src: PC_PDB_2019 0x1429b52b0: sTimeMinutes. One definition, two functions: its dynamic initializer 0x1429b52b0 and its atexit
// destructor 0x142b5c320.
SettingT<GameSettingCollection> sTimeMinutes("sTimeMinutes", "Minutes");

// @f4 0x1429b5310  shared/misc/TESCalendar.cpp:122
namespace ns_init_sTimePM {
// src: PC_PDB_2019 0x1429b5310: sTimePM. One definition, two functions: its dynamic initializer 0x1429b5310 and its atexit
// destructor 0x142b5c360.
SettingT<GameSettingCollection> sTimePM("sTimePM", "PM");
}   // namespace ns_init_sTimePM

// @f4 0x1429b5370  shared/misc/TESCalendar.cpp:139
namespace ns_init_sTimeSpanAfternoon {
// src: PC_PDB_2019 0x1429b5370: sTimeSpanAfternoon. One definition, two functions: its dynamic initializer 0x1429b5370 and its atexit
// destructor 0x142b5c3a0.
SettingT<GameSettingCollection> sTimeSpanAfternoon("sTimeSpanAfternoon", "afternoon");
}   // namespace ns_init_sTimeSpanAfternoon

// @f4 0x1429b53d0  shared/misc/TESCalendar.cpp:142
namespace ns_init_sTimeSpanEvening {
// src: PC_PDB_2019 0x1429b53d0: sTimeSpanEvening. One definition, two functions: its dynamic initializer 0x1429b53d0 and its atexit
// destructor 0x142b5c3e0.
SettingT<GameSettingCollection> sTimeSpanEvening("sTimeSpanEvening", "evening");
}   // namespace ns_init_sTimeSpanEvening

// @f4 0x1429b5430  shared/misc/TESCalendar.cpp:151
// src: PC_PDB_2019 0x1429b5430: sTimeSpanMidnight. One definition, two functions: its dynamic initializer 0x1429b5430 and its atexit
// destructor 0x142b5c420.
SettingT<GameSettingCollection> sTimeSpanMidnight("sTimeSpanMidnight", "midnight");

// @f4 0x1429b5490  shared/misc/TESCalendar.cpp:136
namespace ns_init_sTimeSpanMorning {
// src: PC_PDB_2019 0x1429b5490: sTimeSpanMorning. One definition, two functions: its dynamic initializer 0x1429b5490 and its atexit
// destructor 0x142b5c460.
SettingT<GameSettingCollection> sTimeSpanMorning("sTimeSpanMorning", "morning");
}   // namespace ns_init_sTimeSpanMorning

// @f4 0x1429b54f0  shared/misc/TESCalendar.cpp:148
namespace ns_init_sTimeSpanNight {
// src: PC_PDB_2019 0x1429b54f0: sTimeSpanNight. One definition, two functions: its dynamic initializer 0x1429b54f0 and its atexit
// destructor 0x142b5c4a0.
SettingT<GameSettingCollection> sTimeSpanNight("sTimeSpanNight", "night");
}   // namespace ns_init_sTimeSpanNight

// @f4 0x1429b5550  shared/misc/TESCalendar.cpp:133
namespace ns_init_sTimeSpanSunrise {
// src: PC_PDB_2019 0x1429b5550: sTimeSpanSunrise. One definition, two functions: its dynamic initializer 0x1429b5550 and its atexit
// destructor 0x142b5c4e0.
SettingT<GameSettingCollection> sTimeSpanSunrise("sTimeSpanSunrise", "sunrise");
}   // namespace ns_init_sTimeSpanSunrise

// @f4 0x142b5b4a0
// src: PC_PDB_2019 0x1429b3c10: fTimeSpanAfternoonEnd. One definition, two functions: its dynamic initializer 0x1429b3c10 and its atexit
// destructor 0x142b5b4a0.
SettingT<GameSettingCollection> fTimeSpanAfternoonEnd("fTimeSpanAfternoonEnd", 16.0f);

// @f4 0x142b5b4e0
// src: PC_PDB_2019 0x1429b3c80: fTimeSpanAfternoonStart. One definition, two functions: its dynamic initializer 0x1429b3c80 and its atexit
// destructor 0x142b5b4e0.
SettingT<GameSettingCollection> fTimeSpanAfternoonStart("fTimeSpanAfternoonStart", 12.0f);

// @f4 0x142b5b520
// src: PC_PDB_2019 0x1429b3cf0: fTimeSpanEveningEnd. One definition, two functions: its dynamic initializer 0x1429b3cf0 and its atexit
// destructor 0x142b5b520.
SettingT<GameSettingCollection> fTimeSpanEveningEnd("fTimeSpanEveningEnd", 18.5f);

// @f4 0x142b5b560
// src: PC_PDB_2019 0x1429b3d60: fTimeSpanEveningStart. One definition, two functions: its dynamic initializer 0x1429b3d60 and its atexit
// destructor 0x142b5b560.
SettingT<GameSettingCollection> fTimeSpanEveningStart("fTimeSpanEveningStart", 16.0f);

// @f4 0x142b5b5a0
// src: PC_PDB_2019 0x1429b3dd0: fTimeSpanMidnightEnd. One definition, two functions: its dynamic initializer 0x1429b3dd0 and its atexit
// destructor 0x142b5b5a0.
SettingT<GameSettingCollection> fTimeSpanMidnightEnd("fTimeSpanMidnightEnd", 6.0f);

// @f4 0x142b5b5e0
// src: PC_PDB_2019 0x1429b3e40: fTimeSpanMidnightStart. One definition, two functions: its dynamic initializer 0x1429b3e40 and its atexit
// destructor 0x142b5b5e0.
SettingT<GameSettingCollection> fTimeSpanMidnightStart("fTimeSpanMidnightStart", 0.0f);

// @f4 0x142b5b620
// src: PC_PDB_2019 0x1429b3eb0: fTimeSpanMorningEnd. One definition, two functions: its dynamic initializer 0x1429b3eb0 and its atexit
// destructor 0x142b5b620.
SettingT<GameSettingCollection> fTimeSpanMorningEnd("fTimeSpanMorningEnd", 12.0f);

// @f4 0x142b5b660
// src: PC_PDB_2019 0x1429b3f20: fTimeSpanMorningStart. One definition, two functions: its dynamic initializer 0x1429b3f20 and its atexit
// destructor 0x142b5b660.
SettingT<GameSettingCollection> fTimeSpanMorningStart("fTimeSpanMorningStart", 9.0f);

// @f4 0x142b5b6a0
// src: PC_PDB_2019 0x1429b3f90: fTimeSpanNightEnd. One definition, two functions: its dynamic initializer 0x1429b3f90 and its atexit
// destructor 0x142b5b6a0.
SettingT<GameSettingCollection> fTimeSpanNightEnd("fTimeSpanNightEnd", 0.0f);

// @f4 0x142b5b6e0
// src: PC_PDB_2019 0x1429b4000: fTimeSpanNightStart. One definition, two functions: its dynamic initializer 0x1429b4000 and its atexit
// destructor 0x142b5b6e0.
SettingT<GameSettingCollection> fTimeSpanNightStart("fTimeSpanNightStart", 21.0f);

// @f4 0x142b5b720
// src: PC_PDB_2019 0x1429b4070: fTimeSpanSunriseEnd. One definition, two functions: its dynamic initializer 0x1429b4070 and its atexit
// destructor 0x142b5b720.
SettingT<GameSettingCollection> fTimeSpanSunriseEnd("fTimeSpanSunriseEnd", 9.0f);

// @f4 0x142b5b760
// src: PC_PDB_2019 0x1429b40e0: fTimeSpanSunriseStart. One definition, two functions: its dynamic initializer 0x1429b40e0 and its atexit
// destructor 0x142b5b760.
SettingT<GameSettingCollection> fTimeSpanSunriseStart("fTimeSpanSunriseStart", 6.0f);

// @f4 0x142b5b7a0
// src: PC_PDB_2019 0x1429b4150: fTimeSpanSunsetEnd. One definition, two functions: its dynamic initializer 0x1429b4150 and its atexit
// destructor 0x142b5b7a0.
SettingT<GameSettingCollection> fTimeSpanSunsetEnd("fTimeSpanSunsetEnd", 21.0f);

// @f4 0x142b5b7e0
// src: PC_PDB_2019 0x1429b41c0: fTimeSpanSunsetStart. One definition, two functions: its dynamic initializer 0x1429b41c0 and its atexit
// destructor 0x142b5b7e0.
SettingT<GameSettingCollection> fTimeSpanSunsetStart("fTimeSpanSunsetStart", 18.0f);

// @f4 0x142b5b820
namespace ns_atexit_sDayFriday {
// src: PC_PDB_2019 0x1429b4230: sDayFriday. One definition, two functions: its dynamic initializer 0x1429b4230 and its atexit
// destructor 0x142b5b820.
SettingT<GameSettingCollection> sDayFriday("sDayFriday", "Fredas");
}   // namespace ns_atexit_sDayFriday

// @f4 0x142b5b860
namespace ns_atexit_sDayMonday {
// src: PC_PDB_2019 0x1429b4290: sDayMonday. One definition, two functions: its dynamic initializer 0x1429b4290 and its atexit
// destructor 0x142b5b860.
SettingT<GameSettingCollection> sDayMonday("sDayMonday", "Morndas");
}   // namespace ns_atexit_sDayMonday

// @f4 0x142b5b8a0
// src: PC_PDB_2019 0x1429b42f0: sDaySaturday. One definition, two functions: its dynamic initializer 0x1429b42f0 and its atexit
// destructor 0x142b5b8a0.
SettingT<GameSettingCollection> sDaySaturday("sDaySaturday", "Loredas");

// @f4 0x142b5b8e0
namespace ns_atexit_sDaySunday {
// src: PC_PDB_2019 0x1429b4350: sDaySunday. One definition, two functions: its dynamic initializer 0x1429b4350 and its atexit
// destructor 0x142b5b8e0.
SettingT<GameSettingCollection> sDaySunday("sDaySunday", "Sundas");
}   // namespace ns_atexit_sDaySunday

// @f4 0x142b5b920
namespace ns_atexit_sDayThursday {
// src: PC_PDB_2019 0x1429b43b0: sDayThursday. One definition, two functions: its dynamic initializer 0x1429b43b0 and its atexit
// destructor 0x142b5b920.
SettingT<GameSettingCollection> sDayThursday("sDayThursday", "Turdas");
}   // namespace ns_atexit_sDayThursday

// @f4 0x142b5b960
namespace ns_atexit_sDayTuesday {
// src: PC_PDB_2019 0x1429b4410: sDayTuesday. One definition, two functions: its dynamic initializer 0x1429b4410 and its atexit
// destructor 0x142b5b960.
SettingT<GameSettingCollection> sDayTuesday("sDayTuesday", "Tirdas");
}   // namespace ns_atexit_sDayTuesday

// @f4 0x142b5b9a0
// src: PC_PDB_2019 0x1429b4470: sDayWednesday. One definition, two functions: its dynamic initializer 0x1429b4470 and its atexit
// destructor 0x142b5b9a0.
SettingT<GameSettingCollection> sDayWednesday("sDayWednesday", "Middas");

// @f4 0x142b5b9e0
namespace ns_atexit_sDefaultOrdSuffix {
// src: PC_PDB_2019 0x1429b44d0: sDefaultOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b44d0 and its atexit
// destructor 0x142b5b9e0.
SettingT<GameSettingCollection> sDefaultOrdSuffix("sDefaultOrdSuffix", "th");
}   // namespace ns_atexit_sDefaultOrdSuffix

// @f4 0x142b5ba20
namespace ns_atexit_sFirstOrdSuffix {
// src: PC_PDB_2019 0x1429b4530: sFirstOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b4530 and its atexit
// destructor 0x142b5ba20.
SettingT<GameSettingCollection> sFirstOrdSuffix("sFirstOrdSuffix", "st");
}   // namespace ns_atexit_sFirstOrdSuffix

// @f4 0x142b5ba60
namespace ns_atexit_sHolidayEmperorsBirthday {
// src: PC_PDB_2019 0x1429b4590: sHolidayEmperorsBirthday. One definition, two functions: its dynamic initializer 0x1429b4590 and its atexit
// destructor 0x142b5ba60.
SettingT<GameSettingCollection> sHolidayEmperorsBirthday("sHolidayEmperorsBirthday", "Emperor's Birthday");
}   // namespace ns_atexit_sHolidayEmperorsBirthday

// @f4 0x142b5baa0
// src: PC_PDB_2019 0x1429b45f0: sHolidayFirstPlanting. One definition, two functions: its dynamic initializer 0x1429b45f0 and its atexit
// destructor 0x142b5baa0.
SettingT<GameSettingCollection> sHolidayFirstPlanting("sHolidayFirstPlanting", "First Planting");

// @f4 0x142b5bae0
namespace ns_atexit_sHolidayHarvestsEnd {
// src: PC_PDB_2019 0x1429b4650: sHolidayHarvestsEnd. One definition, two functions: its dynamic initializer 0x1429b4650 and its atexit
// destructor 0x142b5bae0.
SettingT<GameSettingCollection> sHolidayHarvestsEnd("sHolidayHarvestsEnd", "Harvest's End");
}   // namespace ns_atexit_sHolidayHarvestsEnd

// @f4 0x142b5bb20
namespace ns_atexit_sHolidayJestersDay {
// src: PC_PDB_2019 0x1429b46b0: sHolidayJestersDay. One definition, two functions: its dynamic initializer 0x1429b46b0 and its atexit
// destructor 0x142b5bb20.
SettingT<GameSettingCollection> sHolidayJestersDay("sHolidayJestersDay", "Jester's Day");
}   // namespace ns_atexit_sHolidayJestersDay

// @f4 0x142b5bb60
namespace ns_atexit_sHolidayMerchantsFestival {
// src: PC_PDB_2019 0x1429b4710: sHolidayMerchantsFestival. One definition, two functions: its dynamic initializer 0x1429b4710 and its atexit
// destructor 0x142b5bb60.
SettingT<GameSettingCollection> sHolidayMerchantsFestival("sHolidayMerchantsFestival", "Merchant's Festival");
}   // namespace ns_atexit_sHolidayMerchantsFestival

// @f4 0x142b5bba0
// src: PC_PDB_2019 0x1429b4770: sHolidayMidYearCelebration. One definition, two functions: its dynamic initializer 0x1429b4770 and its atexit
// destructor 0x142b5bba0.
SettingT<GameSettingCollection> sHolidayMidYearCelebration("sHolidayMidYearCelebration", "Mid Year Celebration");

// @f4 0x142b5bbe0
namespace ns_atexit_sHolidayNewLifeFestival {
// src: PC_PDB_2019 0x1429b47d0: sHolidayNewLifeFestival. One definition, two functions: its dynamic initializer 0x1429b47d0 and its atexit
// destructor 0x142b5bbe0.
SettingT<GameSettingCollection> sHolidayNewLifeFestival("sHolidayNewLifeFestival", "New Life Festival");
}   // namespace ns_atexit_sHolidayNewLifeFestival

// @f4 0x142b5bc20
namespace ns_atexit_sHolidayNorthWindsPrayer {
// src: PC_PDB_2019 0x1429b4830: sHolidayNorthWindsPrayer. One definition, two functions: its dynamic initializer 0x1429b4830 and its atexit
// destructor 0x142b5bc20.
SettingT<GameSettingCollection> sHolidayNorthWindsPrayer("sHolidayNorthWindsPrayer", "North Wind's Prayer");
}   // namespace ns_atexit_sHolidayNorthWindsPrayer

// @f4 0x142b5bc60
namespace ns_atexit_sHolidayOldLifeFestival {
// src: PC_PDB_2019 0x1429b4890: sHolidayOldLifeFestival. One definition, two functions: its dynamic initializer 0x1429b4890 and its atexit
// destructor 0x142b5bc60.
SettingT<GameSettingCollection> sHolidayOldLifeFestival("sHolidayOldLifeFestival", "Old Life Festival");
}   // namespace ns_atexit_sHolidayOldLifeFestival

// @f4 0x142b5bca0
// src: PC_PDB_2019 0x1429b48f0: sHolidaySecondPlanting. One definition, two functions: its dynamic initializer 0x1429b48f0 and its atexit
// destructor 0x142b5bca0.
SettingT<GameSettingCollection> sHolidaySecondPlanting("sHolidaySecondPlanting", "Second Planting");

// @f4 0x142b5bce0
namespace ns_atexit_sHolidaySouthWindsPrayer {
// src: PC_PDB_2019 0x1429b4950: sHolidaySouthWindsPrayer. One definition, two functions: its dynamic initializer 0x1429b4950 and its atexit
// destructor 0x142b5bce0.
SettingT<GameSettingCollection> sHolidaySouthWindsPrayer("sHolidaySouthWindsPrayer", "South Wind's Prayer");
}   // namespace ns_atexit_sHolidaySouthWindsPrayer

// @f4 0x142b5bd20
namespace ns_atexit_sHolidaySunsRest {
// src: PC_PDB_2019 0x1429b49b0: sHolidaySunsRest. One definition, two functions: its dynamic initializer 0x1429b49b0 and its atexit
// destructor 0x142b5bd20.
SettingT<GameSettingCollection> sHolidaySunsRest("sHolidaySunsRest", "Sun's Rest");
}   // namespace ns_atexit_sHolidaySunsRest

// @f4 0x142b5bd60
namespace ns_atexit_sHolidayTalesAndTallows {
// src: PC_PDB_2019 0x1429b4a10: sHolidayTalesAndTallows. One definition, two functions: its dynamic initializer 0x1429b4a10 and its atexit
// destructor 0x142b5bd60.
SettingT<GameSettingCollection> sHolidayTalesAndTallows("sHolidayTalesAndTallows", "Tales and Tallows");
}   // namespace ns_atexit_sHolidayTalesAndTallows

// @f4 0x142b5bda0
// src: PC_PDB_2019 0x1429b4a70: sHolidayWarriorsFestival. One definition, two functions: its dynamic initializer 0x1429b4a70 and its atexit
// destructor 0x142b5bda0.
SettingT<GameSettingCollection> sHolidayWarriorsFestival("sHolidayWarriorsFestival", "Warrior's Festival");

// @f4 0x142b5bde0
namespace ns_atexit_sHolidayWitchesFestival {
// src: PC_PDB_2019 0x1429b4ad0: sHolidayWitchesFestival. One definition, two functions: its dynamic initializer 0x1429b4ad0 and its atexit
// destructor 0x142b5bde0.
SettingT<GameSettingCollection> sHolidayWitchesFestival("sHolidayWitchesFestival", "Witches' Festival");
}   // namespace ns_atexit_sHolidayWitchesFestival

// @f4 0x142b5be20
namespace ns_atexit_sMonthApril {
// src: PC_PDB_2019 0x1429b4b30: sMonthApril. One definition, two functions: its dynamic initializer 0x1429b4b30 and its atexit
// destructor 0x142b5be20.
SettingT<GameSettingCollection> sMonthApril("sMonthApril", "Rains Hand");
}   // namespace ns_atexit_sMonthApril

// @f4 0x142b5be60
namespace ns_atexit_sMonthAugust {
// src: PC_PDB_2019 0x1429b4b90: sMonthAugust. One definition, two functions: its dynamic initializer 0x1429b4b90 and its atexit
// destructor 0x142b5be60.
SettingT<GameSettingCollection> sMonthAugust("sMonthAugust", "Last Seed");
}   // namespace ns_atexit_sMonthAugust

// @f4 0x142b5bea0
// src: PC_PDB_2019 0x1429b4bf0: sMonthDecember. One definition, two functions: its dynamic initializer 0x1429b4bf0 and its atexit
// destructor 0x142b5bea0.
SettingT<GameSettingCollection> sMonthDecember("sMonthDecember", "Evening Star");

// @f4 0x142b5bee0
namespace ns_atexit_sMonthFebruary {
// src: PC_PDB_2019 0x1429b4c50: sMonthFebruary. One definition, two functions: its dynamic initializer 0x1429b4c50 and its atexit
// destructor 0x142b5bee0.
SettingT<GameSettingCollection> sMonthFebruary("sMonthFebruary", "Sun's Dawn");
}   // namespace ns_atexit_sMonthFebruary

// @f4 0x142b5bf20
namespace ns_atexit_sMonthJanuary {
// src: PC_PDB_2019 0x1429b4cb0: sMonthJanuary. One definition, two functions: its dynamic initializer 0x1429b4cb0 and its atexit
// destructor 0x142b5bf20.
SettingT<GameSettingCollection> sMonthJanuary("sMonthJanuary", "Morning Star");
}   // namespace ns_atexit_sMonthJanuary

// @f4 0x142b5bf60
namespace ns_atexit_sMonthJuly {
// src: PC_PDB_2019 0x1429b4d10: sMonthJuly. One definition, two functions: its dynamic initializer 0x1429b4d10 and its atexit
// destructor 0x142b5bf60.
SettingT<GameSettingCollection> sMonthJuly("sMonthJuly", "Sun's Height");
}   // namespace ns_atexit_sMonthJuly

// @f4 0x142b5bfa0
// src: PC_PDB_2019 0x1429b4d70: sMonthJune. One definition, two functions: its dynamic initializer 0x1429b4d70 and its atexit
// destructor 0x142b5bfa0.
SettingT<GameSettingCollection> sMonthJune("sMonthJune", "Mid Year");

// @f4 0x142b5bfe0
namespace ns_atexit_sMonthMarch {
// src: PC_PDB_2019 0x1429b4dd0: sMonthMarch. One definition, two functions: its dynamic initializer 0x1429b4dd0 and its atexit
// destructor 0x142b5bfe0.
SettingT<GameSettingCollection> sMonthMarch("sMonthMarch", "First Seed");
}   // namespace ns_atexit_sMonthMarch

// @f4 0x142b5c020
namespace ns_atexit_sMonthMay {
// src: PC_PDB_2019 0x1429b4e30: sMonthMay. One definition, two functions: its dynamic initializer 0x1429b4e30 and its atexit
// destructor 0x142b5c020.
SettingT<GameSettingCollection> sMonthMay("sMonthMay", "Second Seed");
}   // namespace ns_atexit_sMonthMay

// @f4 0x142b5c060
namespace ns_atexit_sMonthNovember {
// src: PC_PDB_2019 0x1429b4e90: sMonthNovember. One definition, two functions: its dynamic initializer 0x1429b4e90 and its atexit
// destructor 0x142b5c060.
SettingT<GameSettingCollection> sMonthNovember("sMonthNovember", "Sun's Dusk");
}   // namespace ns_atexit_sMonthNovember

// @f4 0x142b5c0a0
// src: PC_PDB_2019 0x1429b4ef0: sMonthOctober. One definition, two functions: its dynamic initializer 0x1429b4ef0 and its atexit
// destructor 0x142b5c0a0.
SettingT<GameSettingCollection> sMonthOctober("sMonthOctober", "Frost Fall");

// @f4 0x142b5c0e0
namespace ns_atexit_sMonthSeptember {
// src: PC_PDB_2019 0x1429b4f50: sMonthSeptember. One definition, two functions: its dynamic initializer 0x1429b4f50 and its atexit
// destructor 0x142b5c0e0.
SettingT<GameSettingCollection> sMonthSeptember("sMonthSeptember", "Heart Fire");
}   // namespace ns_atexit_sMonthSeptember

// @f4 0x142b5c120
namespace ns_atexit_sSeasonFall {
// src: PC_PDB_2019 0x1429b4fb0: sSeasonFall. One definition, two functions: its dynamic initializer 0x1429b4fb0 and its atexit
// destructor 0x142b5c120.
SettingT<GameSettingCollection> sSeasonFall("sSeasonFall", "Fall");
}   // namespace ns_atexit_sSeasonFall

// @f4 0x142b5c160
namespace ns_atexit_sSeasonSpring {
// src: PC_PDB_2019 0x1429b5010: sSeasonSpring. One definition, two functions: its dynamic initializer 0x1429b5010 and its atexit
// destructor 0x142b5c160.
SettingT<GameSettingCollection> sSeasonSpring("sSeasonSpring", "Spring");
}   // namespace ns_atexit_sSeasonSpring

// @f4 0x142b5c1a0
// src: PC_PDB_2019 0x1429b5070: sSeasonSummer. One definition, two functions: its dynamic initializer 0x1429b5070 and its atexit
// destructor 0x142b5c1a0.
SettingT<GameSettingCollection> sSeasonSummer("sSeasonSummer", "Summer");

// @f4 0x142b5c1e0
namespace ns_atexit_sSeasonWinter {
// src: PC_PDB_2019 0x1429b50d0: sSeasonWinter. One definition, two functions: its dynamic initializer 0x1429b50d0 and its atexit
// destructor 0x142b5c1e0.
SettingT<GameSettingCollection> sSeasonWinter("sSeasonWinter", "Winter");
}   // namespace ns_atexit_sSeasonWinter

// @f4 0x142b5c220
namespace ns_atexit_sSecondOrdSuffix {
// src: PC_PDB_2019 0x1429b5130: sSecondOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b5130 and its atexit
// destructor 0x142b5c220.
SettingT<GameSettingCollection> sSecondOrdSuffix("sSecondOrdSuffix", "nd");
}   // namespace ns_atexit_sSecondOrdSuffix

// @f4 0x142b5c260
namespace ns_atexit_sThirdOrdSuffix {
// src: PC_PDB_2019 0x1429b5190: sThirdOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b5190 and its atexit
// destructor 0x142b5c260.
SettingT<GameSettingCollection> sThirdOrdSuffix("sThirdOrdSuffix", "rd");
}   // namespace ns_atexit_sThirdOrdSuffix

// @f4 0x142b5c2a0
// src: PC_PDB_2019 0x1429b51f0: sTimeAM. One definition, two functions: its dynamic initializer 0x1429b51f0 and its atexit
// destructor 0x142b5c2a0.
SettingT<GameSettingCollection> sTimeAM("sTimeAM", "AM");

// @f4 0x142b5c2e0
namespace ns_atexit_sTimeHours {
// src: PC_PDB_2019 0x1429b5250: sTimeHours. One definition, two functions: its dynamic initializer 0x1429b5250 and its atexit
// destructor 0x142b5c2e0.
SettingT<GameSettingCollection> sTimeHours("sTimeHours", "Hours");
}   // namespace ns_atexit_sTimeHours

// @f4 0x142b5c320
namespace ns_atexit_sTimeMinutes {
// src: PC_PDB_2019 0x1429b52b0: sTimeMinutes. One definition, two functions: its dynamic initializer 0x1429b52b0 and its atexit
// destructor 0x142b5c320.
SettingT<GameSettingCollection> sTimeMinutes("sTimeMinutes", "Minutes");
}   // namespace ns_atexit_sTimeMinutes

// @f4 0x142b5c360
namespace ns_atexit_sTimePM {
// src: PC_PDB_2019 0x1429b5310: sTimePM. One definition, two functions: its dynamic initializer 0x1429b5310 and its atexit
// destructor 0x142b5c360.
SettingT<GameSettingCollection> sTimePM("sTimePM", "PM");
}   // namespace ns_atexit_sTimePM

// @f4 0x142b5c3a0
// src: PC_PDB_2019 0x1429b5370: sTimeSpanAfternoon. One definition, two functions: its dynamic initializer 0x1429b5370 and its atexit
// destructor 0x142b5c3a0.
SettingT<GameSettingCollection> sTimeSpanAfternoon("sTimeSpanAfternoon", "afternoon");

// @f4 0x142b5c3e0
namespace ns_atexit_sTimeSpanEvening {
// src: PC_PDB_2019 0x1429b53d0: sTimeSpanEvening. One definition, two functions: its dynamic initializer 0x1429b53d0 and its atexit
// destructor 0x142b5c3e0.
SettingT<GameSettingCollection> sTimeSpanEvening("sTimeSpanEvening", "evening");
}   // namespace ns_atexit_sTimeSpanEvening

// @f4 0x142b5c420
namespace ns_atexit_sTimeSpanMidnight {
// src: PC_PDB_2019 0x1429b5430: sTimeSpanMidnight. One definition, two functions: its dynamic initializer 0x1429b5430 and its atexit
// destructor 0x142b5c420.
SettingT<GameSettingCollection> sTimeSpanMidnight("sTimeSpanMidnight", "midnight");
}   // namespace ns_atexit_sTimeSpanMidnight

// @f4 0x142b5c460
namespace ns_atexit_sTimeSpanMorning {
// src: PC_PDB_2019 0x1429b5490: sTimeSpanMorning. One definition, two functions: its dynamic initializer 0x1429b5490 and its atexit
// destructor 0x142b5c460.
SettingT<GameSettingCollection> sTimeSpanMorning("sTimeSpanMorning", "morning");
}   // namespace ns_atexit_sTimeSpanMorning

// @f4 0x142b5c4a0
// src: PC_PDB_2019 0x1429b54f0: sTimeSpanNight. One definition, two functions: its dynamic initializer 0x1429b54f0 and its atexit
// destructor 0x142b5c4a0.
SettingT<GameSettingCollection> sTimeSpanNight("sTimeSpanNight", "night");

// @f4 0x142b5c4e0
namespace ns_atexit_sTimeSpanSunrise {
// src: PC_PDB_2019 0x1429b5550: sTimeSpanSunrise. One definition, two functions: its dynamic initializer 0x1429b5550 and its atexit
// destructor 0x142b5c4e0.
SettingT<GameSettingCollection> sTimeSpanSunrise("sTimeSpanSunrise", "sunrise");
}   // namespace ns_atexit_sTimeSpanSunrise
