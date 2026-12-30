// Functions of game/ai/animation/ActorAnimationChannels in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab2b80  game/ai/animation/ActorAnimationChannels.cpp:49
namespace ns_init_fControllerIronSightMultSC {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fControllerIronSightMultSC;

void SettingT_INISettingCollection_InitCollection();
void atexit_fControllerIronSightMultSC();
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fControllerIronSightMultSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fControllerIronSightMultSC);
	etMemContextS = saved;
	return atexit_atonexit(atexit_fControllerIronSightMultSC);
}
}   // namespace ns_init_fControllerIronSightMultSC

// @f4 0x142ab2bf0  game/ai/animation/ActorAnimationChannels.cpp:45
namespace ns_init_fControllerXMaxSC {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fControllerXMaxSC();
extern "C" uint8_t fControllerXMaxSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fControllerXMaxSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fControllerXMaxSC);
}
}   // namespace ns_init_fControllerXMaxSC

// @f4 0x142ab2c60  game/ai/animation/ActorAnimationChannels.cpp:50
namespace ns_init_fControllerXOffsetSC {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fControllerXOffsetSC;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fControllerXOffset_Animation();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fControllerXOffsetSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fControllerXOffsetSC);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fControllerXOffset_Animation);
}
}   // namespace ns_init_fControllerXOffsetSC

// @f4 0x142ab2cd0  game/ai/animation/ActorAnimationChannels.cpp:47
namespace ns_init_fControllerXSpeedSC {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fControllerXSpeedSC();
extern "C" uint8_t fControllerXSpeedSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fControllerXSpeedSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fControllerXSpeedSC);
}
}   // namespace ns_init_fControllerXSpeedSC

// @f4 0x142ab2d40  game/ai/animation/ActorAnimationChannels.cpp:46
namespace ns_init_fControllerYMaxSC {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fControllerYMaxSC();
extern "C" uint8_t fControllerYMaxSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fControllerYMaxSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fControllerYMaxSC);
}
}   // namespace ns_init_fControllerYMaxSC

// @f4 0x142ab2db0  game/ai/animation/ActorAnimationChannels.cpp:51
namespace ns_init_fControllerYOffsetSC {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fControllerYOffsetSC;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fControllerYOffset_Animation();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fControllerYOffsetSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fControllerYOffsetSC);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fControllerYOffset_Animation);
}
}   // namespace ns_init_fControllerYOffsetSC

// @f4 0x142ab2e20  game/ai/animation/ActorAnimationChannels.cpp:48
namespace ns_init_fControllerYSpeedSC {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fControllerYSpeedSC();
extern "C" uint8_t fControllerYSpeedSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fControllerYSpeedSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fControllerYSpeedSC);
}
}   // namespace ns_init_fControllerYSpeedSC

// @f4 0x142ab2e90  game/ai/animation/ActorAnimationChannels.cpp:36
namespace ns_init_fDirectionDeadZoneS {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fDirectionDeadZoneS;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fDirectionDeadZone();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fDirectionDeadZoneS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fDirectionDeadZoneS);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fDirectionDeadZone);
}
}   // namespace ns_init_fDirectionDeadZoneS

// @f4 0x142ab2f00  game/ai/animation/ActorAnimationChannels.cpp:44
namespace ns_init_fDirectionSmoothedAccelerationSC {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fDirectionSmoothedAccelerationSC;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fDirectionSmoothedAcceleration_Animation();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fDirectionSmoothedAccelerationSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fDirectionSmoothedAccelerationSC);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fDirectionSmoothedAcceleration_Animation);
}
}   // namespace ns_init_fDirectionSmoothedAccelerationSC

// @f4 0x142ab2f70  game/ai/animation/ActorAnimationChannels.cpp:43
namespace ns_init_fDirectionSmoothedMaxSpeedSC {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fDirectionSmoothedMaxSpeedSC();
extern "C" uint8_t fDirectionSmoothedMaxSpeedSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fDirectionSmoothedMaxSpeedSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fDirectionSmoothedMaxSpeedSC);
}
}   // namespace ns_init_fDirectionSmoothedMaxSpeedSC

// @f4 0x142ab3020  game/ai/animation/ActorAnimationChannels.cpp:42
namespace ns_init_fPlayerFirstSpeedBlendOutTimeSC {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPlayerFirstSpeedBlendOutTimeSC();
extern "C" uint8_t fPlayerFirstSpeedBlendOutTimeSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fPlayerFirstSpeedBlendOutTimeSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fPlayerFirstSpeedBlendOutTimeSC);
}
}   // namespace ns_init_fPlayerFirstSpeedBlendOutTimeSC

// @f4 0x142ab3100  game/ai/animation/ActorAnimationChannels.cpp:40
namespace ns_init_fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC();
extern "C" uint8_t fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC);
}
}   // namespace ns_init_fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC

// @f4 0x142ab3170  game/ai/animation/ActorAnimationChannels.cpp:39
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fRotationSpeedBlendOutTimeSC();
extern "C" uint8_t fRotationSpeedBlendOutTimeSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fRotationSpeedBlendOutTimeSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fRotationSpeedBlendOutTimeSC);
}

// @f4 0x142ab3250  game/ai/animation/ActorAnimationChannels.cpp:37
namespace ns_init_fRotationSpeedDeltaSmoothedMaxSpeedSC {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fRotationSpeedDeltaSmoothedMaxSpeedSC;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fRotationSpeedDeltaSmoothedMaxSpeed_Animation();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fRotationSpeedDeltaSmoothedMaxSpeedSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fRotationSpeedDeltaSmoothedMaxSpeedSC);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fRotationSpeedDeltaSmoothedMaxSpeed_Animation);
}
}   // namespace ns_init_fRotationSpeedDeltaSmoothedMaxSpeedSC
