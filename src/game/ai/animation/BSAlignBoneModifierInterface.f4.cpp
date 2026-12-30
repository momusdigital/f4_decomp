// Functions of game/ai/animation/BSAlignBoneModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140833c90  game/ai/animation/BSAlignBoneModifierInterface.cpp:56
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void* data;
};

extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint8_t BSConnectPoint_Parents_TagS;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct UnkEntry
{
    void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
    }

    long refCount;
    uint32_t unk04;
    BSFixedString name08;
    BSFixedString name10;
};

class UnkEntryPtr
{
public:
    ~UnkEntryPtr()
    {
        UnkEntry* entry = ptr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }

    UnkEntryPtr& operator=(UnkEntryPtr&& other)
    {
        if (ptr != other.ptr)
        {
            UnkEntry* old = ptr;
            ptr = other.ptr;
            other.ptr = old;
        }
        return *this;
    }

    UnkEntry* ptr;
};

class UnkTable
{
public:
    UnkEntryPtr BSConnectPoint_Parents_FindMatch_BSFixedString(const BSFixedString& name, uint64_t arg);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t count;
};

struct UnkHolder
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    void** entries;
    uint32_t unk130;
    uint16_t entryCount;
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual UnkHolder* Unk04();
};

NiObject* BSUtilities_GetObjectByName(void* root, void* key, bool flag, bool flag2);
UnkTable* NiObjectNET_GetExtraData(void* object, void* key);

void GetWeaponGripConnectParent(void* apWeaponBone, void* arWeapGripNameC, const char* apTargetBoneNameC, void** arpGripObject, UnkEntryPtr* arpConnectParentC)
{
    NiObject* object = BSUtilities_GetObjectByName(apWeaponBone, arWeapGripNameC, true, true);
    UnkHolder* holder;
    *arpGripObject = object && (holder = object->Unk04()) != 0 && holder->entryCount != 0 ? holder->entries[0] : 0;
    if (*arpGripObject)
    {
        UnkTable* table = NiObjectNET_GetExtraData(*arpGripObject, &BSConnectPoint_Parents_TagS);
        if (table && table->count != 0)
            *arpConnectParentC = table->BSConnectPoint_Parents_FindMatch_BSFixedString(BSFixedString(apTargetBoneNameC), 0);
    }
}
