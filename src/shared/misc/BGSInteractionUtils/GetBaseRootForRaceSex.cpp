#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "shared/SubgraphIdentifier.h"

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* name);
    ~BSFixedString();
    const char* QString() const;
    BSStringPool::Entry* pData;
};

bool operator!=(const BSFixedString& lhs, const char* rhs);

enum SEX
{
    kSexNone = -1,
    kSexMale = 0,
    kSexFemale = 1
};

struct BGSBehaviorGraphModel
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual const char* GetName() const;
};

struct TESRace
{
    uint8_t pad_0000[0x1d8];         // +0x0
    uint32_t flags;                 // +0x1d8
    uint8_t pad_01dc[0x2e8 - 0x1dc]; // +0x1dc
    BGSBehaviorGraphModel m0;       // +0x2e8
    uint8_t pad_02f0[0x318 - 0x2f0]; // +0x2f0
    BGSBehaviorGraphModel m1;       // +0x318
};


struct BGSBehaviorRootData
{
};

struct BSScrapRootArray : BSScrapArrayAllocator, BSTArrayBase
{
};

struct LocalAllocatorFunctor
{
    uint64_t vtable;
    void* array;
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable;

void BSTArrayBase_SetAllocSize(void*, void*, uint32_t, uint32_t, uint32_t) throw();
void SubgraphIdentifier_ctor_BSSubGraphDataTypes(void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void BGSBehaviorRootData_ctor_BSFixedString(BGSBehaviorRootData*, const BSFixedString&, const BSFixedString&, const SubgraphIdentifier&, bool) throw();
bool BSSubBehaviorUtils_CreateID(const char*, SubgraphIdentifier&);
bool TESNPC_GetRootBehaviorGraphName_TESRace(const TESRace&, SEX, BSFixedString&, bool);

bool GetBaseRootForRaceSex(const TESRace& arRace, SEX aeSex, BSScrapRootArray& arRootA)
{
    bool result = false;
    bool useFemale = ((arRace.flags >> 9) & 1) == 0;

    int count = (useFemale && aeSex == kSexNone) ? 2 : 1;
    uint32_t required = arRootA.size + count;
    uint32_t capacity = arRootA.capacity;
    if (required > capacity)
    {
        LocalAllocatorFunctor functor;
        functor.vtable = (uint64_t)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.array = &arRootA;
        BSTArrayBase_SetAllocSize(&arRootA.size, &functor, capacity, required, 0x20);
    }

    BSFixedString raceRootBehavior;
    SubgraphIdentifier identifier;
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(&identifier);

    if ((aeSex == kSexMale || aeSex == kSexNone) &&
        TESNPC_GetRootBehaviorGraphName_TESRace(arRace, kSexMale, raceRootBehavior, false) &&
        BSSubBehaviorUtils_CreateID(BSFixedString(arRace.m0.GetName()).QString(), identifier))
    {
        LocalAllocatorFunctor functor;
        functor.vtable = (uint64_t)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.array = &arRootA;
        int index = BSTArrayBase_AddUninitialized(&arRootA.size, &functor, (int)arRootA.capacity, 0x20);
        functor.vtable = (uint64_t)&BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != -1)
        {
            BGSBehaviorRootData* entry = (BGSBehaviorRootData*)((uint8_t*)arRootA.data + (uint64_t)(uint32_t)index * 0x20);
            if (entry != 0)
            {
                BGSBehaviorRootData_ctor_BSFixedString(entry, raceRootBehavior, raceRootBehavior, identifier, false);
            }
        }
        result = true;
    }

    if (useFemale && (aeSex == kSexNone || aeSex == kSexFemale) &&
        TESNPC_GetRootBehaviorGraphName_TESRace(arRace, kSexFemale, raceRootBehavior, false))
    {
        BSFixedString femaleBehaviorProject(arRace.m1.GetName());
        if (aeSex == kSexFemale || femaleBehaviorProject != arRace.m0.GetName())
        {
            if (BSSubBehaviorUtils_CreateID(femaleBehaviorProject.QString(), identifier))
            {
                LocalAllocatorFunctor functor;
                functor.vtable = (uint64_t)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.array = &arRootA;
                int index = BSTArrayBase_AddUninitialized(&arRootA.size, &functor, (int)arRootA.capacity, 0x20);
                functor.vtable = (uint64_t)&BSTArrayBase_IAllocatorFunctor_vftable;
                if (index != -1)
                {
                    BGSBehaviorRootData* entry = (BGSBehaviorRootData*)((uint8_t*)arRootA.data + (uint64_t)(uint32_t)index * 0x20);
                    if (entry != 0)
                    {
                        BGSBehaviorRootData_ctor_BSFixedString(entry, raceRootBehavior, raceRootBehavior, identifier, false);
                    }
                }
            }
        }
        result = true;
    }

    return result;
}
