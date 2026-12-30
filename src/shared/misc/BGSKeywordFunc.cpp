// Functions of shared/misc/BGSKeywordFunc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <atomic>
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/TableEntry.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "NiPointer.h"
#include "types/BGSKeyword.h"
#include "types/NiCollisionObject.h"
#include "types/NiExtraDataContainer.h"

// @f4 0x1401b14f0  shared/misc/BGSKeywordFunc.cpp:47
namespace ns_BGSKeywordFunc_RemapNode {
struct FixedNodeName
{
    const char* text;
};

struct NiAVObject;
typedef NiAVObject* (*FindNodeByName)(NiAVObject*, const FixedNodeName*);

struct NiAVObject
{
    const char* dispatch;

    NiAVObject* Find(const FixedNodeName* name)
    {
        return (*reinterpret_cast<const FindNodeByName*>(dispatch + 0x170))(this, name);
    }
};

struct KeywordFunctionParameters
{
    void* KeywordElementsA_pScrapHeap;
    FixedNodeName* KeywordElementsA_pBuffer;
    uint32_t KeywordElementsA_uiAllocSize;
    uint32_t nameStorage;
    uint32_t KeywordElementsA_iSize;
    uint32_t nodeFlags;
    void* rKeyword;
    NiAVObject* p3D;
};

struct NodeVisitor
{
    KeywordFunctionParameters* owner;
    NiAVObject** target;
};

extern uint32_t S2_BGSKeywordFunc;
extern FixedNodeName sDefaultRemapSource;
extern FixedNodeName sDefaultRemapTarget;

void BSFixedString_ctor_char(FixedNodeName* name, const char* text);
void atexit_BGSKeywordFunc_RemapNode_sDefaultRemapSource();
void atexit_BGSKeywordFunc_RemapNode_sDefaultRemapTarget();
int atexit_atonexit(void (*cleanup)());
void BSVisit_TraverseScenegraphAVObjectsPostOrder_lambda_dc1c99ae(NiAVObject* root, NodeVisitor* visitor);

void BGSKeywordFunc_RemapNode(KeywordFunctionParameters* nodes)
{
    const FixedNodeName* name = &sDefaultRemapSource;
    if (!(S2_BGSKeywordFunc & 1))
    {
        S2_BGSKeywordFunc |= 1;
        BSFixedString_ctor_char(&sDefaultRemapSource, "ProjectileNode");
        atexit_atonexit(atexit_BGSKeywordFunc_RemapNode_sDefaultRemapSource);
    }
    if (!(S2_BGSKeywordFunc & 2))
    {
        S2_BGSKeywordFunc |= 2;
        BSFixedString_ctor_char(&sDefaultRemapTarget, "P-ProjectileNode");
        atexit_atonexit(atexit_BGSKeywordFunc_RemapNode_sDefaultRemapTarget);
    }

    if (nodes->p3D)
    {
        if (nodes->KeywordElementsA_iSize > 1)
            name = &nodes->KeywordElementsA_pBuffer[1];
        NiAVObject* target = nodes->p3D->Find(name);
        if (target)
        {
            NodeVisitor scenegraphTraverse = { nodes, &target };
            BSVisit_TraverseScenegraphAVObjectsPostOrder_lambda_dc1c99ae(nodes->p3D, &scenegraphTraverse);
        }
    }
}
}   // namespace ns_BGSKeywordFunc_RemapNode

// @f4 0x1401b15e0  shared/misc/BGSKeywordFunc.cpp:69
namespace ns_BGSKeywordFunc_lambda_dc1c99ae_operator_call {
class BSFixedString
{
public:
    ~BSFixedString();

    const void* pData;
};

class NiAVObject;
class NiNode;

struct NiObjectVTable
{
    void* objectFunctions[4];
    NiNode* (*IsNode)(NiAVObject*);
    void* sceneFunctions[53];
    void (*AttachChild)(NiNode*, NiAVObject*, bool);
};

class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
    bool InsertExtraData(NiExtraData* extra);

    const NiObjectVTable* vtable;
    unsigned char objectData[0x20];
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* parent;
    unsigned char localRotation[0x30];
    NiPoint3 localTranslate;
};

class NiNode : public NiAVObject {};
namespace BSConnectPoint
{
    class Parent
    {
    public:
        NiNode* FindParent(NiNode* root, const char* suffix, NiNode* alternateRoot) const;

        long refCount;
        BSFixedString parentName;
        BSFixedString name;
        float rotation[4];
        NiPoint3 position;
    };

    class Parents : public NiExtraData {};

    class ChildOrigin : public NiExtraData
    {
    public:
        void SetOrigin(NiNode* origin, bool weak);
    };
}

class KeywordElements : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    const BSFixedString& operator[](uint32_t index) const
    {
        return static_cast<const BSFixedString*>(data)[index];
    }
};

struct KeywordFunctionParameters
{
    KeywordElements elements;
};

class lambda_dc1c99aed9882c89044fb1299498e518
{
public:
    int operator()(NiAVObject* apObject) const;

    const KeywordFunctionParameters* parameters;
    NiAVObject** sourceNode;
};

extern BSFixedString BSConnectPoint_Parents_TagS;
extern BSFixedString sDefaultRemapTarget;
extern const char str_empty[];

void BSConnectPoint_Parents_FindMatch_BSFixedString(const BSConnectPoint::Parents* parents, BSConnectPoint::Parent** result,
                   const BSFixedString& name, const char* suffix);
BSConnectPoint::ChildOrigin* BSConnectPoint_ChildOrigin_ctor(void* memory);

// src: PC_PDB_2019 0x1401b15e0
int lambda_dc1c99aed9882c89044fb1299498e518::operator()(NiAVObject* apObject) const
{
    if (apObject)
    {

        const BSConnectPoint::Parents* parents =
            static_cast<const BSConnectPoint::Parents*>(apObject->GetExtraData(BSConnectPoint_Parents_TagS));
        if (parents)
        {
            const BSFixedString& targetName =
                parameters->elements.size > 2 ? parameters->elements[2] : sDefaultRemapTarget;
            BSConnectPoint::Parent* spparent;
            BSConnectPoint_Parents_FindMatch_BSFixedString(parents, &spparent, targetName, str_empty);
            if (spparent)
            {
                NiPoint3 position;
                position.x = spparent->position.x;
                position.y = spparent->position.y;
                position.z = spparent->position.z;
                (*sourceNode)->localTranslate = position;

                BSConnectPoint::Parent* connectPoint = spparent;
                NiNode* parent = connectPoint->FindParent(apObject->vtable->IsNode(apObject), nullptr, nullptr);
                if (parent)
                {
                    NiNode* origin = (*sourceNode)->parent;
                    bool weak = false;
                    for (NiNode* ancestor = parent; ancestor; ancestor = ancestor->parent)
                    {
                        if (ancestor == origin)
                        {
                            weak = true;
                            break;
                        }
                    }

                    BSConnectPoint::ChildOrigin* childOrigin;
                    void* memory = MemoryManager::Instance().Allocate(0x30, 0, false);
                    if (memory)
                    {
                        childOrigin = BSConnectPoint_ChildOrigin_ctor(memory);
                        if (childOrigin)
                        childOrigin->IncRefCount();
                    }
                    else
                    {
                        childOrigin = nullptr;
                    }

                    childOrigin->SetOrigin(origin, weak);
                    (*sourceNode)->InsertExtraData(childOrigin);
                    parent->vtable->AttachChild(parent, *sourceNode, true);

                    if (childOrigin)
                    childOrigin->DecRefCount();
                }

                BSConnectPoint::Parent* releasing = spparent;
                if (releasing && _InterlockedDecrement(&releasing->refCount) == 0)
                {
                    releasing->name.~BSFixedString();
                    releasing->parentName.~BSFixedString();
                    MemoryManager::Instance().Deallocate(releasing, false);
                }
                return 1;
            }
        }
    }
    return 0;
}
}   // namespace ns_BGSKeywordFunc_lambda_dc1c99ae_operator_call

// @f4 0x1401b17f0  shared/misc/BGSKeywordFunc.cpp:134
namespace ns_BGSKeywordFunc_RegisterFunctions {
// src: PDB 1.10.155 BGSKeywordFunc::RegisterFunctions
// Registers the "remapNode" function in the global keyword scatter table once.

struct KeywordFunctionParameters;
typedef void (*KeywordFunction)(const KeywordFunctionParameters* params);


extern "C" {
extern unsigned char bFunctionsRegistered;         // registration flag
extern const char str_remapNode[];          // "remapNode"
extern unsigned char Process3DFunctionsM_at_8[];       // keyword scatter table
extern void* Process3DFunctionsM_pTable;                 // scatter table entries

BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* text);
void BSFixedString_dtor(BSFixedString* self);
void BSCRC32_GenerateCRC_uint64(unsigned int* outCRC, uint64_t key, unsigned int initial);

void BGSKeywordFunc_RemapNode(const KeywordFunctionParameters* params);  // src: PDB 1.10.155 BGSKeywordFunc::RemapNode
bool BSTScatterTableKernel_SetAt_BGSKeywordFunc(void* table, void* entries, unsigned int hash, const BSFixedString* key, KeywordFunction* value, NoOpPreviousValueFunctor* previousValueHandler);
void BSTScatterTableBase_Rehash_BGSKeywordFunc(void* table);
}

void BGSKeywordFunc_RegisterFunctions()
{
    if (bFunctionsRegistered == 0)
    {
        NoOpPreviousValueFunctor arPreviousValueHandler;
        unsigned int aiCRC;
        KeywordFunction aValue = BGSKeywordFunc_RemapNode;
        BSFixedString keyStorage;
        BSFixedString* key = BSFixedString_ctor_char(&keyStorage, str_remapNode);

        BSCRC32_GenerateCRC_uint64(&aiCRC, *(uint64_t*)key, 0);
        unsigned int hash = aiCRC;
        while (!BSTScatterTableKernel_SetAt_BGSKeywordFunc(Process3DFunctionsM_at_8, Process3DFunctionsM_pTable, hash, key, &aValue, &arPreviousValueHandler))
            BSTScatterTableBase_Rehash_BGSKeywordFunc(Process3DFunctionsM_at_8);
        BSFixedString_dtor(&keyStorage);
        bFunctionsRegistered = 1;
    }
}
}   // namespace ns_BGSKeywordFunc_RegisterFunctions

// @f4 0x1401b18d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSKeywordFunc {
struct Object;

struct HashEntry
{
    Object* key;
    void* value;
    HashEntry* next;
};

struct ObjectTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t nextFree;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, Object* const& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableKernel_GetAt_BGSKeywordFunc(HashEntry* buckets, uint32_t hash, Object* const& key, void*& value) const;
};

bool ObjectTable::BSTScatterTableKernel_GetAt_BGSKeywordFunc(HashEntry* apTable, uint32_t auiHashValue, Object* const& aKey, void*& aValue) const
{
    HashEntry* entry;
    Find(entry, apTable, auiHashValue, aKey);
    bool found = entry != 0;
    if (found)
    {
        aValue = entry->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSKeywordFunc

// @f4 0x1401b1940  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSKeywordFunc {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BGSKeywordFunc(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSKeywordFunc

// @f4 0x1401b1a00  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSKeywordFunc {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1401b1a00
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1401b1a00* m_next;     // 10

	ScatterEntry_1401b1a00(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1401b1a00* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BGSKeywordFunc(ScatterEntry_1401b1a00* a_entry, ScatterEntry_1401b1a00* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1401b1a00
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1401b1a00* m_eolPtr;   // 10

	ScatterEntry_1401b1a00* BSTScatterTableKernel_GetNewEntry_BGSKeywordFunc(ScatterEntry_1401b1a00* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1401b1a00* Find(ScatterEntry_1401b1a00* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1401b1a00* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BGSKeywordFunc(ScatterEntry_1401b1a00* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1401b1a00::BSTScatterTableKernel_SetAt_BGSKeywordFunc(ScatterEntry_1401b1a00* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1401b1a00* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1401b1a00(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1401b1a00* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry_1401b1a00* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSKeywordFunc(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1401b1a00* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BGSKeywordFunc(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1401b1a00* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1401b1a00), entry, sizeof(ScatterEntry_1401b1a00));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BGSKeywordFunc(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSKeywordFunc

// @f4 0x1401b1b70  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeywordFunc {
struct EntryValue;
struct InsertResult;
struct HashTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;

    void BSTScatterTableBase_Rehash_BGSKeywordFunc();
    bool BSTScatterTableKernel_SetAt_BGSKeywordFunc(HashEntry* buckets, uint32_t hash, const uint64_t* key,
                      const EntryValue* value, InsertResult* result);
    void BSTScatterTableBase_SetAtImpl_BGSKeywordFunc(const uint64_t* key, const EntryValue* value, InsertResult* result);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

void HashTable::BSTScatterTableBase_SetAtImpl_BGSKeywordFunc(const uint64_t* aKey, const EntryValue* aValue, InsertResult* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_BGSKeywordFunc(entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BGSKeywordFunc();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeywordFunc

// @f4 0x1401b1c00  bsmain/bsnodevisitation.h:468
namespace ns_BSVisit_TraverseScenegraphAVObjectsPostOrder_lambda_dc1c99ae {
class NiNode;

void BSFixedString_dtor(BSFixedString* string);




// src: PDB 1.10.155
class NiObject;

// src: PDB 1.10.155
class NiObject : public NiRefObject {
};

// src: PDB 1.10.155
class NiObjectNET : public NiObject {
public:
    virtual const void* GetRTTI() const;                 // 0x10
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;                          // 0x20

    NiExtraData* GetExtraData(const BSFixedString& arName) const;   // 0x141b97a10
    bool InsertExtraData(NiExtraData* apExtraData);                 // 0x141b97d50

    BSFixedString m_kName;                               // 0x10
    NiPointer<NiObject> m_spControllers;                 // 0x18
    NiExtraDataContainer* pExtra;                                        // 0x20
};

// src: PDB 1.10.155
class NiAVObject : public NiObjectNET {
public:
    virtual void IsSwitchNode();                         // 0x28
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();                            // 0x1c8

    NiNode* m_pkParent;                                  // 0x28
    NiTransform m_kLocal;                                // 0x30
    NiTransform m_kWorld;                                // 0x70
    NiBound m_kWorldBound;                               // 0xb0
    NiTransform m_kPreviousWorld;                        // 0xc0
    NiPointer<NiCollisionObject> m_spCollisionObject;    // 0x100
    uint64_t m_uFlags;                                   // 0x108
    uint64_t uiUserData;                                 // 0x110
    float fFadeAmount;                                   // 0x118
    uint8_t eMultType;                                   // 0x11c
    uint8_t cMeshLODFadingLevel;                         // 0x11d
    uint8_t ucCurrentMeshLODLevel;                       // 0x11e
    uint8_t ucPreviousMeshLODLevel;                      // 0x11f
};

// src: PDB 1.10.155
class NiTObjectArrayChildren {
public:
    unsigned int GetSize() const { return m_usSize; }

    const NiPointer<NiAVObject>& GetChildAtOffset(ptrdiff_t childOffset) const
    {
        const auto* children = reinterpret_cast<const char*>(m_pBase);
        return *reinterpret_cast<const NiPointer<NiAVObject>*>(children + childOffset);
    }

    virtual ~NiTObjectArrayChildren();                               // 0x00
    NiPointer<NiAVObject>* m_pBase;                      // 0x08
    uint16_t m_usMaxSize;                                // 0x10
    uint16_t m_usSize;                                   // 0x12
    uint16_t m_usESize;                                  // 0x14
    uint16_t m_usGrowBy;                                 // 0x16
};

// src: PDB 1.10.155
class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* apChild, bool abFirstInsert);   // 0x1d0

    NiTObjectArrayChildren m_kChildren;                  // 0x120
    uint32_t DirtyState;                                 // 0x138
    float fMeshLODFadeAmount;                            // 0x13c
};

namespace BSConnectPoint
{
    // src: PC_PDB_2019
    class Parent {
    public:
        // src: reasoned from intrusive ownership of the connect point.
        void Release()
        {
            if (_InterlockedDecrement(&uiRefCount) == 0)
            {
                BSFixedString_dtor(&Name);
                BSFixedString_dtor(&ParentName);
                MemoryManager::Instance().Deallocate(this, false);
            }
        }

        long uiRefCount;
        BSFixedString ParentName;
        BSFixedString Name;
        float Rot[4];
        NiPoint3 Pos;
        float fScale;
    };

    // src: PC_PDB_2019
    class Parents : public NiExtraData {};

    // src: PC_PDB_2019
    class ChildOrigin : public NiExtraData {
    public:
        void SetOrigin(NiNode* apOrigin, bool abKeptBones);

        bool WeakOrigin;
        NiNode* pOrigin;
        uint32_t uiID;
        uint8_t cIndex;
        bool bKeptBones;
    };
}

BSConnectPoint::ChildOrigin* BSConnectPoint_ChildOrigin_ctor(void* memory);
void BSConnectPoint_Parents_FindMatch_BSFixedString(const BSConnectPoint::Parents* parents, BSConnectPoint::Parent** match,
                   const BSFixedString& name, const char* source);

NiNode* BSConnectPoint_Parent_FindParent(const BSConnectPoint::Parent* parent, NiNode* root, const char* name, const char* parentName);

extern BSFixedString sDefaultRemapTarget; // src: PC_PDB_2019 sDefaultRemapTarget
extern BSFixedString BSConnectPoint_Parents_TagS; // src: PDB 1.10.155 BSConnectPoint::Parents::TagS
extern const char str_empty[];

// src: PDB 1.10.155
class BSScrapArrayString : public BSScrapArrayAllocator {
public:
    uint32_t iSize;                                      // 0x18
};

// src: PDB 1.10.155
class KeywordFunctionParameters {
public:
    BSScrapArrayString KeywordElementsA;                 // 0x00
    const BGSKeyword* rKeyword;                          // 0x20
    NiAVObject* p3D;                                     // 0x28
};

namespace BSVisit
{
    // src: PDB 1.10.155
    enum BSVisitControl {
        kContinue = 0,
        kStop = 1
    };
}

// src: reasoned from the scenegraph remap
class RemapNodeVisitor {
public:
    const KeywordFunctionParameters& arParameters;
    NiAVObject*& psourceNode;
};

namespace BSVisit
{
    template <class Visitor>
    BSVisitControl TraverseScenegraphAVObjectsPostOrder(NiAVObject* apAVObject, Visitor& visitor);

    // src: PC_PDB_2019 0x1401b1c00
    template <>
    BSVisitControl TraverseScenegraphAVObjectsPostOrder<RemapNodeVisitor>(NiAVObject* apAVObject,
                                                                         RemapNodeVisitor& visitor)
    {
        BSVisitControl control = kContinue;
        // Q14: The two phases share storage for the child count and the parent match.
        union {
            unsigned int childCount;
            BSConnectPoint::Parent* parentMatch;
        } phase;

        if (apAVObject)
        {
            if (NiNode* node = apAVObject->IsNode())
            {
                unsigned int child = 0;
                const unsigned int count = node->m_kChildren.GetSize();
                phase.childCount = count;
                if (count)
                {
                    // Q14: Track the array displacement alongside the child index.
                    ptrdiff_t childOffset = 0;
                    for (; child < phase.childCount && control != kStop;
                         ++child, childOffset += sizeof(NiPointer<NiAVObject>))
                    {
                        control = TraverseScenegraphAVObjectsPostOrder(
                            node->m_kChildren.GetChildAtOffset(childOffset), visitor);
                    }
                    if (control == kStop)
                        goto traversalDone;
                }
            }

            auto* parents = static_cast<BSConnectPoint::Parents*>(apAVObject->GetExtraData(BSConnectPoint_Parents_TagS));
            if (!parents)
                goto noMatch;

            const BSFixedString& remapTarget =
                visitor.arParameters.KeywordElementsA.iSize > 2
                    ? static_cast<const BSFixedString*>(visitor.arParameters.KeywordElementsA.data)[2]
                    : sDefaultRemapTarget;
            typedef BSConnectPoint::Parent* ParentMatch;
            ParentMatch* match = new (&phase.parentMatch) ParentMatch;
            BSConnectPoint_Parents_FindMatch_BSFixedString(parents, match, remapTarget, str_empty);
            if (!*match)
                goto noMatch;

            const NiPoint3 position = { (*match)->Pos.x, (*match)->Pos.y, (*match)->Pos.z };
            NiPoint3& translation = visitor.psourceNode->m_kLocal.m_Translate;
            translation.x = position.x;
            translation.y = position.y;
            translation.z = position.z;

            const BSConnectPoint::Parent* parent = *match;
            NiNode* originNode = BSConnectPoint_Parent_FindParent(parent, apAVObject->IsNode(), nullptr, nullptr);
            if (originNode)
            {
                bool attachedToSource = false;
                NiNode* sourceParent = visitor.psourceNode->m_pkParent;
                for (NiNode* ancestor = originNode; ancestor; ancestor = ancestor->m_pkParent)
                {
                    if (ancestor == sourceParent)
                    {
                        attachedToSource = true;
                        break;
                    }
                }
                BSConnectPoint::ChildOrigin* childOrigin = nullptr;
                void* memory = MemoryManager::Instance().Allocate(sizeof(BSConnectPoint::ChildOrigin), 0, false);
                if (memory)
                {
                    childOrigin = BSConnectPoint_ChildOrigin_ctor(memory);
                    if (childOrigin)
                        childOrigin->IncRefCount();
                }
                childOrigin->SetOrigin(sourceParent, attachedToSource);
                visitor.psourceNode->InsertExtraData(childOrigin);
                originNode->AttachChild(visitor.psourceNode, true);
                if (childOrigin)
                    childOrigin->DecRefCount();
            }
            if (BSConnectPoint::Parent* matchedParent = *match)
                matchedParent->Release();
            control = kStop;
            goto traversalDone;
        }
        goto traversalDone;

    noMatch:
        control = kContinue;
    traversalDone:
        return control;
    }
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjectsPostOrder_lambda_dc1c99ae

// @f4 0x1401b1e70  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSFixedString_ctor_BGSKeywordFunc {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1401b1e70 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1401b1e70* BSScrapArray_BSFixedString_ctor_BGSKeywordFunc();
};

extern void BSTArrayBase_ctor(void*);

Cls1401b1e70* Cls1401b1e70::BSScrapArray_BSFixedString_ctor_BGSKeywordFunc()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSFixedString_ctor_BGSKeywordFunc

// @f4 0x1401b1ea0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ctor_BGSKeywordFunc {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1401b1ea0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1401b1ea0* BSTArray_BSFixedString_BSScrapArrayAllocator_ctor_BGSKeywordFunc();
};

extern void BSTArrayBase_ctor(void*);

Cls1401b1ea0* Cls1401b1ea0::BSTArray_BSFixedString_BSScrapArrayAllocator_ctor_BGSKeywordFunc()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ctor_BGSKeywordFunc

// @f4 0x1401b1f70  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSKeywordFunc {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BGSKeywordFunc(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSKeywordFunc

// @f4 0x1401b1fa0  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BGSKeywordFunc(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BGSKeywordFunc(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}

// @f4 0x1401b2030  bshavok/BSConnectPoint.h:299
namespace ns_BSConnectPoint_ChildOrigin_ctor {
struct ChildOrigin;

struct ChildOrigin
{
	void** pVtable;
	char pad08[0x10];
	unsigned char WeakOrigin;
	char pad19[0x7];
	unsigned __int64 pOrigin;
	unsigned int uiID;
	unsigned short u2c;
};

extern char BSConnectPoint_ChildOrigin_TagS[];
extern void* BSConnectPoint_ChildOrigin_vftable[];
void NiExtraData_ctor_BSFixedString(ChildOrigin*, void*);

ChildOrigin* BSConnectPoint_ChildOrigin_ctor(ChildOrigin* apThis)
{
	NiExtraData_ctor_BSFixedString(apThis, BSConnectPoint_ChildOrigin_TagS);
	apThis->WeakOrigin = 1;
	apThis->pVtable = BSConnectPoint_ChildOrigin_vftable;
	apThis->pOrigin = 0;
	apThis->uiID = 0;
	apThis->u2c = 0;
	return apThis;
}
}   // namespace ns_BSConnectPoint_ChildOrigin_ctor

// @f4 0x1401b2070  shared/misc/BGSKeywordFunc.cpp:34
namespace ns_BGSKeywordFunc_KeywordFunctionParameters_ctor {
class NiAVObject;
void BSTArrayBase_ctor(BSTArrayBase* base); // constructor

class ScrapHeap;

// src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : allocator(NULL), data(NULL), capacity(0) {}

    ScrapHeap* allocator; // 0x00
    void*      data;      // 0x08
    uint32_t   capacity;  // 0x10
};

struct KeywordFunctionParameters
{
    KeywordFunctionParameters* BGSKeywordFunc_KeywordFunctionParameters_ctor(NiAVObject* second, void* first);

    BSScrapArrayAllocator allocator; // 0x00
    BSTArrayBase          base;      // 0x18
    void*                 rKeyword;     // 0x20
    void*                 p3D;    // 0x28
};

// Constructor: an empty scrap array and the two values.
KeywordFunctionParameters* KeywordFunctionParameters::BGSKeywordFunc_KeywordFunctionParameters_ctor(NiAVObject* ap3D, void* arKeyword)
{
    allocator.BSScrapArrayAllocator::BSScrapArrayAllocator();
    BSTArrayBase_ctor(&base);
    this->rKeyword = arKeyword;
    this->p3D = ap3D;
    return this;
}
}   // namespace ns_BGSKeywordFunc_KeywordFunctionParameters_ctor

// @f4 0x1401b2100  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSKeywordFunc {

struct TableEntryValue;

struct TableEntry
{
    BSFixedString name;
    TableEntryValue* value;
    void* attachment;
};

struct EntryTable
{
    uint32_t unidentified00;
    uint32_t count;
    uint32_t capacity;
    uint32_t allocationCount;
    uint64_t unidentified10;
    uint64_t unidentified18;
    TableEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BGSKeywordFunc(TableEntry* entry, TableEntryValue** value);
void BSFixedString_dtor(BSFixedString* name);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

inline void DestroyEntry(TableEntry* entry)
{
    if (entry->attachment)
    {
        BSTScatterTableKernel_NoOpFunctor_BGSKeywordFunc(entry, &entry->value);
        entry->attachment = 0;
        BSFixedString_dtor(&entry->name);
    }
}

void BSTScatterTableBase_dtor_BGSKeywordFunc(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->count;
        while (remaining)
        {
            --remaining;
            DestroyEntry(entry);
            ++entry;
        }
        TableEntry* storage = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
        table->count = 0;
        table->capacity = 0;
        table->entries = 0;
        table->allocationCount = 0;
    }
    else
    {
        table->count = 0;
        table->capacity = 0;
        table->allocationCount = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSKeywordFunc

// @f4 0x1401b2210  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_BSConnectPoint {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct BSTSmartPointer_dtor_BSConnectPoint_Struct
{
    volatile long refCount;
    uint32_t pad04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTSmartPointer_dtor_BSConnectPoint(BSTSmartPointer_dtor_BSConnectPoint_Struct** self)
{
    BSTSmartPointer_dtor_BSConnectPoint_Struct* obj = *self;
    if (obj != nullptr)
    {
        if (_InterlockedDecrement(&obj->refCount) == 0)
        {
            BSFixedString_dtor((uint8_t*)obj + 0x10);
            BSFixedString_dtor((uint8_t*)obj + 0x8);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_BSTSmartPointer_dtor_BSConnectPoint

// @f4 0x1401b2290  bshavok/BSConnectPoint.h:303
namespace ns_BSConnectPoint_ChildOrigin_dtor {
uint64_t NiExtraData_dtor(uint64_t);
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern unsigned char BSConnectPoint_ChildOrigin_vftable[];

uint64_t BSConnectPoint_ChildOrigin_dtor(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x18);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSConnectPoint_ChildOrigin_vftable);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    if (value1 != 0) {
        return NiExtraData_dtor(self);
    }
    if (value3 == 0) {
        return NiExtraData_dtor(self);
    }
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return NiExtraData_dtor(self);
    }
    reinterpret_cast<NiRefObject*>(value3)->DeleteThis();
    return NiExtraData_dtor(self);
}
}   // namespace ns_BSConnectPoint_ChildOrigin_dtor

// @f4 0x1401b22d0
extern void BSFixedString_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BGSKeywordFunc_KeywordFunctionParameters_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(data);
                data += 0x8;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}

// @f4 0x1401b2330
namespace ns_BSConnectPoint_Parent_dtor {

// Object holding two released slots at +0x08 and +0x10.
struct Parent
{
    void*   unk00;    // +0x00
    BSFixedString ParentName;    // +0x08
    BSFixedString Name;   // +0x10
};

void BSFixedString_dtor(BSFixedString* slot);

// Releases both held references, the second one in tail position.
void BSConnectPoint_Parent_dtor(Parent* self)
{
    BSFixedString_dtor(&self->Name);
    return BSFixedString_dtor(&self->ParentName);
}
}   // namespace ns_BSConnectPoint_Parent_dtor

// @f4 0x1401b23b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSKeywordFunc {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSKeywordFunc(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSKeywordFunc

// @f4 0x1401b2490
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* BSConnectPoint_Parent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
    BSFixedString_dtor((char*)apArg1 + 8);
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

// @f4 0x1401b2510  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSKeywordFunc {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSFixedString, void_(*)(BGSKeywordFunc::KeywordFunctionParameters&)>: one slot of the hash table.
struct BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry {
    void* key;
    void* value;
    BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, void_(*)(BGSKeywordFunc::KeywordFunctionParameters&)>>
struct BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSKeywordFunc(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSKeywordFunc(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSKeywordFunc

// @f4 0x1401b2560  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSKeywordFunc {
// A keyword-handler callback. // src: PDB 1.10.155 (BGSKeywordFunc::KeywordFunctionParameters const &)
typedef void (*KeywordFunctionFn)(const class KeywordFunctionParameters& params);

// One entry of the keyword-function scatter table: the string key, the callback value and the next
// entry in the bucket's collision chain (offsets 0x00 / 0x08 / 0x10). // src: PDB 1.10.155
struct KeywordFnEntry {
    BSFixedString Key;
    KeywordFunctionFn Value;
    KeywordFnEntry* pNext;
};

// Copies an interned string handle. // src: PDB 1.10.155 (BSFixedString::BSFixedString)
void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);

// Builds one entry of the keyword-function scatter table: copies the key into the entry, stores the
// callback and links the entry into the bucket's chain. // src: PDB 1.10.155 BSTScatterTableKernel<...>::ConstructEntry
void BSTScatterTableKernel_ConstructEntry_BGSKeywordFunc(KeywordFnEntry* apEntry, KeywordFnEntry* apNext, const BSFixedString* aKey,
                   const KeywordFunctionFn& aValue)
{
    if (apEntry != nullptr) {
        BSFixedString_ctor_2(&apEntry->Key, aKey);
        KeywordFunctionFn value = *aValue;
        apEntry->pNext = apNext;
        apEntry->Value = value;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSKeywordFunc

// @f4 0x1401b25b0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSKeywordFunc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSKeywordFunc(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSKeywordFunc

// @f4 0x1401b2660  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSKeywordFunc_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSKeywordFunc_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSKeywordFunc_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSKeywordFunc_2

// @f4 0x1401b26c0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSKeywordFunc {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BGSKeywordFunc(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSKeywordFunc

// @f4 0x1401b2770  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSKeywordFunc {
// BSTScatterTableEntry<BSFixedString, void_(*)(BGSKeywordFunc::KeywordFunctionParameters&)>: one slot of the hash table.
struct BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry {
    void* key;
    void* value;
    BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values void_(*)(BGSKeywordFunc::KeywordFunctionParameters&): the counts of a hash table.
struct BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry* BSTScatterTableKernel_GetNewEntry_BGSKeywordFunc(BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry* BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSKeywordFunc(BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry* apTable)
{
    BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSKeywordFunc

// @f4 0x1401b27d0  bshavok/BSConnectPoint.h:292
namespace ns_BSConnectPoint_ChildOrigin_GetRTTI {
class NiObject;
class NiRTTI;

extern "C" NiRTTI BSConnectPoint_ChildOrigin_ms_RTTI;

// src: RTTI and class-name string, BSConnectPoint::ChildOrigin::GetRTTI, slot 2.
extern "C" const NiRTTI* BSConnectPoint_ChildOrigin_GetRTTI(const NiObject*)
{
    return &BSConnectPoint_ChildOrigin_ms_RTTI;
}
}   // namespace ns_BSConnectPoint_ChildOrigin_GetRTTI

// @f4 0x1401b27e0  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSKeywordFunc(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1401b2800  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSKeywordFunc_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1401b2820  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSKeywordFunc(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x1401b2830  bshavok/BSConnectPoint.h:345
struct BSConnectPoint_ChildOrigin_IncOrigin_Object
{
    uint64_t      unk00;
    volatile long refCount; // 0x08
};

// Reasoned: adds a reference unless told the caller already holds one (the owner is not used).
struct BSConnectPoint_ChildOrigin_IncOrigin_Owner
{
    void BSConnectPoint_ChildOrigin_IncOrigin(BSConnectPoint_ChildOrigin_IncOrigin_Object* object, bool alreadyHeld);
};

void BSConnectPoint_ChildOrigin_IncOrigin_Owner::BSConnectPoint_ChildOrigin_IncOrigin(BSConnectPoint_ChildOrigin_IncOrigin_Object* object, bool alreadyHeld)
{
    if (!alreadyHeld && object)
        _InterlockedIncrement(&object->refCount);
}

// @f4 0x1401b2840  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BGSKeywordFunc(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x1401b2860  bscore/BSTScatterTable.h:148
void BSTScatterTableKernel_NoOpFunctor_BGSKeywordFunc()
{
}

// @f4 0x1401b2870  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_BGSKeywordFunc(void* self) { return self; }

// @f4 0x1401b2880  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSKeywordFunc(void* self) { return self; }

// @f4 0x1401b2890  bshavok/BSConnectPoint.h:204
namespace ns_BSConnectPoint_Parent_QPos {
struct Parent {
    uint64_t unk00;
    uint64_t ParentName;
    uint64_t Name;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    void* QPos();
};

void* Parent::QPos() {
    return &unk28;
}
}   // namespace ns_BSConnectPoint_Parent_QPos

// @f4 0x1401b28a0  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSKeywordFunc[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSKeywordFunc()
{
    return BSTScatterTableKernel_deadbeef_BGSKeywordFunc;
}

// @f4 0x1401b28b0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSKeywordFunc {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSKeywordFunc(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSKeywordFunc

// @f4 0x1401b28c0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSKeywordFunc {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSKeywordFunc(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSKeywordFunc

// @f4 0x1401b28d0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSKeywordFunc {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSKeywordFunc_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSKeywordFunc(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSKeywordFunc_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSKeywordFunc

// @f4 0x1401b29e0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSConnectPoint_Parent_Release {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Parent {
    volatile long refCount;
    uint8_t unk04[0x4];
    uint64_t ParentName;
    uint64_t Name;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_BSConnectPoint_Parent_Release(Parent* apPtr)
{
    if (apPtr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&apPtr->refCount) == 0) {
        BSFixedString_dtor(&apPtr->Name);
        BSFixedString_dtor(&apPtr->ParentName);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSConnectPoint_Parent_Release

// @f4 0x1401b2a70  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSKeywordFunc(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSKeywordFunc_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSKeywordFunc(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}

// @f4 0x1401b2bc0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeywordFunc_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSKeywordFunc(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSKeywordFunc(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSKeywordFunc_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSKeywordFunc(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSKeywordFunc(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeywordFunc_2

// @f4 0x1401b2c50  bshavok/BSConnectPoint.h:316
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void BSConnectPoint_ChildOrigin_SetOrigin(uint64_t self, uint64_t apOrigin, uint8_t aWeak)
{
    if (!(aWeak != 0)) {
        if (!(apOrigin == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(apOrigin)->value);
        }
    }
    const uint8_t value391 = *reinterpret_cast<const uint8_t*>(self + 0x18);
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    if (!(value391 != 0)) {
        if (!(value431 == 0)) {
            const uint32_t atomicValue541 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value431)->value));
            if (!(atomicValue541 != 0)) {
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value431);
                reinterpret_cast<DispatchInterface_3f*>(value431)->Invoke();
            }
        }
    }
    *reinterpret_cast<uint64_t*>(self + 0x20) = apOrigin;
    *reinterpret_cast<uint8_t*>(self + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(aWeak));
}

// @f4 0x1429af290  shared/misc/BGSKeywordFunc.cpp:130
extern uint8_t atexit_BGSKeywordFunc_Process3DFunctionsM;
void* atexit_atonexit(void*);

void* init_BGSKeywordFunc_Process3DFunctionsM(void) {
    return atexit_atonexit(&atexit_BGSKeywordFunc_Process3DFunctionsM);
}

// @f4 0x142b59800
namespace ns_atexit_BGSKeywordFunc_Process3DFunctionsM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Process3DFunctionsM_at_8;
void BSTScatterTableBase_dtor_BGSKeywordFunc(void *object);

void atexit_BGSKeywordFunc_Process3DFunctionsM() { BSTScatterTableBase_dtor_BGSKeywordFunc(&Process3DFunctionsM_at_8); }
}   // namespace ns_atexit_BGSKeywordFunc_Process3DFunctionsM

// @f4 0x142b59810
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sDefaultRemapSource;
void BSFixedString_dtor(void *object);

void atexit_BGSKeywordFunc_RemapNode_sDefaultRemapSource() { BSFixedString_dtor(&sDefaultRemapSource); }

// @f4 0x142b59820
namespace ns_atexit_BGSKeywordFunc_RemapNode_sDefaultRemapTarget {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sDefaultRemapTarget;
void BSFixedString_dtor(void *object);

void atexit_BGSKeywordFunc_RemapNode_sDefaultRemapTarget() { BSFixedString_dtor(&sDefaultRemapTarget); }
}   // namespace ns_atexit_BGSKeywordFunc_RemapNode_sDefaultRemapTarget
