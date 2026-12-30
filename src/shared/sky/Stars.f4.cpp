// Functions of shared/sky/Stars in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "Setting.h"
#include "NiPointer.h"
#include "types/NiNode.h"
#include "types/SkyObject.h"
#include "types/Stars.h"

// @f4 0x140658ef0  shared/sky/Stars.cpp:62


namespace BSModelDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase;

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T>
    class EntryDB;

    template <class Traits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs
        {
            unsigned int uiFlags;
        };
    };

    template <class T, class Args>
    class Entry
    {
    public:
        unsigned char pad00[0x18];
        T Result;
    };

    template <class EntryT>
    class EntryQueue
    {
    public:
        unsigned char pad00[24];
        void Push(EntryT* apEntry);
    };

    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        EntryT* pEntry;

        void Release();
    };

    template <>
    class EntryDB<BSModelDB::DBTraits>
    {
    public:
        typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

        struct QueueRing
        {
            EntryQueue<ModelEntry> aQueues[512];
            unsigned int uiQueueIndex;

            void PushPrev(ModelEntry* apEntry)
            {
                unsigned int uiPrev = uiQueueIndex;
                for (int i = 0; i < 1; ++i) // Q14: match MSVC ring-index add 0x1ff codegen without stack spill
                    uiPrev += 511;
                aQueues[uiPrev & 511].Push(apEntry);
            }
        };

        unsigned char pad00[0x88700];
        QueueRing ring;

        void QueueRelease(ModelEntry* apEntry)
        {
            ring.PushPrev(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelEntryDB;
typedef ModelEntryDB::ModelEntry ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelEntryDB> ModelHandle;

extern ModelEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern ModelHandle hStars;

template <>
inline void BSResource::RHandleType<ModelEntry, ModelEntryDB>::Release()
{
    ModelEntry* p = pEntry;
    if (p)
    {
        pEntry = 0;
        ModelEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(p)))
            pDB->QueueRelease(p);
    }
}



// src: PC_PDB_2019 0x140658ef0
Stars::~Stars()
{
    spStars = 0;
    hStars.Release();
}

// @f4 0x1429db920  shared/sky/Stars.cpp:41
namespace ns_init_fStarsRotateDays {
// src: PC_PDB_2019 0x1429db920: fStarsRotateDays. One definition, two functions: its dynamic initializer 0x1429db920 and its atexit
// destructor 0x142b715d0.
SettingT<GameSettingCollection> fStarsRotateDays("fStarsRotateDays", 4.0f);
}   // namespace ns_init_fStarsRotateDays

// @f4 0x1429db990  shared/sky/Stars.cpp:42
namespace ns_init_fStarsRotateXAxis {
// src: PC_PDB_2019 0x1429db990: fStarsRotateXAxis. One definition, two functions: its dynamic initializer 0x1429db990 and its atexit
// destructor 0x142b71610.
SettingT<GameSettingCollection> fStarsRotateXAxis("fStarsRotateXAxis", 0.0f);
}   // namespace ns_init_fStarsRotateXAxis

// @f4 0x1429dba00  shared/sky/Stars.cpp:43
namespace ns_init_fStarsRotateYAxis {
// src: PC_PDB_2019 0x1429dba00: fStarsRotateYAxis. One definition, two functions: its dynamic initializer 0x1429dba00 and its atexit
// destructor 0x142b71650.
SettingT<GameSettingCollection> fStarsRotateYAxis("fStarsRotateYAxis", 0.0f);
}   // namespace ns_init_fStarsRotateYAxis

// @f4 0x1429dba70  shared/sky/Stars.cpp:44
namespace ns_init_fStarsRotateZAxis {
// src: PC_PDB_2019 0x1429dba70: fStarsRotateZAxis. One definition, two functions: its dynamic initializer 0x1429dba70 and its atexit
// destructor 0x142b71690.
SettingT<GameSettingCollection> fStarsRotateZAxis("fStarsRotateZAxis", 1.0f);
}   // namespace ns_init_fStarsRotateZAxis

// @f4 0x142b715d0
namespace ns_atexit_fStarsRotateDays {
// src: PC_PDB_2019 0x1429db920: fStarsRotateDays. One definition, two functions: its dynamic initializer 0x1429db920 and its atexit
// destructor 0x142b715d0.
SettingT<GameSettingCollection> fStarsRotateDays("fStarsRotateDays", 4.0f);
}   // namespace ns_atexit_fStarsRotateDays

// @f4 0x142b71610
namespace ns_atexit_fStarsRotateXAxis {
// src: PC_PDB_2019 0x1429db990: fStarsRotateXAxis. One definition, two functions: its dynamic initializer 0x1429db990 and its atexit
// destructor 0x142b71610.
SettingT<GameSettingCollection> fStarsRotateXAxis("fStarsRotateXAxis", 0.0f);
}   // namespace ns_atexit_fStarsRotateXAxis

// @f4 0x142b71650
namespace ns_atexit_fStarsRotateYAxis {
// src: PC_PDB_2019 0x1429dba00: fStarsRotateYAxis. One definition, two functions: its dynamic initializer 0x1429dba00 and its atexit
// destructor 0x142b71650.
SettingT<GameSettingCollection> fStarsRotateYAxis("fStarsRotateYAxis", 0.0f);
}   // namespace ns_atexit_fStarsRotateYAxis

// @f4 0x142b71690
// src: PC_PDB_2019 0x1429dba70: fStarsRotateZAxis. One definition, two functions: its dynamic initializer 0x1429dba70 and its atexit
// destructor 0x142b71690.
SettingT<GameSettingCollection> fStarsRotateZAxis("fStarsRotateZAxis", 1.0f);
