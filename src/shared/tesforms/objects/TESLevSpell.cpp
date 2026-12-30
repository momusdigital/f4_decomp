// Functions of shared/tesforms/objects/TESLevSpell in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BaseFormComponent.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/IFormFactory.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ValueChainNode.h"
#include "types/ContainerItemExtra.h"
#include "types/LEVELED_OBJECT.h"
#include "types/TESLeveledList.h"

// @f4 0x14031e180  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESLevSpell_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLevSpell_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESLevSpell_lambda_3917b636_operator_call

// @f4 0x14031e1d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLevSpell_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLevSpell_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESLevSpell_lambda_4b841932_operator_call

// @f4 0x14031e250  shared/tesforms/objects/TESLevSpell.cpp:36
namespace ns_TESLevSpell_ctor {
extern "C" void TESBoundObject_ctor(void* self);
extern "C" void TESLeveledList_ctor(void* self);
extern "C" void TESForm_SetInitialized(void* self, bool flag);
extern "C" void* TESLevSpell_vftable_TESBoundObject;
extern "C" void* TESLevSpell_vftable_TESLeveledList;

struct TESLevSpell {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t cFormType;
    uint8_t unk1b[0x4d];
    void* vtable68;
};

extern "C" TESLevSpell* TESLevSpell_ctor(TESLevSpell* self)
{
    TESBoundObject_ctor(self);
    TESLeveledList_ctor(&self->vtable68);
    self->vtable = &TESLevSpell_vftable_TESBoundObject;
    self->vtable68 = &TESLevSpell_vftable_TESLeveledList;
    self->cFormType = 0x55;
    TESForm_SetInitialized(self, true);
    return self;
}
}   // namespace ns_TESLevSpell_ctor

// @f4 0x14031e2b0  shared/tesforms/objects/TESLevSpell.cpp:46
namespace ns_TESLevSpell_dtor {
struct TESLevSpell
{
	void** pVtable;
	char pad08[0x60];
	void** pVtable68;
};
extern void* TESLevSpell_vftable_TESBoundObject[];
extern void* TESLevSpell_vftable_TESLeveledList[];
void TESForm_ClearData(TESLevSpell* apThis);
void TESLeveledList_dtor(void* apThis);
void TESBoundObject_dtor(TESLevSpell* apThis);

void TESLevSpell_dtor(TESLevSpell* apThis)
{
	apThis->pVtable = TESLevSpell_vftable_TESBoundObject;
	apThis->pVtable68 = TESLevSpell_vftable_TESLeveledList;
	TESForm_ClearData(apThis);
	TESLeveledList_dtor(&apThis->pVtable68);
	TESBoundObject_dtor(apThis);
}
}   // namespace ns_TESLevSpell_dtor

// @f4 0x14031e770  shared/tesforms/objects/TESLevSpell.cpp:172
namespace ns_TESLevSpell_GetLeveledSpell {
class SpellItem : public TESForm {
public:
	virtual ~SpellItem();
};

class TESLevSpell;

// src: PC_PDB_2019 0x14031e770
class TESLevSpell {
public:
	SpellItem* GetLeveledSpell(int aeSchool, short asLevel);
};

void TESLevSpell_CalculateCurrentForm(TESLevSpell* self, int aeSchool, short asLevel, TESForm** presultForm, short* pLevel, bool abFlag);

SpellItem* TESLevSpell::GetLeveledSpell(int aeSchool, short asLevel)
{
	TESForm* presultForm = nullptr;
	short scount;
	TESLevSpell_CalculateCurrentForm(this, aeSchool, asLevel, &presultForm, &scount, true);
	if (presultForm)
		return dynamic_cast<SpellItem*>(presultForm);
	return nullptr;
}
}   // namespace ns_TESLevSpell_GetLeveledSpell

// @f4 0x14031e7d0  shared/tesforms/objects/TESLevSpell.cpp:193
namespace ns_TESLevSpell_GetLeveledSpells_MagicSystem {
// src: PC_PDB_2019 0x14031e7d0

class SpellItem : public TESForm
{
public:
    virtual ~SpellItem();
};

class TESGlobal;



class TESBoundObject : public TESForm
{
public:
    virtual ~TESBoundObject();
    char padBoundObject[0x48];
};

namespace MagicSystem
{
    enum School
    {
        kSchoolNone = 0
    };
}

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Allocate(void* aPool, unsigned int aSize, unsigned int aAlign, bool aClear);
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);

class TESLevSpell : public TESBoundObject, public TESLeveledList
{
public:
    virtual ~TESLevSpell();
    BSSimpleList<SpellItem*>* GetLeveledSpells(MagicSystem::School aeSchool, short asLevel);

private:
    void CalculateCurrentForm(MagicSystem::School aeSchool, unsigned short asLevel, TESForm*& arOutForm, unsigned short& arLevel, bool abUseAll);
};

BSSimpleList<SpellItem*>* TESLevSpell::GetLeveledSpells(MagicSystem::School aeSchool, short asLevel)
{
    BSSimpleList<SpellItem*>* pResult = nullptr;

    if (GetUseAll())
    {
        LEVELED_OBJECT* pLeveledList = pLeveledListA;
        if (pLeveledList != nullptr)
        {
            for (unsigned char ucIndex = 0; ucIndex < ucBaseListCount; ++ucIndex)
            {
                    LEVELED_OBJECT* pEntry = &pLeveledList[ucIndex];
                    SpellItem* pSpell = nullptr;
                    TESLevSpell* pSubList;
                    TESForm* pCurrentForm;
                    unsigned short usLevel;

                    if (pResult == nullptr)
                    {
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        void* pMemory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x10, 0, false);
                        if (pMemory != nullptr)
                        {
                            pResult = (BSSimpleList<SpellItem*>*)pMemory;
                            pResult->m_item = nullptr;
                            pResult->m_pkNext = nullptr;
                        }
                        else
                        {
                            pResult = nullptr;
                        }
                    }

                    pSpell = dynamic_cast<SpellItem*>(pEntry->pForm);
                    if (pSpell != nullptr)
                    {
                        if (pResult->m_item != nullptr)
                        {
                            if (MemoryManager_Instance_uiinitFence != 2)
                                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                            void* pMemory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x10, 0, false);
                            BSSimpleList<SpellItem*>* pNewNode;
                            if (pMemory != nullptr)
                            {
                                pNewNode = (BSSimpleList<SpellItem*>*)pMemory;
                                pNewNode->m_item = pResult->m_item;
                                pNewNode->m_pkNext = nullptr;
                            }
                            else
                            {
                                pNewNode = nullptr;
                            }
                            pNewNode->m_pkNext = pResult->m_pkNext;
                            pResult->m_pkNext = pNewNode;
                            pResult->m_item = pSpell;
                        }
                        else
                        {
                            pResult->m_item = pSpell;
                        }
                    }
                    else
                    {
                        pSubList = dynamic_cast<TESLevSpell*>(pEntry->pForm);
                        if (pSubList != nullptr)
                        {
                            pCurrentForm = nullptr;
                            pSubList->CalculateCurrentForm(aeSchool, (unsigned short)asLevel, pCurrentForm, usLevel, true);
                            if (pCurrentForm != nullptr)
                            {
                                pSpell = dynamic_cast<SpellItem*>(pCurrentForm);
                                if (pSpell != nullptr)
                                {
                                    if (pResult->m_item != nullptr)
                                    {
                                        if (MemoryManager_Instance_uiinitFence != 2)
                                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                                        void* pMemory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x10, 0, false);
                                        BSSimpleList<SpellItem*>* pNewNode;
                                        if (pMemory != nullptr)
                                        {
                                            pNewNode = (BSSimpleList<SpellItem*>*)pMemory;
                                            pNewNode->m_item = pResult->m_item;
                                            pNewNode->m_pkNext = nullptr;
                                        }
                                        else
                                        {
                                            pNewNode = nullptr;
                                        }
                                        pNewNode->m_pkNext = pResult->m_pkNext;
                                        pResult->m_pkNext = pNewNode;
                                        pResult->m_item = pSpell;
                                    }
                                    else
                                    {
                                        pResult->m_item = pSpell;
                                    }
                                }
                            }
                        }
                    }

            }
        }
    }
    else
    {
        TESForm* pCurrentForm = nullptr;
        unsigned short usLevel;
        CalculateCurrentForm(aeSchool, (unsigned short)asLevel, pCurrentForm, usLevel, true);

        if (pCurrentForm != nullptr)
        {
            SpellItem* pSpell = dynamic_cast<SpellItem*>(pCurrentForm);
            if (pSpell != nullptr)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void* pMemory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x10, 0, false);
                if (pMemory != nullptr)
                {
                    pResult = (BSSimpleList<SpellItem*>*)pMemory;
                    pResult->m_item = nullptr;
                    pResult->m_pkNext = nullptr;
                }
                else
                {
                    pResult = nullptr;
                }

                if (pResult->m_item != nullptr)
                {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    void* pMemory2 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x10, 0, false);
                    BSSimpleList<SpellItem*>* pNewNode = (BSSimpleList<SpellItem*>*)pMemory2;
                    if (pNewNode != nullptr)
                    {
                        pNewNode->m_item = pResult->m_item;
                        pNewNode->m_pkNext = nullptr;
                    }
                    pNewNode->m_pkNext = pResult->m_pkNext;
                    pResult->m_pkNext = pNewNode;
                    pResult->m_item = pSpell;
                }
                else
                {
                    pResult->m_item = pSpell;
                }
            }
        }
    }

    return pResult;
}
}   // namespace ns_TESLevSpell_GetLeveledSpells_MagicSystem

// @f4 0x14031eb20  shared/tesforms/objects/TESLevSpell.cpp:264
namespace ns_TESLevSpell_GetLeveledSpells_Actor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
__int64 TESLevSpell_GetLeveledSpells_MagicSystem(__int64, int, int);
void BSSimpleList_SpellItem_dtor(__int64);
__int64 MemoryManager_Allocate(__int64, int, int, int);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

__int64 TESLevSpell_GetLeveledSpells_Actor(__int64 self)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    unsigned int v1012;
    unsigned int v1013;
    unsigned int v1014;
    __int64 v1015;
    __int64 v1020;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1033;
    unsigned int v1047;
    __int64 v1048;
    unsigned int v1049;
    unsigned int v1050;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    unsigned int v1079;
    __int64 v1080;
    unsigned int v1081;
    unsigned int v1082;
    __int64 allocate;
    __int64 v1096;
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    __int64 v1100;
    __int64 v1101;
    __int64 v1115;
    __int64 v1116;
    __int64 v1130;
    unsigned int v1131;
    __int64 v1132;
    __int64 v1146;
    __int64 v1160;
    __int64 v1161;
    __int64 v1175;
    unsigned int v1176;
    __int64 v1177;
    __int64 v1194;
    v1009 = (unsigned int)((unsigned int)0);
    v1010 = (__int64)((__int64)(self));
    v1011 = (unsigned int)((unsigned int)(v1009));
    v1012 = (unsigned int)((unsigned int)(v1009));
    do {
        v1013 = (unsigned int)((unsigned int)0);
        v1014 = (unsigned int)(v1012);
        v1015 = (__int64)(v1010);
        v1020 = (__int64)TESLevSpell_GetLeveledSpells_MagicSystem((__int64)(v1015), (int)((int)(v1014)), (int)((int)(v1013)));
        v1029 = (__int64)(v1020);
        v1030 = (__int64)(v1020);
        if (v1020 != (__int64)0) {
            do {
                v1031 = (__int64)(*(__int64*)((char*)(v1029)));
                if (v1031 != (__int64)0) {
                    bool notFound;
                    if (v1011 == (__int64)0) {
                        if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                            v1032 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                            v1033 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                            MemoryManager_UpdateInitState((__int64)(v1033), (__int64)(v1032));
                        }
                        v1047 = (unsigned int)((unsigned int)0);
                        v1048 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                        v1049 = (unsigned int)((unsigned int)0);
                        v1050 = (unsigned int)(v1047 + (unsigned int)16);
                        v1020 = (__int64)MemoryManager_Allocate((__int64)(v1048), (int)((int)(v1050)), (int)((int)(v1049)), (int)((int)(v1047)));
                        v1011 = (__int64)(v1020);
                        if (v1020 != (__int64)0) {
                            *(__int64*)((char*)(v1020)) = (__int64)(v1009);
                            *(__int64*)((char*)(v1020) + 8) = (__int64)(v1009);
                        } else {
                            v1011 = (__int64)(v1009);
                        }
                        notFound = true;
                    } else {
                        v1063 = (__int64)(v1011);
                        LocalL:;
                        if ((__int64)*(__int64*)((char*)(v1063)) != v1031) {
                            v1063 = (__int64)(*(__int64*)((char*)(v1063) + 8));
                            if (v1063 != (__int64)0) goto LocalL;
                        }
                        notFound = (v1063 == (__int64)0);
                    }
                    if (!notFound) goto LCopy;
                    if ((__int64)*(__int64*)((char*)(v1011)) != v1009) {
                        if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                            v1064 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                            v1065 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                            MemoryManager_UpdateInitState((__int64)(v1065), (__int64)(v1064));
                        }
                        v1079 = (unsigned int)((unsigned int)0);
                        v1080 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                        v1081 = (unsigned int)((unsigned int)0);
                        v1082 = (unsigned int)(v1079 + (unsigned int)16);
                        allocate = (__int64)MemoryManager_Allocate((__int64)(v1080), (int)((int)(v1082)), (int)((int)(v1081)), (int)((int)(v1079)));
                        v1096 = (__int64)(allocate);
                        if (allocate != (__int64)0) {
                            v1097 = (__int64)(*(__int64*)((char*)(v1011)));
                            *(__int64*)((char*)(v1096) + 8) = (__int64)(v1009);
                            *(__int64*)((char*)(v1096)) = (__int64)(v1097);
                        } else {
                            v1096 = (__int64)(v1009);
                        }
                        v1020 = (__int64)(*(__int64*)((char*)(v1011) + 8));
                        *(__int64*)((char*)(v1096) + 8) = (__int64)(v1020);
                        *(__int64*)((char*)(v1011) + 8) = (__int64)(v1096);
                    }
                    *(__int64*)((char*)(v1011)) = (__int64)(v1031);
                }
                LCopy:;
                v1029 = (__int64)(*(__int64*)((char*)(v1029) + 8));
            } while (v1029 != (__int64)0);
            if ((__int64)*(__int64*)((char*)(v1030) + 8) != v1009) {
                do {
                    v1098 = (__int64)(*(__int64*)((char*)(v1030) + 8));
                    v1099 = (__int64)(*(__int64*)((char*)(v1098) + 8));
                    *(__int64*)((char*)(v1098) + 8) = (__int64)(v1009);
                    v1100 = (__int64)(*(__int64*)((char*)(v1030) + 8));
                    if (v1100 != (__int64)0) {
                        v1101 = (__int64)(v1100);
                        BSSimpleList_SpellItem_dtor((__int64)(v1101));
                        if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                            v1115 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                            v1116 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                            MemoryManager_UpdateInitState((__int64)(v1116), (__int64)(v1115));
                        }
                        v1130 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                        v1131 = (unsigned int)((unsigned int)0);
                        v1132 = (__int64)(v1100);
                        MemoryManager_Deallocate((__int64)(v1130), (__int64)(v1132), (int)((int)(v1131)));
                    }
                    *(__int64*)((char*)(v1030) + 8) = (__int64)(v1099);
                } while (v1099 != (__int64)0);
            }
            v1146 = (__int64)(v1030);
            *(__int64*)((char*)(v1030)) = (__int64)(v1009);
            BSSimpleList_SpellItem_dtor((__int64)(v1146));
            if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                v1160 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                v1161 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                MemoryManager_UpdateInitState((__int64)(v1161), (__int64)(v1160));
            }
            v1175 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            v1176 = (unsigned int)((unsigned int)0);
            v1177 = (__int64)(v1030);
            MemoryManager_Deallocate((__int64)(v1175), (__int64)(v1177), (int)((int)(v1176)));
        }
        v1012 = (unsigned int)(v1012 + (unsigned int)1);
    } while ((int)(v1012) < (int)5);
    v1194 = (__int64)(v1011);
    return (__int64)(v1194);
}
}   // namespace ns_TESLevSpell_GetLeveledSpells_Actor

// @f4 0x14031ed20  shared/tesforms/objects/TESLevSpell.cpp:241
namespace ns_TESLevSpell_GetCanContainFormsOfType {
// TESLevSpell virtual slot 11: recognized spell category check. // src: RTTI (owner in pack.json)

struct TESLevSpell {
    bool IsSpecialCategory(unsigned int value);
};

bool TESLevSpell::IsSpecialCategory(unsigned int aucType)
{
    return aucType == SPEL_ID || aucType == LVSP_ID;
}
}   // namespace ns_TESLevSpell_GetCanContainFormsOfType

// @f4 0x14031ed40  shared/tesforms/objects/TESLevSpell.cpp:307
void TESForm_SaveGame(void*, void*);
void TESLeveledList_SaveGame(void*, void*);

void TESLevSpell_SaveGame(void* apArg1, void* apArg2)
{
    TESForm_SaveGame(apArg1, apArg2);
    TESLeveledList_SaveGame((uint8_t*)apArg1 + 0x68, apArg2);
}

// @f4 0x14031ed80  shared/tesforms/objects/TESLevSpell.cpp:315
void TESForm_LoadGame(void*, void*);
void TESLeveledList_LoadGame(void*, void*);

void TESLevSpell_LoadGame(void* apArg1, void* apArg2)
{
    TESForm_LoadGame(apArg1, apArg2);
    TESLeveledList_LoadGame((uint8_t*)apArg1 + 0x68, apArg2);
}

// @f4 0x14031edc0  shared/tesforms/objects/TESLevSpell.cpp:323
void TESForm_Revert(void*, void*);
void TESLeveledList_Revert(void*, void*);

void TESLevSpell_Revert(void* apArg1, void* apArg2)
{
    TESForm_Revert(apArg1, apArg2);
    TESLeveledList_Revert((uint8_t*)apArg1 + 0x68, apArg2);
}

// @f4 0x14031ee00  shared/tesforms/objects/TESLevSpell.cpp:97
namespace ns_TESLevSpell_CalculateCurrentForm {
class ActorValueInfo;
class TESBoundObject : public TESForm {
  char objectState[0x68 - sizeof(TESForm)];
};
namespace MagicSystem {
enum School : int;
}
class MagicItem : public TESForm {
public:
  const ActorValueInfo *GetAssociatedSkill() const {
    struct Virtuals {
      void *formMethods[122];
      const ActorValueInfo *(*getAssociatedSkill)(const MagicItem *);
    };
    return (*reinterpret_cast<Virtuals *const *>(this))
        ->getAssociatedSkill(this);
  }
};
struct LEVELED_OBJECT {
  TESForm *form;
  struct ContainerItemExtra *itemExtra;
  unsigned short count, level;
  signed char chanceNone;
};
class TESLeveledList {
public:
  virtual ~TESLeveledList();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent(TESForm *);
  virtual void CopyComponent(BaseFormComponent *);
  virtual void CopyComponent(BaseFormComponent *, TESForm *);
  virtual unsigned char GetChanceNone();

public:
  bool GetCalcAllBelow();

protected:
  struct TESGlobal *chanceGlobal;
  void *keywordChances;
  LEVELED_OBJECT *entries;
  LEVELED_OBJECT **scriptAddedLists;
  unsigned char scriptListCount, entryCount, chanceNone, listFlags,
      maxUseAllCount;
};
class TESLevSpell : public TESBoundObject, public TESLeveledList {
  void CalculateCurrentForm(MagicSystem::School, unsigned short, TESForm *&,
                            unsigned short &, bool);
};
extern unsigned int BSRandom_UnsignedInt_uint(unsigned int aMax);
extern MagicSystem::School MagicSystem_MagicSkillToSchool(ActorValueInfo const *apSkill);

// src: PC_PDB_2019 0x14031ee00
void TESLevSpell::CalculateCurrentForm(MagicSystem::School aeSchool,
                                       unsigned short asLevel,
                                       TESForm *&apOutForm,
                                       unsigned short &asOutCount,
                                       bool abRecurse) {
  apOutForm = 0;
  asOutCount = 0;
  unsigned char chance = GetChanceNone();
  if (chance && static_cast<int>(BSRandom_UnsignedInt_uint(-1) % 100) < chance)
    return;
  unsigned first = -1;
  unsigned short level = 0;
  unsigned char choices = 1;
  LEVELED_OBJECT *objects = entries;
  for (unsigned i = 0; i < entryCount; ++i) {
    LEVELED_OBJECT &entry = objects[i];
    MagicItem *spell = dynamic_cast<MagicItem *>(entry.form);
    unsigned short entryLevel = entry.level;
    if (entryLevel > asLevel ||
        (spell && MagicSystem_MagicSkillToSchool(spell->GetAssociatedSkill()) != aeSchool))
      break;
    if (entryLevel > level && (!level || !GetCalcAllBelow())) {
      choices = 1;
      first = i;
      level = entryLevel;
    } else {
      ++choices;
    }
  }
  if (first > 255)
    return;
  LEVELED_OBJECT &choice = objects[first + BSRandom_UnsignedInt_uint(-1) % choices];
  TESForm *result = choice.form;
  unsigned short count = choice.count;
  TESLevSpell *nested = dynamic_cast<TESLevSpell *>(result);
  if (nested && abRecurse) {
    TESForm *psubform = 0;
    unsigned short ussubcount = 0;
    nested->CalculateCurrentForm(aeSchool, asLevel, psubform, ussubcount,
                                 abRecurse);
    result = psubform;
    count *= ussubcount;
  }
  apOutForm = result;
  asOutCount = count;
}
}   // namespace ns_TESLevSpell_CalculateCurrentForm

// @f4 0x14031f030  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESLevSpell_lambda_8a81a20c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLevSpell_lambda_8a81a20c_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESLevSpell_lambda_8a81a20c_operator_call

// @f4 0x14031f0b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESLevSpell_lambda_82da6c9b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLevSpell_lambda_82da6c9b_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESLevSpell_lambda_82da6c9b_operator_call

// @f4 0x14031f130  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESLevSpell_lambda_c7053dbf_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLevSpell_lambda_c7053dbf_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESLevSpell_lambda_c7053dbf_operator_call

// @f4 0x14031f1c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLevSpell_lambda_9af65224_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLevSpell_lambda_9af65224_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESLevSpell_lambda_9af65224_operator_call

// @f4 0x14031f210  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLevSpell_lambda_9af65224_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLevSpell_lambda_9af65224_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESLevSpell_lambda_9af65224_helper_func_cdecl

// @f4 0x14031f290  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLevSpell_lambda_30832dc7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESLevSpell_lambda_30832dc7_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESLevSpell_lambda_30832dc7_operator_call

// @f4 0x14031f2b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLevSpell_lambda_30832dc7_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESLevSpell_lambda_30832dc7_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESLevSpell_lambda_30832dc7_helper_func_cdecl

// @f4 0x14031f2e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLevSpell_lambda_480acfb0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLevSpell_lambda_480acfb0_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESLevSpell_lambda_480acfb0_operator_call

// @f4 0x14031f330  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLevSpell_lambda_480acfb0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLevSpell_lambda_480acfb0_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESLevSpell_lambda_480acfb0_helper_func_cdecl

// @f4 0x14031f3c0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESLevSpell_85_ctor {
class TESLevSpell;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESLevSpell, 85>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(85, this);
}
}   // namespace ns_ConcreteFormFactory_TESLevSpell_85_ctor

// @f4 0x14031f430  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_SpellItem_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_SpellItem_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_SpellItem_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_SpellItem_dtor

// @f4 0x14031f4d0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESLevSpell_85_dtor {
class TESLevSpell;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESLevSpell, 85>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(85);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESLevSpell_85_dtor

// @f4 0x14031f540
namespace ns_BSSimpleList_SpellItem_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSSimpleList_SpellItem_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSSimpleList_SpellItem_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSSimpleList_SpellItem_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSSimpleList_SpellItem_scalar_deleting_dtor

// @f4 0x14031f5a0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESLevSpell_85_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLevSpell;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESLevSpell, 85>* ConcreteFormFactory_TESLevSpell_85_scalar_deleting_dtor(ConcreteFormFactory<TESLevSpell, 85>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevSpell, 85>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESLevSpell_85_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031f610
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESLevSpell_85_27_2_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLevSpell;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESLevSpell, 85>* ConcreteObjectFormFactory_TESLevSpell_85_27_2_scalar_deleting_dtor(ConcreteFormFactory<TESLevSpell, 85>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevSpell, 85>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESLevSpell_85_27_2_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031f680
extern "C" void* TESLevSpell_vftable_TESBoundObject;
extern "C" void* TESLevSpell_vftable_TESLeveledList;
extern "C" void TESForm_ClearData(void* self);
extern "C" void TESLeveledList_dtor(void* self);
extern "C" void TESBoundObject_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void* TESLevSpell_scalar_deleting_dtor(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &TESLevSpell_vftable_TESBoundObject;
    *reinterpret_cast<void**>(p + 0x68) = &TESLevSpell_vftable_TESLeveledList;
    TESForm_ClearData(p);
    TESLeveledList_dtor(p + 0x68);
    TESBoundObject_dtor(p);
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    }
    return p;
}

// @f4 0x14031f710  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_SpellItem_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_SpellItem_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_SpellItem_AddHead

// @f4 0x14031f7b0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESLevSpell_85_Create {
void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void TESBoundObject_ctor(void* form) throw();
void TESLeveledList_ctor(void* member) throw();
void TESForm_SetInitialized(void* form, bool flag) throw();

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char TESLevSpell_vftable_TESLeveledList;

class __declspec(novtable) TESLevSpellBase {
public:
    TESLevSpellBase() throw()
    {
        TESBoundObject_ctor(this);
    }

    virtual void Slot0();

    char unknown8[0x12];
    uint8_t formType;
    char unknown1B[0x4d];
};

struct TESLevSpellList {
    TESLevSpellList() throw()
    {
        TESLeveledList_ctor(this);
    }

    const void* vtable;
    char unknown8[0x28];
};

class TESLevSpell : public TESLevSpellBase, public TESLevSpellList {
public:
    TESLevSpell() throw()
    {
        vtable = &TESLevSpell_vftable_TESLeveledList;
        formType = 0x55;
        TESForm_SetInitialized(this, true);
    }

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, 0);
    }

    virtual void Slot0();
};

// src: RTTI (TESLevSpell vtable)
// Creates a leveled spell form from the pool, or returns null when the allocation fails.
TESLevSpell* ConcreteFormFactory_TESLevSpell_85_Create()
{
    return new TESLevSpell;
}
}   // namespace ns_ConcreteFormFactory_TESLevSpell_85_Create

// @f4 0x14031f840  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESLevSpell_85_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLevSpell factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLevSpellFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x55);
}
}   // namespace ns_ConcreteFormFactory_TESLevSpell_85_GetFormID

// @f4 0x14031f850  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESLevSpell_85_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESLevSpell_85_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESLevSpell_85_GetFormName

// @f4 0x14031f860  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_SpellItem_GetItem(void* self) { return self; }

// @f4 0x14031f870  bscore/BSSimpleList.inl:86
namespace ns_BSSimpleList_SpellItem_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_SpellItem_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_SpellItem_GetNext

// @f4 0x14031f880  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESLevSpell_85_27_2_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESLevSpell factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESLevSpellFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace ns_ConcreteObjectFormFactory_TESLevSpell_85_27_2_GetObjectCategory

// @f4 0x14031f890  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESLevSpell_85_27_2_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESLevSpell_85_27_2_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESLevSpell_85_27_2_GetObjectName

// @f4 0x14031f8a0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESLevSpell_85_27_2_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESLevSpell factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESLevSpellFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x1b);
}
}   // namespace ns_ConcreteObjectFormFactory_TESLevSpell_85_27_2_GetObjectType

// @f4 0x14031f8b0  bscore/BSSimpleList.inl:52
namespace ns_BSSimpleList_SpellItem_IsInList {
struct ListNode
{
    uint64_t value;
    ListNode* next;
};

bool BSSimpleList_SpellItem_IsInList(ListNode* node, const uint64_t& item)
{
    while (node != NULL && node->value != item)
        node = node->next;
    return node != NULL;
}
}   // namespace ns_BSSimpleList_SpellItem_IsInList

// @f4 0x14031f8d0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_SpellItem_RemoveAll {

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_SpellItem_scalar_deleting_dtor(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_SpellItem_RemoveAll(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (apDeallocateFn != NULL)
            apDeallocateFn(list->head, apArg);
        else if (list->head != NULL)
            BSSimpleList_SpellItem_scalar_deleting_dtor(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace ns_BSSimpleList_SpellItem_RemoveAll

// @f4 0x1429c40d0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESLevSpell {
extern float DEG_1_TESLevSpell;
extern float real_41700000;
extern float DEG_15_TESLevSpell;

void init_DEG_15_TESLevSpell()
{
	DEG_15_TESLevSpell = real_41700000 * DEG_1_TESLevSpell;
}
}   // namespace ns_init_DEG_15_TESLevSpell

// @f4 0x1429c40f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESLevSpell {
extern float DEG_TO_RAD_TESLevSpell;
extern float DEG_1_TESLevSpell;

void init_DEG_1_TESLevSpell()
{
    DEG_1_TESLevSpell = DEG_TO_RAD_TESLevSpell;
}
}   // namespace ns_init_DEG_1_TESLevSpell

// @f4 0x1429c4110  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESLevSpell[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESLevSpell()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESLevSpell, 0);
}

// @f4 0x1429c4120  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESLevSpell {
extern float fHk2BSScaleSC_TESLevSpell;
extern float fBS2HkScaleSC_TESLevSpell;

float init_bhkConvert_fBS2HkScaleSC_TESLevSpell()
{
    fBS2HkScaleSC_TESLevSpell = 1.0f / fHk2BSScaleSC_TESLevSpell;
    return 1.0f / fHk2BSScaleSC_TESLevSpell;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESLevSpell

// @f4 0x1429c4140  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESLevSpell {
extern float DEG_15_TESLevSpell;
extern float fMaxAngleToConsiderForwardC_TESLevSpell;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESLevSpell()
{
    fMaxAngleToConsiderForwardC_TESLevSpell = DEG_15_TESLevSpell;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESLevSpell

// @f4 0x1429c4160  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESLevSpell {
extern float DEG_1_TESLevSpell;
extern float fSmallAngleS_TESLevSpell;

void init_Movement_Constants_fSmallAngleS_TESLevSpell()
{
    fSmallAngleS_TESLevSpell = DEG_1_TESLevSpell;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESLevSpell

// @f4 0x1429c4180  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESLevSpell {
extern float DEG_1_TESLevSpell;
extern float fSmallAngleSpeedS_TESLevSpell;

void init_Movement_Constants_fSmallAngleSpeedS_TESLevSpell()
{
    fSmallAngleSpeedS_TESLevSpell = DEG_1_TESLevSpell;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESLevSpell

// @f4 0x1429c41a0  shared/tesforms/objects/TESLevSpell.cpp:30
extern void* sLeveledSpellFactory;
extern void* ConcreteObjectFormFactory_TESLevSpell_85_27_2_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sLeveledSpellFactory();
int atexit_atonexit(void (*apFunc)());

void init_sLeveledSpellFactory()
{
	IFormFactory_RegisterFormFactory(0x55, &sLeveledSpellFactory);
	sLeveledSpellFactory = ConcreteObjectFormFactory_TESLevSpell_85_27_2_vftable;
	atexit_atonexit(atexit_sLeveledSpellFactory);
}

// @f4 0x1429c41d0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESLevSpell {
extern "C" float fBS2HkScaleSC_TESLevSpell;
extern "C" float vBS2HkScaleSC_TESLevSpell;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESLevSpell;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESLevSpell;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESLevSpell()
{
    float v = fBS2HkScaleSC_TESLevSpell;
    vBS2HkScaleSC_TESLevSpell = v;
    vBS2HkScaleSC_m128_f32_1_TESLevSpell = v;
    vBS2HkScaleSC_m128_f32_2_TESLevSpell = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESLevSpell

// @f4 0x1429c4200  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESLevSpell {
extern "C" float fHk2BSScaleSC_TESLevSpell;
extern "C" float vHk2BSScaleSC_TESLevSpell;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESLevSpell;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESLevSpell;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESLevSpell()
{
    float v = fHk2BSScaleSC_TESLevSpell;
    vHk2BSScaleSC_TESLevSpell = v;
    vHk2BSScaleSC_m128_f32_1_TESLevSpell = v;
    vHk2BSScaleSC_m128_f32_2_TESLevSpell = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESLevSpell

// @f4 0x142b64250
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
