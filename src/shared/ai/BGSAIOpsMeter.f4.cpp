// Functions of shared/ai/BGSAIOpsMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a55d80  shared/ai/BGSAIOpsMeter.cpp:33
namespace ns_init_iEnumRefsAllowedPerFrame {
// src: PC_PDB_2019 0x142a55d80: iEnumRefsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55d80 and its atexit
// destructor 0x142bb8290.
SettingT<INISettingCollection> iEnumRefsAllowedPerFrame("iEnumRefsAllowedPerFrame:General", 1);
}   // namespace ns_init_iEnumRefsAllowedPerFrame

// @f4 0x142a55de0  shared/ai/BGSAIOpsMeter.cpp:30
namespace ns_init_iMaxPathRequestsPerFrameTracked {
// src: PC_PDB_2019 0x142a55de0: iMaxPathRequestsPerFrameTracked. One definition, two functions: its dynamic initializer 0x142a55de0 and its atexit
// destructor 0x142bb82d0.
SettingT<INISettingCollection> iMaxPathRequestsPerFrameTracked("iMaxPathRequestsPerFrameTracked:Pathfinding", 32);
}   // namespace ns_init_iMaxPathRequestsPerFrameTracked

// @f4 0x142a55e40  shared/ai/BGSAIOpsMeter.cpp:26
namespace ns_init_iPathRequestsAllowedPerFrame {
// src: PC_PDB_2019 0x142a55e40: iPathRequestsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55e40 and its atexit
// destructor 0x142bb8310.
SettingT<INISettingCollection> iPathRequestsAllowedPerFrame("iPathRequestsAllowedPerFrame:Pathfinding", 2);
}   // namespace ns_init_iPathRequestsAllowedPerFrame

// @f4 0x142a55ea0  shared/ai/BGSAIOpsMeter.cpp:37
namespace ns_init_iUpdateDetectionsAllowedPerFrame {
// src: PC_PDB_2019 0x142a55ea0: iUpdateDetectionsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55ea0 and its atexit
// destructor 0x142bb8350.
SettingT<INISettingCollection> iUpdateDetectionsAllowedPerFrame("iUpdateDetectionsAllowedPerFrame:General", 100);
}   // namespace ns_init_iUpdateDetectionsAllowedPerFrame

// @f4 0x142bb8290
// src: PC_PDB_2019 0x142a55d80: iEnumRefsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55d80 and its atexit
// destructor 0x142bb8290.
SettingT<INISettingCollection> iEnumRefsAllowedPerFrame("iEnumRefsAllowedPerFrame:General", 1);

// @f4 0x142bb82d0
namespace ns_atexit_iMaxPathRequestsPerFrameTracked {
// src: PC_PDB_2019 0x142a55de0: iMaxPathRequestsPerFrameTracked. One definition, two functions: its dynamic initializer 0x142a55de0 and its atexit
// destructor 0x142bb82d0.
SettingT<INISettingCollection> iMaxPathRequestsPerFrameTracked("iMaxPathRequestsPerFrameTracked:Pathfinding", 32);
}   // namespace ns_atexit_iMaxPathRequestsPerFrameTracked

// @f4 0x142bb8310
namespace ns_atexit_iPathRequestsAllowedPerFrame {
// src: PC_PDB_2019 0x142a55e40: iPathRequestsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55e40 and its atexit
// destructor 0x142bb8310.
SettingT<INISettingCollection> iPathRequestsAllowedPerFrame("iPathRequestsAllowedPerFrame:Pathfinding", 2);
}   // namespace ns_atexit_iPathRequestsAllowedPerFrame

// @f4 0x142bb8350
namespace ns_atexit_iUpdateDetectionsAllowedPerFrame {
// src: PC_PDB_2019 0x142a55ea0: iUpdateDetectionsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55ea0 and its atexit
// destructor 0x142bb8350.
SettingT<INISettingCollection> iUpdateDetectionsAllowedPerFrame("iUpdateDetectionsAllowedPerFrame:General", 100);
}   // namespace ns_atexit_iUpdateDetectionsAllowedPerFrame
