// Functions of bsscript/BSScriptInternalVDescTable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include <memory>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "enums/BSCRC32.h"

// @f4 0x142793f90  bsscript/BSScriptInternalVDescTable.cpp:38
void** BSScript_Internal_VDescTable_ctor_BSScriptInternalVDescTable(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}

// @f4 0x1427940a0  bsscript/BSScriptInternalVDescTable.cpp:54
namespace ns_BSScript_Internal_VDescTable_dtor {
void BSScript_Internal_VDescTable_RemoveTable();

void BSScript_Internal_VDescTable_dtor(void)
{
    BSScript_Internal_VDescTable_RemoveTable();
    return;
}
}   // namespace ns_BSScript_Internal_VDescTable_dtor

// @f4 0x1427940b0  bsscript/BSScriptInternalVDescTable.cpp:69
namespace ns_BSScript_Internal_VDescTable_Adopt {
uint64_t BSScript_Internal_VDescTable_RemoveTable();

uint32_t BSScript_Internal_VDescTable_Adopt(uint64_t self, uint64_t arDescTable)
{
    BSScript_Internal_VDescTable_RemoveTable();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arDescTable);
    *reinterpret_cast<uint64_t*>(self) = value2;
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(arDescTable + 0x8);
    *reinterpret_cast<uint16_t*>(self + 0x8) = static_cast<uint16_t>(static_cast<uint32_t>(value4));
    const uint16_t value6 = *reinterpret_cast<const uint16_t*>(arDescTable + 0xa);
    *reinterpret_cast<uint16_t*>(self + 0xa) = static_cast<uint16_t>(static_cast<uint32_t>(value6));
    *reinterpret_cast<uint64_t*>(arDescTable) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arDescTable + 0x8) = 0;
    return 0;
}
}   // namespace ns_BSScript_Internal_VDescTable_Adopt

// @f4 0x142794100  bsscript/BSScriptInternalVDescTable.cpp:59
namespace ns_BSScript_Internal_VDescTable_RemoveTable {
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* memory, bool zero);

class BSFixedString
{
public:
    ~BSFixedString();
    const char* pData;
};

namespace BSScript {

struct TypeInfo
{
    uint64_t rawType;
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

namespace Internal {

class VDescTable
{
public:
    void RemoveTable();

    BSTTuple<BSFixedString, TypeInfo>* pEntries;    // 0x00
    unsigned short usParamCount;                    // 0x08
    unsigned short usTotalEntries;                  // 0x0a
};

// src: PC_PDB_2019 0x142794100
void VDescTable::RemoveTable()
{
    if (pEntries)
    {
        char* block = (char*)pEntries - 8;
        int count = *(int*)block;
        BSTTuple<BSFixedString, TypeInfo>* slot = pEntries + count;
        while (--count >= 0)
        {
            --slot;
            slot->first.~BSFixedString();
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
        pEntries = 0;
    }
}

}}
}   // namespace ns_BSScript_Internal_VDescTable_RemoveTable

// @f4 0x142794390  bsscript/BSScriptInternalVDescTable.cpp:147

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
void* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

// Frees the held block into the current heap (MemoryManager_GetThreadScrapHeap) of the engine heap manager.
void BSScript_Internal_StackIndexMap_dtor(void** holder)
{
    if (*holder) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), *holder);
    }
}

// @f4 0x1427943f0  bsscript/BSScriptInternalVDescTable.cpp:163
namespace ns_BSScript_Internal_StackIndexMap_GetIndex {
namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* QString() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
    enum ForceCaseMode
    {
        FORCE_CASE_LOWER = 2
    };

    unsigned int GenerateCRC(unsigned int& aruiCRC, const char* __restrict apString, ForceCaseMode aeForceCase, unsigned int auiInitialValue);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;

    BSTTuple() : First(), Second() {}
};

namespace BSScript
{
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() { MakeNone(); }

        void MakeNone()
        {
            uData.pComplexType = 0;
            uData.eType = kNone;
        }

        union
        {
            void* pComplexType;
            RawType eType;
        } uData;
    };

}

// Stand-ins for the function-local `static const BSTTuple<BSFixedString, TypeInfo> kEmpty;` in VDescTable::GetName
// (BSScript_Internal_VDescTable_QEmpty_instance), its init guard (0x14671e6f8) and its atexit destructor stub (0x142c074e0): the shared symbol map
// has no names for them.
extern BSTTuple<BSFixedString, BSScript::TypeInfo> BSScript_Internal_VDescTable_QEmpty_instance;
extern unsigned int BSScript_Internal_VDescTable_QEmpty_local_static_guard;
extern "C" void atexit_BSScript_Internal_VDescTable_QEmpty_instance();

namespace BSScript
{

    namespace Internal
    {
        class VDescTable
        {
        public:
            const BSFixedString& GetName(unsigned int auiIndex) const
            {
                if (auiIndex < usTotalEntries)
                    return pEntries[auiIndex].First;
                else
                {
                    if (!(BSScript_Internal_VDescTable_QEmpty_local_static_guard & 1))
                    {
                        BSScript_Internal_VDescTable_QEmpty_local_static_guard |= 1;
                        ::new (&BSScript_Internal_VDescTable_QEmpty_instance) BSTTuple<BSFixedString, TypeInfo>;
                        atexit(atexit_BSScript_Internal_VDescTable_QEmpty_instance);
                    }
                    return BSScript_Internal_VDescTable_QEmpty_instance.First;
                }
            }

            BSTTuple<BSFixedString, TypeInfo>* pEntries;
            unsigned short usParamCount;
            unsigned short usTotalEntries;
        };

        class StackIndexMap
        {
        public:
            struct Slot
            {
                unsigned int uiIndex;
            };

            static const unsigned int uiEmptySlot = 0x1ffff;

            bool GetIndex(const VDescTable& arDescTable, const BSFixedString& arKey, unsigned int& aruiIndex) const;

            Slot* pkSlots;
            unsigned int uiSize;
        };

        // Builds on an earlier contributor's best_1 (2026-12-04, r12/r13 swap): a bool result variable fixes the registers.
        // src: PC_PDB_2019 0x1427943f0
        bool StackIndexMap::GetIndex(const VDescTable& arDescTable, const BSFixedString& arKey, unsigned int& aruiIndex) const
        {
            bool bResult = false;
            aruiIndex = 0;
            if (pkSlots)
            {
                unsigned int uiStart;
                unsigned int uiMask = uiSize - 1;
                unsigned int uiCRC;
                const char* pKey = arKey.QString();
                BSCRC32::GenerateCRC(uiCRC, pKey, BSCRC32::FORCE_CASE_LOWER, 0);
                uiStart = uiCRC & uiMask;
                uiCRC = uiStart;
                unsigned int uiSlotIdx = uiStart;
                unsigned int uiEntryIdx = pkSlots[uiStart].uiIndex;
                if (uiEntryIdx != uiEmptySlot)
                {
                    bool bFound;
                    do
                    {
                        bFound = (arDescTable.GetName(uiEntryIdx) == arKey);
                        if (bFound)
                        {
                            aruiIndex = uiEntryIdx;
                            break;
                        }
                        uiSlotIdx = (uiSlotIdx + 1) & uiMask;
                        uiEntryIdx = pkSlots[uiSlotIdx].uiIndex;
                    } while (uiEntryIdx != uiEmptySlot && uiSlotIdx != uiStart);
                    bResult = bFound;
                }
            }
            return bResult;
        }
    }
}
}   // namespace ns_BSScript_Internal_StackIndexMap_GetIndex

// @f4 0x142794560
namespace ns_BSTTuple_BSFixedString_BSScript_TypeInfo_vector_deleting_dtor {
struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern int32_t MemoryManager_Instance_uiinitFence;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// src: reasoned - vector deleting destructor of a 16-byte element type (count stored 8 bytes before the array).
struct PooledElement
{
	~PooledElement() { BSFixedString_dtor(); }

	void BSFixedString_dtor() throw();  // destructor body
	void* BSTTuple_BSFixedString_BSScript_TypeInfo_vector_deleting_dtor(uint32_t a_flags);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

void* PooledElement::BSTTuple_BSFixedString_BSScript_TypeInfo_vector_deleting_dtor(uint32_t a_flags)
{
	if (a_flags & 2) {
		int32_t* header = reinterpret_cast<int32_t*>(this) - 2;
		int32_t count = *header;
		PooledElement* element = this + count;
		while (--count >= 0)
			(--element)->~PooledElement();
		if (a_flags & 1)
			MemoryManager::GetSingleton().Deallocate(header, false);
		return header;
	}
	this->~PooledElement();
	if (a_flags & 1)
		MemoryManager::GetSingleton().Deallocate(this, false);
	return this;
}
}   // namespace ns_BSTTuple_BSFixedString_BSScript_TypeInfo_vector_deleting_dtor

// @f4 0x142794650
namespace ns_BSScript_Internal_StackIndexMap_Slot_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScript_Internal_StackIndexMap_Slot_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_Internal_StackIndexMap_Slot_scalar_deleting_dtor

// @f4 0x1427946e0  bsscript/BSScriptInternalVDescTable.cpp:98
void* BSFixedString_QString(void* name);
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* result, void* text, uint32_t mode, uint32_t seed);

// The hash of the name (BSCRC32_GenerateCRC_char_ForceCaseMode, mode 2) masked to the table size.
uint32_t BSScript_Internal_HashToSlot(void* name, uint32_t mask)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, BSFixedString_QString(name), BSCRC32::FORCE_CASE_UPPER, 0);
    return hash & mask;
}

// @f4 0x142b492e0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalVDescTable {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptInternalVDescTable;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalVDescTable();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalVDescTable()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptInternalVDescTable, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalVDescTable);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalVDescTable

// @f4 0x142b49310  bsscript/bsscriptconstants.h:42
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BSScriptInternalVDescTable[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalVDescTable();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalVDescTable()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptInternalVDescTable, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalVDescTable);
}

// @f4 0x142b49340  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptInternalVDescTable {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptInternalVDescTable;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalVDescTable();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptInternalVDescTable()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptInternalVDescTable, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalVDescTable);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptInternalVDescTable

// @f4 0x142b49370  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptInternalVDescTable {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptInternalVDescTable;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalVDescTable();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptInternalVDescTable()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptInternalVDescTable, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalVDescTable);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptInternalVDescTable

// @f4 0x142b493a0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalVDescTable {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptInternalVDescTable[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalVDescTable();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalVDescTable()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptInternalVDescTable, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalVDescTable);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalVDescTable

// @f4 0x142c07c30
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptInternalVDescTable;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalVDescTable() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptInternalVDescTable); }

// @f4 0x142c07c40
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalVDescTable {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptInternalVDescTable;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalVDescTable() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptInternalVDescTable); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalVDescTable

// @f4 0x142c07c50
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalVDescTable {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptInternalVDescTable;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalVDescTable() { BSFixedString_dtor(&sSelfVarNameC_BSScriptInternalVDescTable); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalVDescTable

// @f4 0x142c07c60
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalVDescTable {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptInternalVDescTable;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalVDescTable() { BSFixedString_dtor(&sStateVarNameC_BSScriptInternalVDescTable); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalVDescTable

// @f4 0x142c07c70
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptInternalVDescTable;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalVDescTable() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptInternalVDescTable); }
