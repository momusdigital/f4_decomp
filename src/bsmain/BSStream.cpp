// Functions of bsmain/BSStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <new>
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/TableEntry.h"
#include "shared/NiBinaryStream.h"
#include "NiObject.h"
#include "shared/ScatterTableEntry.h"
#include "shared/BSTScatterTableEntry.h"
#include "NiObjectNET.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "enums/BSCRC32.h"

// @f4 0x141cdfb40  bsmain/BSStream.cpp:185
namespace ns_BSStream_ObjectRefRec {
namespace BSCRC32 {
    enum ForceCaseMode { kNoForceCase };
    unsigned int GenerateCRC(unsigned int& result, const char* __restrict text,
                             ForceCaseMode mode, unsigned int seed);
}

struct NiRTTI {
    const char* name;
    const NiRTTI* base;
};

extern "C" const NiRTTI NiAVObject_ms_RTTI; // NiAVObject

class NiNode;
class NiAVObject;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiAVObject* AsAVObject();
    virtual NiNode* AsNode();

    static NiObject* DynamicCast(const NiRTTI* type, const NiObject* object)
    {
        if (!object)
            return 0;
        return object->IsKindOf(type) ? const_cast<NiObject*>(object) : 0;
    }

    bool IsKindOf(const NiRTTI* type) const
    {
        for (const NiRTTI* current = GetRTTI(); current; current = current->base) {
            if (current == type)
                return true;
        }
        return false;
    }
};


class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    unsigned char pad_0028[0x128 - sizeof(NiObjectNET)];
};

class NiNode : public NiAVObject {
public:
    NiPointer<NiAVObject>* children;
    unsigned short capacity;
    unsigned short childCount;
};

template <class Key, class Value, class Policy>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, BSCRC32::kNoForceCase, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* entries;
};

template <class Key, class Value, class Policy, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Policy> Entry;
    typedef HashPolicy Hasher;
    typedef Allocator Storage;
};

template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value, Functor& onPrevious);

    unsigned int pad_0000;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    unsigned char pad_0018[8];
    typename Traits::Storage storage;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;
    typedef typename Traits::Hasher Hasher;
public:
    bool Contains(const Key& key) const
    {
        unsigned int hash = Hasher::Hash(key);
        Entry* entries = storage.entries;
        if (entries) {
            Entry* entry = &entries[(capacity - 1) & hash];
            if (entry && entry->next) {
                do {
                    if (entry->key == key)
                        return true;
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return false;
    }

    void Insert(const Key& key, const Value& value)
    {
        typename Kernel::NoOpPreviousValueFunctor onPrevious;
        unsigned int hash = Hasher::Hash(key);
        while (!SetAt(storage.entries, hash, key, value, onPrevious))
            Rehash();
    }

    // Q14: Keep the removal path inline with the name lookup.
    __forceinline void Remove(const Key& key)
    {
        unsigned int hash = Hasher::Hash(key);
        Entry* entries = storage.entries;
        if (!entries)
            return;
        Entry* entry = &entries[(capacity - 1) & hash];
        if (!entry->next)
            return;

        Entry* previous = 0;
        do {
            if (entry->key == key) {
                Entry* next = entry->next;
                if (next == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                    unsigned char* p=(unsigned char*)&next->next; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0;
                }
                ++freeCount;
                return;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != sentinel);
    }

private:
    void Rehash();
};

class BSStreamObjectRefMap {
public:
    struct KVSPol {};
    typedef BSTScatterTableEntry<const char*, NiObjectNET*, KVSPol> Entry;
    typedef BSTScatterTableTraits<const char*, NiObjectNET*, KVSPol,
            BSTScatterTableDefaultHashPolicy<const char*>,
            BSTScatterTableHeapAllocator<Entry>, 8> Traits;

    virtual ~BSStreamObjectRefMap();
    BSTScatterTableBase<Traits> objects;
};

class BSNodeReferences;
class BSStream {
public:
    void ObjectRefRec(NiObjectNET* apObject, unsigned int aiLevels);
    unsigned char pad_0000[0x6f8];
    BSStreamObjectRefMap* pObjectRefMap;
    NiPointer<BSNodeReferences> spNodeReferences;
};

// src: PC_PDB_2019 0x141cdfb40
void BSStream::ObjectRefRec(NiObjectNET* apObject, unsigned int aiLevels)
{
    // Q14: Keep the node pointer separate from the value passed to the table by reference.
    NiObjectNET* original = apObject;
    if (!pObjectRefMap)
        return;

    if (original->GetName().QString()) {
        if (aiLevels & 0x80) {
            if (!pObjectRefMap->objects.Contains(original->GetName().QString()))
                pObjectRefMap->objects.Insert(original->GetName().QString(), apObject);
        } else {
            pObjectRefMap->objects.Remove(original->GetName().QString());
        }
    }

    // Only scene nodes can contribute child references.
    if (aiLevels & 0x1f) {
        NiAVObject* avObject = static_cast<NiAVObject*>(NiObject::DynamicCast(&NiAVObject_ms_RTTI, original));
        if (avObject) {
            NiNode* node = original->AsNode();
            if (node && (aiLevels & 1)) {
                unsigned int i = node->childCount;
                while (i) {
                    NiAVObject* child = node->children[--i];
                    if (child && (!(aiLevels & 3) || child->AsNode()))
                        ObjectRefRec(child, aiLevels);
                }
            }
        }
    }
}
}   // namespace ns_BSStream_ObjectRefRec

// @f4 0x141cdfdf0  bsmain/BSStream.cpp:396
namespace ns_BSStream_FreeAllObjects {
// The object being reset; its spin lock sits at +0x3a8.
struct BSStream
{
    unsigned char pad3a8[0x3a8];
    BSSpinLock field3a8;      // 0x3a8
};

extern "C" void NiStream_RemoveAllObjects(void* self);
extern "C" void NiStream_FreeLoadData(void* self);

// Resets the sub-object, clears the lock and tears the rest down.
extern "C" void BSStream_FreeAllObjects(BSStream* self)
{
    NiStream_RemoveAllObjects(self);
    memset(&self->field3a8, 0, sizeof(self->field3a8));
    NiStream_FreeLoadData(self);
}
}   // namespace ns_BSStream_FreeAllObjects

// @f4 0x141cdfe20  bsmain/BSStream.cpp:122
namespace ns_BSStream_Load_char_NiBinaryStream {

NiBinaryStream* NiFile_GetFile(const char* apName, int aeMode, uint32_t auiFlags) throw();
void NiStandardizeFilePath(char* apPath) throw();

struct NiStream {
    virtual bool Load(NiBinaryStream* apStream) throw();
    uint8_t pad8[0x200];
    char m_acFileName[0x104];
};

struct BSStream : NiStream {
    bool BSStream_Load_char_NiBinaryStream(const char* apFileName, NiBinaryStream* apStream);
};

struct OwnedStream {
    NiBinaryStream* p;
    OwnedStream() : p(0) {}
    ~OwnedStream() throw() {
        if (p) {
            delete p;
        }
    }
};

bool BSStream::BSStream_Load_char_NiBinaryStream(const char* apFileName, NiBinaryStream* apStream)
{
    OwnedStream pOwnedStream;
    if (!apStream)
    {
        apStream = NiFile_GetFile(apFileName, 0, 0x2800);
        if (apStream)
        {
            pOwnedStream.p = apStream;
        }
    }
    bool result = false;
    if (apStream)
    {
        if (apFileName)
        {
            strcpy_s(m_acFileName, 0x104, apFileName);
            NiStandardizeFilePath(m_acFileName);
        }
        result = NiStream::Load(apStream);
    }
    return result;
}
}   // namespace ns_BSStream_Load_char_NiBinaryStream

// @f4 0x141cdfee0  bsmain/BSStream.cpp:154
namespace ns_BSStream_Load_char {
class BSStream;
void BSStream_Load_char_NiBinaryStream(void*, void*, int);

void BSStream_Load_char(BSStream* apArg1, void* apFileName)
{
    BSStream_Load_char_NiBinaryStream(apArg1, apFileName, 0);
}
}   // namespace ns_BSStream_Load_char

// @f4 0x141cdfef0  bsmain/BSStream.cpp:163
namespace ns_BSStream_Save_char {
// A data source that can be deleted through its virtual destructor.
class NiBinaryStream {
public:
    virtual ~NiBinaryStream() throw();
};

NiBinaryStream* NiFile_GetFile(const char* name, int mode, int flags) throw();

// Owns a source and deletes it when it goes out of scope.
struct SourceHolder {
    SourceHolder(NiBinaryStream* source) throw() : source(source) {}
    ~SourceHolder() throw() { delete source; }

    NiBinaryStream* source;
};

// src: RTTI
class BSStream {
public:
    virtual void Unk00() throw();
    virtual void Unk01() throw();
    virtual void Unk02() throw();
    virtual void Unk03() throw();
    virtual void Unk04() throw();
    virtual void Unk05() throw();
    virtual bool Save(const char* name) throw();

    bool NiStream_Save_NiBinaryStream(NiBinaryStream* source) throw();
};

// Opens the named source and reads from it; the source is closed on the way out.
bool BSStream::Save(const char* apFileName) throw()
{
    SourceHolder holder(NiFile_GetFile(apFileName, 1, 0x2800));
    if (holder.source) {
        return NiStream_Save_NiBinaryStream(holder.source);
    }
    return false;
}
}   // namespace ns_BSStream_Save_char

// @f4 0x141ce01a0  bsmain/BSStream.cpp:61
void NiStream_Load_uint64();

void BSStream_Load_uint64(void)
{
    NiStream_Load_uint64();
    return;
}

// @f4 0x141ce01b0  bsmain/BSStream.cpp:62
void NiStream_Save_uint64();

void BSStream_Save_uint64(void)
{
    NiStream_Save_uint64();
    return;
}

// @f4 0x141ce01c0  bsmain/BSStream.cpp:64
void NiStream_Load_NiBinaryStream();

void BSStream_Load_NiBinaryStream(void)
{
    NiStream_Load_NiBinaryStream();
    return;
}

// @f4 0x141ce01d0  bsmain/BSStream.cpp:65
namespace ns_BSStream_Save_NiBinaryStream {
void NiStream_Save_NiBinaryStream();

void BSStream_Save_NiBinaryStream(void)
{
    NiStream_Save_NiBinaryStream();
    return;
}
}   // namespace ns_BSStream_Save_NiBinaryStream

// @f4 0x141ce01e0  bsmain/BSStream.cpp:429
namespace ns_BSStream_RegisterLoadersINI {
class CreatorMap;

extern char str_empty_3[];
extern char str_empty_11[];
extern char str_empty[];
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

typedef void* (*LoaderFactory)();

struct LoaderNode
{
    LoaderNode* next;
    void* unk08;
    LoaderFactory loader;
};

struct LoaderRegistry
{
    virtual void unk00();
    virtual uint32_t KeyToHashIndex(const char* name);
    virtual bool IsKeysEqual(const char* name, void* data);
    void* unk08Data;
    LoaderNode** nodes;
};

extern CreatorMap* NiStream_ms_pkLoaders;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
int NiStream_RegisterLoader(const char* name, LoaderFactory factory);

void BSStream_RegisterLoadersINI(const char* apINIFilePath)
{
    char pini[0x104];
    char ptoName[0x80];
    char pbuffer[0x1000];

    strcpy_s(pini, 0x104, apINIFilePath);
    size_t pathLength = strlen(pini);
    if (pathLength < 4 || pini[pathLength - 4] != '.')
    {
        if (pini[pathLength - 1] != '\\')
            strcat_s(pini, 0x104, str_empty_3);
        strcat_s(pini, 0x104, "Loaders.ini");
    }

    if (GetPrivateProfileStringA("Loaders", 0, str_empty_11, pbuffer, 0x400, pini) == 0)
        return;

    const char* section = pbuffer;
    if (pbuffer[0] == 0)
        return;

    do
    {
        if (GetPrivateProfileStringA("Loaders", section, str_empty, ptoName, 0x80, pini) != 0)
        {
            LoaderRegistry* registry = (*reinterpret_cast<LoaderRegistry**>(&NiStream_ms_pkLoaders));
            uint32_t index = registry->KeyToHashIndex(ptoName);
            for (LoaderNode* node = registry->nodes[index]; node; node = node->next)
            {
                if (registry->IsKeysEqual(ptoName, node->unk08))
                {
                    LoaderFactory factory = node->loader;
                    if (factory)
                    {
                        size_t nameLength = strlen(section);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        char* name = (char*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, nameLength + 1, 0, false);
                        strcpy_s(name, nameLength + 1, section);
                        NiStream_RegisterLoader(name, factory);
                    }
                    break;
                }
            }
        }
        section += strlen(section) + 1;
    } while (*section);
}
}   // namespace ns_BSStream_RegisterLoadersINI

// @f4 0x141ce0420  bsmain/BSStream.cpp:409
namespace ns_BSStream_GetCreatorFunction {
// src: RTTI

typedef NiObject* (*CreateFunction)();

struct CreatorItem
{
    CreatorItem* pNext;
    const char* pKey;
    CreateFunction pfnCreate;
};

class CreatorMap
{
public:
    virtual ~CreatorMap();
    // src: PC_PDB_2019 0x141bbe910
    virtual uint32_t KeyToHashIndex(const char* apKey) const;
    // src: PC_PDB_2019 0x141bbe8a0
    virtual bool IsKeysEqual(const char* apKey1, const char* apKey2) const;

    // src: PC_PDB_2019 0x141bbe5c0
    bool GetAt(const char* apKey, CreateFunction& arValue) const
    {
        uint32_t uiIndex = KeyToHashIndex(apKey);
        CreatorItem* pItem = ppHashTable[uiIndex];
        while (pItem)
        {
            if (IsKeysEqual(apKey, pItem->pKey))
            {
                arValue = pItem->pfnCreate;
                return true;
            }
            pItem = pItem->pNext;
        }
        return false;
    }

    uint32_t uiHashSize;
    CreatorItem** ppHashTable;
};

extern CreatorMap* NiStream_ms_pkLoaders;

// src: RTTI
class BSStream
{
public:
    static NiObject* (*GetCreatorFunction(const char* apObjectName))();
};

// src: PC_PDB_2019 0x141ce0420
NiObject* (*BSStream::GetCreatorFunction(const char* apObjectName))()
{
    CreateFunction pfnCreate = 0;
    NiStream_ms_pkLoaders->GetAt(apObjectName, pfnCreate);
    return pfnCreate;
}
}   // namespace ns_BSStream_GetCreatorFunction

// @f4 0x141ce04b0  bsmain/BSStream.cpp:74
namespace ns_BSStream_InitLoaders {
class NiObject;
class NiStream;
typedef NiObject* (*ObjectFactory)(NiStream&);
extern __declspec(thread) unsigned int etMemContextS;
void NiStream_RegisterLoader(const char* typeName, ObjectFactory factory);

NiObject* CreateNS_BSReference_Create(NiStream&);
NiObject* CreateNS_BSNodeReferences_Create(NiStream&);
NiObject* CreateNS_BSBound_Create(NiStream&);
NiObject* CreateNS_BSXFlags_Create(NiStream&);
NiObject* CreateNS_BSWindModifier_Create(NiStream&);
NiObject* CreateNS_BSParentVelocityModifier_Create(NiStream&);
NiObject* BSFurnitureMarkerNode_CreateObject(NiStream&);
NiObject* CreateNS_BSInvMarker_Create(NiStream&);
NiObject* CreateNS_BSPSysArrayEmitter_Create(NiStream&);
NiObject* CreateNS_BSWArray_Create(NiStream&);
NiObject* CreateNS_BSDamageStage_Create(NiStream&);
NiObject* CreateNS_BSBlastNode_Create(NiStream&);
NiObject* CreateNS_BSValueNode_Create(NiStream&);
NiObject* CreateNS_BSPSysMultiTargetEmitterCtlr_Create(NiStream&);
NiObject* CreateNS_BSMasterParticleSystem_Create(NiStream&);
NiObject* CreateNS_BSMultiBound_Create(NiStream&);
NiObject* CreateNS_BSMultiBoundNode_Create(NiStream&);
NiObject* CreateNS_BSMultiBoundAABB_Create(NiStream&);
NiObject* CreateNS_BSMultiBoundOBB_Create(NiStream&);
NiObject* CreateNS_BSMultiBoundCapsule_Create(NiStream&);
NiObject* CreateNS_BSMultiBoundSphere_Create(NiStream&);
NiObject* CreateNS_BSDebrisNode_Create(NiStream&);
NiObject* CreateNS_BSPSysStripUpdateModifier_Create(NiStream&);
NiObject* CreateNS_BSPSysSubTexModifier_Create(NiStream&);
NiObject* CreateNS_BSPSysScaleModifier_Create(NiStream&);
NiObject* CreateNS_BSBoneLODExtraData_Create(NiStream&);
NiObject* CreateNS_BSBehaviorGraphExtraData_Create(NiStream&);
NiObject* CreateNS_BSProceduralLightningController_Create(NiStream&);
NiObject* CreateNS_BSLagBoneController_Create(NiStream&);
NiObject* CreateNS_BSNonUniformScaleExtraData_Create(NiStream&);
NiObject* CreateNS_BSSubIndexTriShape_Create(NiStream&);
NiObject* CreateNS_BSCombinedTriShape_Create(NiStream&);
NiObject* CreateNS_BSDistantObjectInstanceDataBlock_Create(NiStream&);

// src: reasoned from the BS class names registered with their factories.
void RegisterBethesdaSceneObjectFactories()
{
    const unsigned int previous = etMemContextS;
    etMemContextS = 9;

    NiStream_RegisterLoader("BSReference", CreateNS_BSReference_Create);
    NiStream_RegisterLoader("BSNodeReferences", CreateNS_BSNodeReferences_Create);
    NiStream_RegisterLoader("BSBound", CreateNS_BSBound_Create);
    NiStream_RegisterLoader("BSXFlags", CreateNS_BSXFlags_Create);
    NiStream_RegisterLoader("BSWindModifier", CreateNS_BSWindModifier_Create);
    NiStream_RegisterLoader("BSParentVelocityModifier", CreateNS_BSParentVelocityModifier_Create);
    NiStream_RegisterLoader("BSFurnitureMarkerNode", BSFurnitureMarkerNode_CreateObject);
    NiStream_RegisterLoader("BSInvMarker", CreateNS_BSInvMarker_Create);
    NiStream_RegisterLoader("BSPSysArrayEmitter", CreateNS_BSPSysArrayEmitter_Create);
    NiStream_RegisterLoader("BSWArray", CreateNS_BSWArray_Create);
    NiStream_RegisterLoader("BSDamageStage", CreateNS_BSDamageStage_Create);
    NiStream_RegisterLoader("BSBlastNode", CreateNS_BSBlastNode_Create);
    NiStream_RegisterLoader("BSValueNode", CreateNS_BSValueNode_Create);
    NiStream_RegisterLoader("BSPSysMultiTargetEmitterCtlr", CreateNS_BSPSysMultiTargetEmitterCtlr_Create);
    NiStream_RegisterLoader("BSMasterParticleSystem", CreateNS_BSMasterParticleSystem_Create);
    NiStream_RegisterLoader("BSMultiBound", CreateNS_BSMultiBound_Create);
    NiStream_RegisterLoader("BSMultiBoundNode", CreateNS_BSMultiBoundNode_Create);
    NiStream_RegisterLoader("BSMultiBoundAABB", CreateNS_BSMultiBoundAABB_Create);
    NiStream_RegisterLoader("BSMultiBoundOBB", CreateNS_BSMultiBoundOBB_Create);
    NiStream_RegisterLoader("BSMultiBoundCapsule", CreateNS_BSMultiBoundCapsule_Create);
    NiStream_RegisterLoader("BSMultiBoundSphere", CreateNS_BSMultiBoundSphere_Create);
    NiStream_RegisterLoader("BSDebrisNode", CreateNS_BSDebrisNode_Create);
    NiStream_RegisterLoader("BSPSysStripUpdateModifier", CreateNS_BSPSysStripUpdateModifier_Create);
    NiStream_RegisterLoader("BSPSysSubTexModifier", CreateNS_BSPSysSubTexModifier_Create);
    NiStream_RegisterLoader("BSPSysScaleModifier", CreateNS_BSPSysScaleModifier_Create);
    NiStream_RegisterLoader("BSBoneLODExtraData", CreateNS_BSBoneLODExtraData_Create);
    NiStream_RegisterLoader("BSBehaviorGraphExtraData", CreateNS_BSBehaviorGraphExtraData_Create);
    NiStream_RegisterLoader("BSProceduralLightningController", CreateNS_BSProceduralLightningController_Create);
    NiStream_RegisterLoader("BSLagBoneController", CreateNS_BSLagBoneController_Create);
    NiStream_RegisterLoader("BSNonUniformScaleExtraData", CreateNS_BSNonUniformScaleExtraData_Create);
    NiStream_RegisterLoader("BSSubIndexTriShape", CreateNS_BSSubIndexTriShape_Create);
    NiStream_RegisterLoader("BSCombinedTriShape", CreateNS_BSCombinedTriShape_Create);
    NiStream_RegisterLoader("BSDistantObjectInstanceDataBlock", CreateNS_BSDistantObjectInstanceDataBlock_Create);

    etMemContextS = previous;
}
}   // namespace ns_BSStream_InitLoaders

// @f4 0x141ce0770  bsmain/BSStream.cpp:248
namespace ns_BSStream_LoadStream {
struct NiRTTI {
    const char* name;      // src: PDB 1.10.155
    const NiRTTI* base;    // src: PDB 1.10.155
};
extern const NiRTTI NiObjectNET_ms_RTTI;

struct NiObject;
struct BSStream;

struct StreamObjectMethods {
    void* saved0[2];
    const NiRTTI* (*GetRTTI)(const NiObject*);
    void* saved3[24];
    void (*LoadObjects)(NiObject*, BSStream*);
    void (*LinkObjects)(NiObject*, BSStream*);
    void* saved29[4];
    void (*PostLinkObjects)(NiObject*, BSStream*);
};

struct NiObject {
    const StreamObjectMethods* methods;
    unsigned char reserved[8];
    const void* name;
};

struct StreamMethods {
    void* saved0[12];
    bool (*Begin)(BSStream*);
    void* saved13[4];
    void (*CompleteLoading)(BSStream*);
};

// src: PDB 1.10.155  (BSStream : NiStream)
struct BSStream {
    bool LoadStream() throw();  // src: PC_PDB_2019 0x141ce0770

    const StreamMethods* methods;
    unsigned char preObjects[0x318];
    NiObject** objects;
    uint32_t objectCount;
    unsigned char progressState[0xac];
    uint32_t loadIndex;
    uint32_t linkIndex;
    uint32_t postLinkIndex;
    unsigned char afterIndices[0x314];
    void* pObjectRefMap;
};

bool NiStream_LoadStream(BSStream*) throw();
void NiStream_RemoveAllObjects(BSStream*) throw();
bool NiStream_LoadRTTI(BSStream*) throw();
void NiStream_LoadObjectGroups(BSStream*) throw();
void NiStream_SetSelectiveUpdateFlagsForOldVersions(BSStream*) throw();
void NiStream_FreeLoadData(BSStream*) throw();
const char* BSFixedString_QString(const void*) throw();
NiObject* BSStream_GetObjectReference(BSStream*, const char*) throw();

static __forceinline bool IsNamedObject(NiObject* object) throw()
{
    for (const NiRTTI* type = object->methods->GetRTTI(object); type != nullptr; type = type->base) {
        if (type == &NiObjectNET_ms_RTTI)
            return true;
    }
    return false;
}

bool BSStream::LoadStream() throw()
{
    if (pObjectRefMap != nullptr) {
        if (!methods->Begin(this))
            return false;

        linkIndex = 0;
        postLinkIndex = 0;
        loadIndex = 0;
        NiStream_RemoveAllObjects(this);
        if (!NiStream_LoadRTTI(this))
            return false;
        NiStream_LoadObjectGroups(this);

        unsigned int count = objectCount;
        for (; loadIndex < count; ++loadIndex) {
            NiObject* object = objects[loadIndex];
            object->methods->LoadObjects(object, this);
        }
        methods->CompleteLoading(this);

        for (; linkIndex < count; ++linkIndex) {
            NiObject* object = objects[linkIndex];
            if (object != nullptr) {
                NiObject* named = IsNamedObject(object) ? object : nullptr;
                if (named != nullptr && BSStream_GetObjectReference(this, BSFixedString_QString(&named->name)) != nullptr)
                    continue;
            }
            object->methods->LinkObjects(object, this);
        }
        for (; postLinkIndex < count; ++postLinkIndex) {
            NiObject* object = objects[postLinkIndex];
            if (object != nullptr) {
                NiObject* named = IsNamedObject(object) ? object : nullptr;
                if (named != nullptr && BSStream_GetObjectReference(this, BSFixedString_QString(&named->name)) != nullptr)
                    continue;
            }
            object->methods->PostLinkObjects(object, this);
        }

        NiStream_SetSelectiveUpdateFlagsForOldVersions(this);
        NiStream_FreeLoadData(this);
        return true;
    }
    return NiStream_LoadStream(this);
}
}   // namespace ns_BSStream_LoadStream

// @f4 0x141ce0aa0  bsmain/BSStream.cpp:493
namespace ns_BSStream_LoadShaderTextures {
struct NiRefObject
{
    virtual void Dummy0();
    virtual void DeleteThis() throw();
    volatile long count;            // 0x08
};

struct Request
{
    char data[0x110];
};

struct Source;

extern Source* scpSuffixes[];     // null-terminated

void BSStream_GetModifiedTextureFilename(Request* request, void* context, Source* source) throw();
void BSTextureDB_Demand(Request* request, NiRefObject** result, bool a, uint64_t b, uint32_t c, bool d, bool e, bool f) throw();

void BSStream_LoadShaderTextures(void* unused, void* apcName, void* unused2)
{
    for (Source** it = scpSuffixes; *it; ++it)
    {
        Request cDestName;
        BSStream_GetModifiedTextureFilename(&cDestName, apcName, *it);
        NiRefObject* sptexture = 0;
        BSTextureDB_Demand(&cDestName, &sptexture, true, 0, 0, false, false, true);
        NiRefObject* object = sptexture;
        if (object && _InterlockedDecrement(&object->count) == 0)
            object->DeleteThis();
    }
}
}   // namespace ns_BSStream_LoadShaderTextures

// @f4 0x141ce0b60  bsmain/BSStream.cpp:555
namespace ns_BSStream_GetModifiedTextureFilename {
class BSStream
{
protected:
    // src: PC_PDB_2019 0x141ce0b60
    static void GetModifiedTextureFilename(char* out, const char* path, const char* suffix);
};

// src: PC_PDB_2019 0x141ce0b60
void BSStream::GetModifiedTextureFilename(char* apDstFileName, const char* apSrcFileName, const char* apPostfix)
{
    char psrcfilename[0x104];
    strcpy_s(psrcfilename, 0x104, apSrcFileName);
    apDstFileName[0] = 0;

    char* dot = strrchr(psrcfilename, '.');
    char* slash = strrchr(psrcfilename, '\\');
    char* underscore = strrchr(psrcfilename, '_');
    if (slash && underscore && underscore < slash)
        underscore = 0;

    if (dot) {
        char pext[0xa];
        strcpy_s(pext, 0xa, dot);
        if (underscore)
            *underscore = 0;
        *dot = 0;

        if (psrcfilename[0] == '\\' || psrcfilename[1] == ':' || _strnicmp(psrcfilename, "data", 4) == 0) {
            strcpy_s(apDstFileName, 0x104, psrcfilename);
        } else {
            strcpy_s(apDstFileName, 0x104, "DATA\\");
            strcat_s(apDstFileName, 0x104, psrcfilename);
        }
        strcat_s(apDstFileName, 0x104, apPostfix);
        strcat_s(apDstFileName, 0x104, pext);
    }
}
}   // namespace ns_BSStream_GetModifiedTextureFilename

// @f4 0x141ce0cd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSStream_lambda_a599df83_operator_call {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    ResourcePriorityQueue& GetPriorityQueue()
    {
        const size_t priorityQueueOffset = 0x200;
        return *reinterpret_cast<ResourcePriorityQueue*>(reinterpret_cast<char*>(this) + priorityQueueOffset);
    }
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;

    bool BSStream_lambda_a599df83_operator_call(Resource* const& entry) const;
};

bool SetResourcePriority::BSStream_lambda_a599df83_operator_call(Resource* const& aHandle) const
{
    Resource* resource = aHandle;
    if (resource)
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->GetPriorityQueue(), resource, priority);
    return false;
}
}   // namespace ns_BSStream_lambda_a599df83_operator_call

// @f4 0x141ce0d60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSStream_lambda_e53af82e_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSStream_lambda_e53af82e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSStream_lambda_e53af82e_operator_call

// @f4 0x141ce0d80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSStream_lambda_e53af82e_helper_func_cdecl {
struct Manager {
    void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* item);
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

// Hands the item to the manager; always returns true.
bool BSStream_lambda_e53af82e_helper_func_cdecl(void* aHandle)
{
    BSTSingletonSDMBase_pinstanceS_BSTextureDB->BSResource_EntryDB_BSTextureDB_DBTraits_Force(aHandle);
    return true;
}
}   // namespace ns_BSStream_lambda_e53af82e_helper_func_cdecl

// @f4 0x141ce0db0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_char {

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_char

// @f4 0x141ce0e90  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, void** aKey, void** aValue)
{
    HashEntry* found = 0;
    if (apTable != 0) {
        HashEntry* entry = &apTable[(table->bucketCount - 1) & auiHashValue];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *aKey;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *aValue = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream

// @f4 0x141ce0f00  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream {
// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; QString 0x141b41fe0)
class BSFixedString
{
public:
    const char* QString() const throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does

    void* pData;
};



// src: PC_PDB_2019 (NiObjectNET: the object's name at +0x10)
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;                 // 0x10
    NiTimeController* m_spControllers;     // 0x18
    NiExtraDataContainer* pExtra;          // 0x20
};

namespace BSCRC32
{
enum ForceCaseMode
{
    FORCE_NONE
};
unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apData, ForceCaseMode aeMode, unsigned int auiLength);   // the map spells the pointer __restrict
}

// src: PC_PDB_2019 (BSStreamObjectRefMap::KVSPol: the entry's key is its object's name)
class BSStreamObjectRefMap
{
public:
    struct KVSPol
    {
    };
};


// An object reference map entry: the key is the object's name string (24 bytes: key, value, next).
template <>
struct BSTScatterTableEntry<const char*, NiObjectNET*, BSStreamObjectRefMap::KVSPol>
{
    BSTScatterTableEntry(const char* const&, NiObjectNET* apValue, BSTScatterTableEntry* apNext)
        : key(apValue->m_kName.QString()), value(apValue), pNext(apNext)
    {
    }

    const char* key;
    NiObjectNET* value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, BSCRC32::FORCE_NONE, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<const char*, NiObjectNET*, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<const char*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const char*, NiObjectNET*, BSStreamObjectRefMap::KVSPol> >, 8>
    ObjectRefMapTraits_t;
typedef BSTScatterTableKernel<ObjectRefMapTraits_t> ObjectRefMapKernel_t;

// src: PC_PDB_2019 0x141ce0f00
template bool ObjectRefMapKernel_t::SetAt<ObjectRefMapKernel_t::NoOpPreviousValueFunctor>(
    ObjectRefMapKernel_t::Entry* apTable, unsigned int auiHashValue, const ObjectRefMapKernel_t::Key& aKey, const ObjectRefMapKernel_t::Value& aValue, ObjectRefMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream

// @f4 0x141ce1060  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_char_NiObjectNET_BSStream {
struct Owner {
    uint8_t unk00[0x20];
    void* unk20;
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, void* source, uint32_t zero1, uint32_t zero2);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream(Owner* owner, void* unk20, uint32_t count, void* source, void* arg1, void* arg2);
void BSTScatterTableBase_Rehash_NiObjectNET(Owner* owner);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_char_NiObjectNET_BSStream(Owner* owner, void* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t count;
    uint32_t* out = &count;
    BSCRC32_GenerateCRC_char_ForceCaseMode(out, *(void**)aKey, BSCRC32::FORCE_CASE_NONE, 0);

    const uint32_t total = count;
    void* unk = owner->unk20;
    bool ok = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream(owner, unk, total, aKey, aValue, arPreviousValue);

    for (;;)
    {
        if (ok)
            return;

        BSTScatterTableBase_Rehash_NiObjectNET(owner);
        ok = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream(owner, owner->unk20, total, aKey, aValue, arPreviousValue);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_char_NiObjectNET_BSStream

// @f4 0x141ce1100  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_char_NiObjectNET_BSStreamObjectRefMap_KVSPol_ctor {
struct NiObjectNET
{
    uint8_t unk00[0x10];
    uint8_t name[8]; // 0x10
};

void* BSFixedString_QString(const void* name);

struct Entry
{
    Entry* BSTScatterTableEntry_char_NiObjectNET_BSStreamObjectRefMap_KVSPol_ctor(void* owner, void* unused, NiObjectNET* source); // constructor

    void*             name;   // 0x00
    NiObjectNET* source; // 0x08
    void*             owner;  // 0x10
};

Entry* Entry::BSTScatterTableEntry_char_NiObjectNET_BSStreamObjectRefMap_KVSPol_ctor(void* apNext, void* aKey, NiObjectNET* aValue)
{
    name = BSFixedString_QString(aValue->name);
    source = aValue;
    owner = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_char_NiObjectNET_BSStreamObjectRefMap_KVSPol_ctor

// @f4 0x141ce1150  bsmain/BSStream.h:88
namespace ns_BSStreamObjectRefMap_KVSPol_char_NiObjectNET_ctor {
// Resolves the value stored in the sub-object.  src: reasoned name
extern "C" void* BSFixedString_QString(void* aSub);

// The owner of the sub-object.  src: reasoned name
struct NiObjectNET
{
    char pad000[0x10];
    char m_sub[0x10];  // 0x10
};

// The two-word result.  src: reasoned name
struct Result
{
    void* m_p0;  // 0x00
    void* m_p8;  // 0x08
};

// Resolves the value and fills the result.
// src: reasoned name
Result* BSStreamObjectRefMap_KVSPol_char_NiObjectNET_ctor(Result* result, void* a2, NiObjectNET* aValue)
{
    void* value = BSFixedString_QString(aValue->m_sub);
    result->m_p0 = value;
    result->m_p8 = aValue;
    return result;
}
}   // namespace ns_BSStreamObjectRefMap_KVSPol_char_NiObjectNET_ctor

// @f4 0x141ce1190  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_ctor {
// NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> (Gamebryo array of 8-byte NiAVObject* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> (src: RTTI)
extern const void* const NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>>(maxSize, growBy)
NiTArray_NiAVObject* ConstructNiTArray_NiAVObject(NiTArray_NiAVObject* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_ctor

// @f4 0x141ce11e0  gamebryo/corelibs/nimain/NiTArray.inl:471
namespace ns_NiTPrimitiveArray_NiAVObject_ctor {
// NiTPrimitiveArray<NiAVObject*>, a NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> base and of NiTPrimitiveArray<NiAVObject*> (src: RTTI)
extern const void* const NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable[];
extern const void* const NiTPrimitiveArray_NiAVObject_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<NiAVObject*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_NiAVObject* ConstructNiTPrimitiveArray_NiAVObject(NiTPrimitiveArray_NiAVObject* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = NiTPrimitiveArray_NiAVObject_vftable;
    return array;
}
}   // namespace ns_NiTPrimitiveArray_NiAVObject_ctor

// @f4 0x141ce1250  bsmain/BSReference.h:87
namespace ns_BSNodeReferences_ctor {
struct NiAVObject;
struct BSNodeReferences;

extern const void* const BSNodeReferences_vftable[];
extern const void* const NiTPrimitiveArray_NiAVObject_vftable[];
void NiObject_ctor(BSNodeReferences* references);

struct NodeArray
{
    const void* dispatch;
    NiAVObject** nodes;
    uint16_t capacity;
    uint16_t endIndex;
    uint16_t count;
    uint16_t growth;

    void Initialize()
    {
        dispatch = NiTPrimitiveArray_NiAVObject_vftable;
        capacity = 0;
        endIndex = 0;
        count = 0;
        growth = 1;
        nodes = 0;
    }
};

struct BSNodeReferences
{
    const void* dispatch;
    uint32_t m_uiRefCount;
    NodeArray array;

    BSNodeReferences* BSNodeReferences_ctor();
};

BSNodeReferences* BSNodeReferences::BSNodeReferences_ctor()
{
    NiObject_ctor(this);
    dispatch = BSNodeReferences_vftable;
    array.Initialize();
    return this;
}
}   // namespace ns_BSNodeReferences_ctor

// @f4 0x141ce1290  bsmain/BSReference.h:56
namespace ns_BSReference_ctor_char {
struct BSReference;

struct BSReference
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 pName;
};

extern void* BSReference_vftable[];
void NiObject_ctor();
void BSReference_SetName(BSReference*, unsigned __int64);

BSReference* BSReference_ctor_char(BSReference* apThis, unsigned __int64 apName)
{
	NiObject_ctor();
	apThis->pVtable = BSReference_vftable;
	apThis->pName = 0;
	BSReference_SetName(apThis, apName);
	return apThis;
}
}   // namespace ns_BSReference_ctor_char

// @f4 0x141ce1330  bsmain/BSReference.h:89
namespace ns_BSNodeReferences_dtor {
extern void NiFree_NiMemoryDefines(void* memory);
extern long NiRefObject_ms_uiObjects;

extern void* BSNodeReferences_vftable;
extern void* NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable;
extern void* NiRefObject_vftable;

struct BSNodeReferences {
    void* vtable;
    uint8_t unk08[0x8];
    void* arrayVtable;
    void** RefNodeA_m_pBase;
    uint16_t RefNodeA_m_usMaxSize;
    uint16_t RefNodeA_m_usSize;
    uint16_t RefNodeA_m_usESize;
};

void BSNodeReferences_dtor(BSNodeReferences* object)
{
    object->vtable = &BSNodeReferences_vftable;

    uint16_t index = 0;
    while (index < object->RefNodeA_m_usSize) {
        object->RefNodeA_m_pBase[index] = 0;
        ++index;
    }

    (&object->RefNodeA_m_usSize)[0] = 0;
    object->RefNodeA_m_usESize = 0;

    void** array = object->RefNodeA_m_pBase;
    object->arrayVtable = &NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable;
    NiFree_NiMemoryDefines(array);

    object->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSNodeReferences_dtor

// @f4 0x141ce13a0  bsmain/BSReference.h:59
namespace ns_BSReference_dtor {
extern "C" void* BSReference_vftable;
extern "C" void* NiRefObject_vftable;
extern "C" void BSReference_SetName(void* self, int32_t arg);
extern "C" volatile long NiRefObject_ms_uiObjects;

extern "C" void BSReference_dtor(void* self)
{
    *reinterpret_cast<void**>(self) = &BSReference_vftable;
    BSReference_SetName(self, 0);
    *reinterpret_cast<void**>(self) = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSReference_dtor

// @f4 0x141ce13e0  bssystem/BSTSmartPointer.h:175
class DispatchInterface_21 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t BSTSmartPointer_NiBinaryStream_BSTSmartPointerAutoPtr_operator_assign(uint64_t self, uint64_t apRhs)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    if (apRhs == value1) {
        return self;
    }
    *reinterpret_cast<uint64_t*>(self) = apRhs;
    if (value1 == 0) {
        return self;
    }
    reinterpret_cast<DispatchInterface_21*>(value1)->Invoke(1);
    return self;
}

// @f4 0x141ce1410  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSNodeReferences_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSNodeReferences_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSNodeReferences_operator_assign

// @f4 0x141ce1450  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSReference_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSReference_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSReference_operator_assign

// @f4 0x141ce1500
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable[];
void NiFree_NiMemoryDefines(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x141ce1570
namespace ns_NiTPrimitiveArray_NiAVObject_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable[];
void NiFree_NiMemoryDefines(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTPrimitiveArray_NiAVObject_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTPrimitiveArray_NiAVObject_scalar_deleting_dtor

// @f4 0x141ce15e0
namespace ns_BSNodeReferences_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSNodeReferences_dtor(void*, int);

void* BSNodeReferences_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSNodeReferences_dtor(apArg1, apArg2);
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
}   // namespace ns_BSNodeReferences_scalar_deleting_dtor

// @f4 0x141ce1640
namespace ns_BSReference_scalar_deleting_dtor {
struct BSReference;

struct BSReference
{
    void* m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char BSReference_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, BSReference*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSReference_SetName(BSReference*, int);

BSReference* BSReference_scalar_deleting_dtor(BSReference* apArg1, int apArg2)
{
    apArg1->m0 = BSReference_vftable;
    BSReference_SetName(apArg1, 0);
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace ns_BSReference_scalar_deleting_dtor

// @f4 0x141ce16f0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_NiObjectNET {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_NiObjectNET(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NiObjectNET

// @f4 0x141ce1760  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_NiObjectNET {
void* BSFixedString_QString(void* object);

struct PairHolder
{
    void* unk00;
    void* unk08;
    void* unk10;
};

void BSTScatterTableKernel_ConstructEntry_NiObjectNET(PairHolder* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    void* object = *aValue;
    void* result = BSFixedString_QString((char*)object + 0x10);
    apEntry->unk08 = object;
    apEntry->unk10 = apNext;
    apEntry->unk00 = result;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_NiObjectNET

// @f4 0x141ce17d0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream_2

// @f4 0x141ce1830  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiObjectNET {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint64_t key;       // 0x00
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t m_next;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, uint64_t key, uint32_t seed, uint32_t flags);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_NiObjectNET(HashTable* table, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, *aKey, BSCRC32::FORCE_CASE_NONE, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiObjectNET

// @f4 0x141ce18d0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiObjectNET {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_NiObjectNET(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_NiObjectNET(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiObjectNET

// @f4 0x141ce1930  bsmain/BSStream.h:280
namespace ns_BSStream_GetObjectReference {
struct Entry
{
    const char* key;                  // 0x00
    void* value;                      // 0x08
    Entry* next;            // 0x10: null when the slot is empty
};

struct Table
{
    uint32_t pad00;
    uint32_t pad04;
    uint32_t pad08;
    uint32_t capacity;                // 0x0c
    uint64_t pad10;
    Entry* sentinel;        // 0x18
    uint64_t pad20;
    Entry* entries;         // 0x28
};

struct BSStream
{
    char pad[0x6f8];
    Table* pObjectRefMap;           // 0x6f8

    void* BSStream_GetObjectReference(const char* key);
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const char* text, uint32_t a, uint32_t b) throw();

static Entry* Find(Table* table, uint32_t hash, const char* key)
{
    Entry* result = 0;
    if (table->entries)
    {
        Entry* entry = &table->entries[hash & (table->capacity - 1)];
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
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

void* BSStream::BSStream_GetObjectReference(const char* apString)
{
    void* result = 0;
    Table* t = pObjectRefMap;
    if (t && apString)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, apString, BSCRC32::FORCE_CASE_NONE, 0);
        Entry* found = Find(t, hash, apString);
        if (found)
            result = found->value;
    }
    return result;
}
}   // namespace ns_BSStream_GetObjectReference

// @f4 0x141ce19e0  bsmain/BSReference.h:81
class NiRTTI;
class BSNodeReferences;
extern const NiRTTI BSNodeReferences_ms_RTTI;

// src: RTTI identifies the receiver of BSNodeReferences_GetRTTI_BSStream. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSNodeReferences_GetRTTI(const BSNodeReferences*)
{
    return &BSNodeReferences_ms_RTTI;
}

// @f4 0x141ce19f0  bsmain/BSReference.h:47
namespace ns_BSReference_GetRTTI {
class NiRTTI;
class BSReference;
extern const NiRTTI BSReference_ms_RTTI;

// src: RTTI identifies the receiver of BSReference_GetRTTI_BSStream. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSReference_GetRTTI(const BSReference*)
{
    return &BSReference_ms_RTTI;
}
}   // namespace ns_BSReference_GetRTTI

// @f4 0x141ce1a00  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_char_Hash {
uint64_t BSCRC32_GenerateCRC_char_ForceCaseMode(uint64_t, uint64_t, uint32_t, uint32_t);

uint32_t BSTScatterTableDefaultHashPolicy_char_Hash(uint64_t self, uint64_t aKey)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(aKey);
    BSCRC32_GenerateCRC_char_ForceCaseMode(reinterpret_cast<uintptr_t>(&outputValue1), value1, BSCRC32::FORCE_CASE_NONE, 0);
    const uint32_t value3 = outputValue1;
    return value3;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_char_Hash

// @f4 0x141ce1a90  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiObjectNET {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* hash, unsigned __int64 key, unsigned int seed, unsigned int flags);

struct Entry_BSTScatterTableBase_Rehash_NiObjectNET
{
    unsigned __int64 key;
    void* value[1];
    Entry_BSTScatterTableBase_Rehash_NiObjectNET* next;
};

struct Table_BSTScatterTableBase_Rehash_NiObjectNET
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_NiObjectNET* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream_2(Table_BSTScatterTableBase_Rehash_NiObjectNET* table, Entry_BSTScatterTableBase_Rehash_NiObjectNET* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_NiObjectNET* source);

void BSTScatterTableBase_Rehash_NiObjectNET(Table_BSTScatterTableBase_Rehash_NiObjectNET* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_NiObjectNET* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_NiObjectNET* entries = (Entry_BSTScatterTableBase_Rehash_NiObjectNET*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_NiObjectNET), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_NiObjectNET* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, e->key, 0, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiObjectNET

// @f4 0x141ce1c00  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_char {
unsigned int BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* hash, const char* name, unsigned int mode, unsigned int seed);
struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;                      // 0x04
    uint32_t free;                          // 0x08
    uint32_t pad0c;
    void* sentinel;                         // 0x10
    void* pad18;
    ScatterTableEntry* entries;    // 0x20
};

struct ExtractFunctor
{
    ExtractFunctor(unsigned long long* v) : pValue(v) {}
    unsigned long long* pValue;
};
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries,
                                   unsigned int hash, const unsigned long long* key, unsigned long long** extract);
// The table's default hash policy: CRC32 of the key string.
inline unsigned int HashKey(const char* key)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, key, BSCRC32::FORCE_CASE_NONE, 0);
    return hash;
}


struct StreamObjectRefMap
{
    uint64_t pad00;
    ScatterTable table;            // 0x08

    bool RemoveAt(const char* const& aKey, NiObjectNET*& aValue);
};

// src: PC_PDB_2019 0x141ce1c00
bool StreamObjectRefMap::RemoveAt(const char* const& aKey, NiObjectNET*& aValue)
{
    ScatterTable* t = &table;
    unsigned int hash = HashKey(aKey);
    unsigned long long* extract = (unsigned long long*)&aValue;
    return ScatterTable_Remove(t, t->entries, hash, (const unsigned long long*)&aKey, &extract);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_char

// @f4 0x141ce1c60  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_char {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_char(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_char(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_char(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_char

// @f4 0x141ce1c90  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_char {
uint64_t BSCRC32_GenerateCRC_char_ForceCaseMode(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BSTScatterTableKernel_ConditionalRemoveAt_char(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t BSTScatterTableBase_RemoveAtImpl_char(uint64_t self, uint64_t aKey, uint64_t aValue)
{
    uint32_t outputValue1;
    uint64_t outputValue2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(aKey);
    BSCRC32_GenerateCRC_char_ForceCaseMode(reinterpret_cast<uintptr_t>(&outputValue1), value1, BSCRC32::FORCE_CASE_NONE, 0);
    const uint32_t value3 = outputValue1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    outputValue2 = aValue;
    const uint64_t callResult2 = BSTScatterTableKernel_ConditionalRemoveAt_char(self, value4, value3, aKey, reinterpret_cast<uintptr_t>(&outputValue2));
    return callResult2;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_char

// @f4 0x141ce1d00  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream_2 {
struct ScatterEntry {
    const char* key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiObjectNET(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* outHash, const char* key, uint32_t len, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert pre-packed string-key scatter table entry without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry* freeSlot = BSTScatterTableKernel_GetNewEntry_NiObjectNET(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&existingHash, bucket->key, 0, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry), bucket, sizeof(ScatterEntry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream_2

// @f4 0x141ce1e60  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_char_NiObjectNET_BSStream_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, void*, int, int);
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_NiObjectNET(void*);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_char_NiObjectNET_BSStream_2(Object2* apArg1, Object* apArg2, void* aValue)
{
    int tmp;
    char tmp2;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, apArg2->m0, 0, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream(apArg1, apArg1->m20, tmp, apArg2, aValue, &tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_NiObjectNET(apArg1);
        } while ((BSTScatterTableKernel_SetAt_BSTScatterTableTraits_char_NiObjectNET_BSStream(apArg1, apArg1->m20, value, apArg2, aValue, &tmp2)) == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_char_NiObjectNET_BSStream_2
