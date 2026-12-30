#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPathingLocation.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <float.h>
#include <stdlib.h>
#include "shared/CombatBlackboardKey.h"
#include "types/CombatBehaviorTreeNode.h"

// src: PC_PDB_2019 0x140768570
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* actor);
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing; // src: PC_PDB_2019, Pathing singleton
extern const float real_7f7fffff; // src: reasoned, elapsed time for a cleared stamp
extern float AITimer_fTimer; // src: reasoned, current AI time
extern SettingT<GameSettingCollection> fCombatQuestActorOffNavmeshTimeThreshold; // src: PC_PDB_2019

void BSPathingLocation_dtor(BSPathingLocation* location);
bool BSPathingLocation_HasNavMeshData(const BSPathingLocation* location);
bool Actor_IsOnWaterTriangle(const Actor* actor);
bool Actor_IsOnInvalidTriangle(const Actor* actor);
bool Actor_FightsInWater(const Actor* actor);
bool Actor_GoesOverWater(const Actor* actor);
bool TESObjectREFR_GetQuestObject(const TESObjectREFR* reference);

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, uint64_t data, unsigned int seed) throw(); // Q14: CRC generation cannot throw.
}

// src: reasoned, acquire and release the read side of the lock
template<class LockType>
struct BSAutoReadLockPolicy
{
    static void Lock(LockType& lock) { lock.LockForRead(); }
    static void Unlock(LockType& lock) { lock.UnlockRead(); }
};

extern CombatBlackboardKey<AITimeStamp> CombatOffNavmeshTimeStampKey; // src: reasoned, time of leaving the navmesh

// src: PC_PDB_2019 class name, fields inferred from the key lookup
class CombatBlackboard
{
public:
    template<class T> void Set(const CombatBlackboardKey<T>& key, const T& value);
    template<class T> void Remove(const CombatBlackboardKey<T>& key);

    struct Entry
    {
        const void* key;
        unsigned int valueOffset;
        const Entry* next;
    };

    const Entry* Find(const void* key) const throw()
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        const Entry* result = nullptr;
        if (entries)
        {
            const Entry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return result;
    }

    struct FindResult
    {
        const Entry* entry;
        bool found;
    };

    FindResult FindEntry(const void* key) const throw()
    {
        const Entry* entry = Find(key);
        FindResult result = { entry, entry != nullptr };
        return result;
    }

    const AITimeStamp& FindTimeStamp(const CombatBlackboardKey<AITimeStamp>& key, AITimeStamp& fallback) const throw()
    {
        const FindResult result = FindEntry(&key);
        if (result.found && !(result.entry->valueOffset & 0xf0000000u))
            return *reinterpret_cast<const AITimeStamp*>(data + result.entry->valueOffset);

        fallback.fTimeStamp = -FLT_MAX;
        return fallback;
    }

    uint64_t unknown000;
    unsigned int unknown008;
    unsigned int capacity;
    uint64_t unknown010;
    const Entry* endOfChain;
    uint64_t unknown020;
    Entry* entries;
    unsigned char* data;
    uint64_t unknown038;
    mutable BSReadWriteLock lock;
};

// src: reasoned, combat state time used for the quest actor grace period
struct CombatState
{
    uint64_t UnreachableTargetArray_pBuffer;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t pCombatController;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    AITimeStamp locationGraceTime;
};

// src: PC_PDB_2019 class name, fields inferred from the blackboard and state accesses
class CombatController
{
public:
    void RecordOffNavmeshTime(const CombatBlackboardKey<AITimeStamp>& key)
    {
        AITimeStamp now = { AITimer_fTimer };
        blackboard->Set(key, now);
    }

    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t Map_pTerminator;
    uint64_t unknown020;
    uint64_t Map_pTable;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t pCombatGroup;
    CombatState* state;
    uint64_t pCombatInventory;
    CombatBlackboard* blackboard;
};

// src: reasoned, the entries use inline storage when the capacity flag is set
template<class T>
struct BehaviorSmallArrayStorage
{
    T* Data()
    {
        if (capacity & 0x80000000u)
            return inlineEntry;
        return heapEntries;
    }

    unsigned int capacity;
    union
    {
        T inlineEntry[1];
        T* heapEntries;
    };
};


// src: reasoned, behavior stack entry containing the active tree nodes
struct CombatBehaviorStackEntry
{
    uint64_t unknown000;
    uint64_t unknown008;
    BehaviorSmallArrayStorage<CombatBehaviorTreeNode*> nodes;
};

// src: PC_PDB_2019 class name, stack fields inferred from the current-node lookup
class CombatBehaviorThread
{
public:
    uint64_t Stack_pBuffer;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t unknown0e8;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t ContextPtr_pThread;
    uint64_t unknown130;
    uint64_t pCurrentNode;
    uint64_t pPreviousNode;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t pController;
    uint64_t pParentThread;
    BehaviorSmallArrayStorage<CombatBehaviorStackEntry*> stack;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    unsigned int stackSize;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread; // src: reasoned, current behavior thread
extern BSFixedString findValidLocationLinkName; // src: PC_PDB_2019, findValidLocationLinkName
extern unsigned int S3_CombatBehaviorMovementTree; // src: reasoned, link name initialization guard
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_HasInvalidLocation_findValidLocationLinkName(); // src: reasoned, link name exit destructor

// src: PC_PDB_2019 0x141184830
bool HasInvalidLocation(Actor* apActor)
{
    bool invalid = false;
    BSPathingLocation actorPathingLocation = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apActor);

    AITimeStamp lastOnNavmesh;
    {
        CombatBlackboard* blackboard = apActor->pCombatController->blackboard;
        BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> readLock(blackboard->lock);
        lastOnNavmesh = AITimeStamp();
        lastOnNavmesh = blackboard->FindTimeStamp(CombatOffNavmeshTimeStampKey, lastOnNavmesh);
    }

    const float offNavmeshTime = AITimer_fTimer - lastOnNavmesh.fTimeStamp;
    if (offNavmeshTime >= real_7f7fffff && !BSPathingLocation_HasNavMeshData(&actorPathingLocation))
    {
        apActor->pCombatController->RecordOffNavmeshTime(CombatOffNavmeshTimeStampKey);
    }
    else if (offNavmeshTime < real_7f7fffff && BSPathingLocation_HasNavMeshData(&actorPathingLocation))
    {
        apActor->pCombatController->blackboard->Remove(CombatOffNavmeshTimeStampKey);
    }

    CombatBehaviorTreeNode* node = nullptr;
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    if (thread->stackSize)
        node = thread->stack.Data()[0]->nodes.Data()[0];

    // Q14: Explicit construction and exit registration for the local link name.
    if (!(S3_CombatBehaviorMovementTree & 1u))
    {
        S3_CombatBehaviorMovementTree |= 1u;
        BSFixedString_ctor_char(&findValidLocationLinkName, "Find Valid Location Link");
        atexit(atexit_HasInvalidLocation_findValidLocationLinkName);
    }

    if (node && node->GetName().pData == findValidLocationLinkName.pData)
    {
        invalid = true;
    }
    else if (Actor_IsOnWaterTriangle(apActor) && !Actor_FightsInWater(apActor) && !Actor_GoesOverWater(apActor))
    {
        invalid = true;
    }
    else if (Actor_IsOnInvalidTriangle(apActor))
    {
        invalid = true;
    }
    else if (!(offNavmeshTime >= real_7f7fffff)
             && offNavmeshTime > fCombatQuestActorOffNavmeshTimeThreshold.Float()
             && TESObjectREFR_GetQuestObject(apActor))
    {
        const AITimeStamp graceTime = apActor->pCombatController->state->locationGraceTime;
        if (AITimer_fTimer - graceTime.fTimeStamp > fCombatQuestActorOffNavmeshTimeThreshold.Float())
            invalid = true;
    }

    BSPathingLocation_dtor(&actorPathingLocation);
    return invalid;
}
