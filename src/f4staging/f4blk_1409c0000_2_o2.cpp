// src/f4staging/f4blk_1409c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <string.h>

// @f4 0x1409c2340
namespace f4m_1409c2340 {
// src: reasoned name. A tracked value: an id, a part at +8, the value at +0xc and a limit at +0x10.
struct LimitedValue {
    uint32_t id;    // 00
    char unk04[4];
    char part[4];   // 08
    float value;    // 0C
    float limit;    // 10
};

void FUN_1409c1f20(void* part, uint32_t id, float delta, void* owner);  // applies the change

// src: reasoned name. Applies the delta when it stays within the limit (0); otherwise 1.
uint32_t FUN_1409c2340(void* owner, LimitedValue* tracked, float delta)
{
    if (tracked->limit - (delta + tracked->value) >= 0.0f) {
        FUN_1409c1f20(tracked->part, tracked->id, delta, owner);
        return 0;
    }
    return 1;
}
}   // namespace f4m_1409c2340

// @f4 0x1409c2390
namespace f4m_1409c2390 {
enum StateTransitionResult {
    STATE_TRANSITION_CONTINUE = 0,
    STATE_TRANSITION_COMPLETE = 1
};

struct SplineData {
    uint32_t f00;
    float fCurrentTime;
    float fDuration;
};

struct InternalInstanceData {
    int iNumValues;
    int eState;
    SplineData Spline;
};

extern void FUN_1409c1720(InternalInstanceData& arData);
extern void FUN_1409c1f20(SplineData& arSpline, int aiNumValues, float afUpdateTime, float* apCurrentValues);

static StateTransitionResult CatmullRomSplineEnd(
    float* apCurrentValues,
    InternalInstanceData& arData,
    float afUpdateTime)
{
    StateTransitionResult eResult = STATE_TRANSITION_CONTINUE;
    if (arData.Spline.fDuration - (afUpdateTime + arData.Spline.fCurrentTime) >= 0.0f) {
        FUN_1409c1f20(arData.Spline, arData.iNumValues, afUpdateTime, apCurrentValues);
    } else {
        eResult = STATE_TRANSITION_COMPLETE;
    }
    return eResult;
}

// src: PC_PDB_2019 0x1409c2390
StateTransitionResult CatmullRomSplineStartOrContinue(
    float* apCurrentValues,
    InternalInstanceData& arData,
    float afUpdateTime)
{
    StateTransitionResult eResult = STATE_TRANSITION_CONTINUE;
    float fRemainingTime = arData.Spline.fDuration - (afUpdateTime + arData.Spline.fCurrentTime);
    if (fRemainingTime >= 0.0f) {
        FUN_1409c1f20(arData.Spline, arData.iNumValues, afUpdateTime, apCurrentValues);
    } else {
        FUN_1409c1720(arData);
        switch (arData.eState) {
        case 6:
            eResult = CatmullRomSplineStartOrContinue(apCurrentValues, arData, -fRemainingTime);
            break;
        case 7:
            eResult = CatmullRomSplineEnd(apCurrentValues, arData, -fRemainingTime);
            break;
        default:
            eResult = STATE_TRANSITION_COMPLETE;
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_1409c2390

// @f4 0x1409c24c0
namespace f4m_1409c24c0 {
extern BSSpinLock DAT_145a5e378;

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

#pragma pack(push,4)
struct PoolEntry_1409c24c0
{
    int64_t head;                     // 0x00
    char pad08[0x24 - 8];
};
#pragma pack(pop)

extern uint32_t DAT_145a5e340;
extern PoolEntry_1409c24c0 DAT_145a5dc80[0x30];

struct GlobalLock_1409c24c0
{
    GlobalLock_1409c24c0() throw() { FUN_1400244d0(&DAT_145a5e378, 0); }
    ~GlobalLock_1409c24c0() throw()
    {
        uint32_t expected = DAT_145a5e378.lockCount;
        uint32_t count = expected - 1;
        if (count == 0)
        {
            DAT_145a5e378.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&DAT_145a5e378.lockCount, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&DAT_145a5e378.lockCount);
        }
    }
};

uint32_t FUN_1409c24c0()
{
    uint32_t index = 0xffffffff;
    {
        GlobalLock_1409c24c0 guard;
        uint32_t head = DAT_145a5e340;
        if (head < 0x30)
        {
            index = head;
            DAT_145a5e340 = (uint32_t)DAT_145a5dc80[head].head;
        }
    }
    if (index != 0xffffffff)
        DAT_145a5dc80[index].head = -1;
    return index;
}
}   // namespace f4m_1409c24c0

// @f4 0x1409c2550
namespace f4m_1409c2550 {
struct Slot {
    uint32_t f[9];
};

extern "C" {
    extern BSSpinLock DAT_145a5e378;
    extern uint32_t DAT_145a5e340;
    extern Slot DAT_145a5dc80[];
}

void __fastcall FUN_1409c2550(uint32_t idx) {
    if (idx >= 0x30) {
        return;
    }
    DAT_145a5e378.Lock();
    DAT_145a5dc80[idx].f[0] = DAT_145a5e340;
    DAT_145a5e340 = idx;
    DAT_145a5e378.Unlock();
}
}   // namespace f4m_1409c2550

// @f4 0x1409c27e0
namespace f4m_1409c27e0 {
extern "C" void FUN_141b0f450(void* lock, void* arg);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b41e60(void* self);

extern "C" void* DAT_145a5e348;
extern "C" void* DAT_145a5e358;
extern "C" uint32_t DAT_145a5e354;
extern "C" void* DAT_145a5e360;
extern "C" void* DAT_145a5e368;
extern "C" void* DAT_145a5e370;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void FUN_1409c27e0()
{
    void* rbx = DAT_145a5e348;
    if (rbx == nullptr) {
        return;
    }
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
    void* rcx = DAT_145a5e358;
    DAT_145a5e348 = nullptr;
    if (rcx != nullptr) {
        int32_t rdi = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(rcx) - 8);
        uint8_t* rsi = reinterpret_cast<uint8_t*>(rcx) - 8;
        uint8_t* rbx2 = reinterpret_cast<uint8_t*>(rcx) + static_cast<int64_t>(rdi) * 8;
        --rdi;
        if (rdi >= 0) {
            do {
                rbx2 -= 8;
                FUN_141b41e60(rbx2);
                --rdi;
            } while (rdi >= 0);
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, rsi, false);
    }
    DAT_145a5e354 = 0;
    DAT_145a5e358 = nullptr;
    DAT_145a5e360 = nullptr;
    DAT_145a5e368 = nullptr;
    DAT_145a5e370 = nullptr;
}
}   // namespace f4m_1409c27e0

// @f4 0x1409c28e0
namespace f4m_1409c28e0 {
extern unsigned int DAT_145a5e354;   // state count
extern BSFixedString *DAT_145a5e358; // state names
extern float *DAT_145a5e360;         // state data, 54 floats per state

namespace FaceEmotionalIdles {
void ReplaceStateValues(const char *apStateName, float *afValues);
}

// src: PC_PDB_2019 0x1409c28e0
void FaceEmotionalIdles::ReplaceStateValues(const char *apStateName, float *afValues) {
  for (unsigned int i = 0; i < DAT_145a5e354; ++i) {
    const BSFixedString *pName = &DAT_145a5e358[i];
    if (!strcmp(apStateName, pName->QString())) {
      memcpy(&DAT_145a5e360[i * 54], afValues, 54 * sizeof(float));
      return;
    }
  }
}
}   // namespace f4m_1409c28e0

// @f4 0x1409c2a40
namespace f4m_1409c2a40 {
enum SEX { SEX_MALE = 0, SEX_FEMALE = 1, SEX_COUNT = 2 };

extern void FUN_1401d5180(unsigned int auiPhoneme, const float *apData,
                          SEX aeSex); // LipSynchUtility::UpdateOldPhoneme
extern void FUN_1401d51f0(unsigned int auiModifier, const float *apData,
                          SEX aeSex); // LipSynchUtility::UpdateOldModifier

extern unsigned int DAT_145a5e354;   // state count
extern BSFixedString *DAT_145a5e358; // state names
extern float *DAT_145a5e360;         // state data, 54 floats per state
extern const char *DAT_1436d9c90[SEX_COUNT][43]; // phoneme names
extern const char *DAT_1436d9f60[SEX_COUNT][17]; // modifier names

namespace FaceEmotionalIdles {
void FillPhonemesAndModifiersFromStates();
}

// src: PC_PDB_2019 0x1409c2a40
void FaceEmotionalIdles::FillPhonemesAndModifiersFromStates() {
  for (unsigned int i = 0; i < DAT_145a5e354; ++i) {
    bool bFound = false;
    for (int iSex = 0; !bFound && iSex < SEX_COUNT; ++iSex) {
      for (unsigned int j = 0; !bFound && j < 43; ++j) {
        if (!strcmp(DAT_1436d9c90[iSex][j], DAT_145a5e358[i].QString())) {
          FUN_1401d5180(j, &DAT_145a5e360[i * 54], (SEX)iSex);
          bFound = true;
        }
      }
      for (unsigned int j = 0; !bFound && j < 17; ++j) {
        if (!strcmp(DAT_1436d9f60[iSex][j], DAT_145a5e358[i].QString())) {
          FUN_1401d51f0(j, &DAT_145a5e360[i * 54], (SEX)iSex);
          bFound = true;
        }
      }
    }
  }
}
}   // namespace f4m_1409c2a40

// @f4 0x1409c2d90
namespace f4m_1409c2d90 {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;

    void* FUN_1409c2d90(uint32_t flags);
};

struct StringArrayHeader
{
    int32_t count;
    uint32_t reserved;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b41e60(FixedString* string);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeStringStorage(void* allocation)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}

void* FixedString::FUN_1409c2d90(uint32_t flags)
{
    if (flags & 2)
    {
        StringArrayHeader* header = reinterpret_cast<StringArrayHeader*>(this) - 1;
        int32_t count = header->count;
        FixedString* end = this + count;
        while (--count >= 0)
        {
            FUN_141b41e60(--end);
        }
        if (flags & 1)
        {
            FreeStringStorage(header);
        }
        return header;
    }

    FUN_141b41e60(this);
    if (flags & 1)
    {
        FreeStringStorage(this);
    }
    return this;
}
}   // namespace f4m_1409c2d90
