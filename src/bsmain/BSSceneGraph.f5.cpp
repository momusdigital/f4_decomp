// Functions of bsmain/BSSceneGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142af4f50  bsmain/BSSceneGraph.cpp:34
namespace ns_init_BSSceneGraph_fDefault1stPersonFOV {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSSceneGraph_fDefault1stPersonFOV();
extern "C" uint8_t BSSceneGraph_fDefault1stPersonFOV[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSSceneGraph_fDefault1stPersonFOV);
    etMemContextS = prev;
    atexit_atonexit(atexit_BSSceneGraph_fDefault1stPersonFOV);
}
}   // namespace ns_init_BSSceneGraph_fDefault1stPersonFOV

// @f4 0x142af4fc0  bsmain/BSSceneGraph.cpp:33
namespace ns_init_BSSceneGraph_fDefaultWorldFOV {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSSceneGraph_fDefaultWorldFOV();
extern "C" uint8_t BSSceneGraph_fDefaultWorldFOV[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSSceneGraph_fDefaultWorldFOV);
    etMemContextS = prev;
    atexit_atonexit(atexit_BSSceneGraph_fDefaultWorldFOV);
}
}   // namespace ns_init_BSSceneGraph_fDefaultWorldFOV

// @f4 0x142af5030  bsmain/BSSceneGraph.cpp:32
namespace ns_init_BSSceneGraph_fNear1stPersonDistance {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSSceneGraph_fNear1stPersonDistance();
extern "C" uint8_t BSSceneGraph_fNear1stPersonDistance[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSSceneGraph_fNear1stPersonDistance);
    etMemContextS = prev;
    atexit_atonexit(atexit_BSSceneGraph_fNear1stPersonDistance);
}
}   // namespace ns_init_BSSceneGraph_fNear1stPersonDistance

// @f4 0x142af50a0  bsmain/BSSceneGraph.cpp:31
namespace ns_init_BSSceneGraph_fNearDistance {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSSceneGraph_fNearDistance();
extern "C" uint8_t BSSceneGraph_fNearDistance[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSSceneGraph_fNearDistance);
    etMemContextS = prev;
    atexit_atonexit(atexit_BSSceneGraph_fNearDistance);
}
}   // namespace ns_init_BSSceneGraph_fNearDistance

// @f4 0x142af5110  bsmain/BSSceneGraph.cpp:29
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSSceneGraph_fNoLODFarDistanceMax();
extern "C" uint8_t BSSceneGraph_fNoLODFarDistanceMax[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSSceneGraph_fNoLODFarDistanceMax);
    etMemContextS = prev;
    atexit_atonexit(atexit_BSSceneGraph_fNoLODFarDistanceMax);
}

// @f4 0x142af5180  bsmain/BSSceneGraph.cpp:28
namespace ns_init_BSSceneGraph_fNoLODFarDistanceMin {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSSceneGraph_fNoLODFarDistanceMin();
extern "C" uint8_t BSSceneGraph_fNoLODFarDistanceMin[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSSceneGraph_fNoLODFarDistanceMin);
    etMemContextS = prev;
    atexit_atonexit(atexit_BSSceneGraph_fNoLODFarDistanceMin);
}
}   // namespace ns_init_BSSceneGraph_fNoLODFarDistanceMin

// @f4 0x142af51f0  bsmain/BSSceneGraph.cpp:30
namespace ns_init_BSSceneGraph_fNoLODFarDistancePct {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSSceneGraph_fNoLODFarDistancePct();
extern "C" uint8_t BSSceneGraph_fNoLODFarDistancePct[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSSceneGraph_fNoLODFarDistancePct);
    etMemContextS = prev;
    atexit_atonexit(atexit_BSSceneGraph_fNoLODFarDistancePct);
}
}   // namespace ns_init_BSSceneGraph_fNoLODFarDistancePct
