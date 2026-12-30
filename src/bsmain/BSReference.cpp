// Functions of bsmain/BSReference in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <stdlib.h>
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "shared/NiTMallocInterface.h"
#include "fields/BSReference.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"

// @f4 0x141cfb6d0  bsmain/BSReference.cpp:66
// The load stream (virtual 0x48 registers a loaded object).
class BSReference_LoadBinary_Stream
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08();
    virtual void Register(void* object); // 0x48

    void  NiStream_LoadCString(void* id);  // reads a link id
    void* BSStream_GetObjectReference(void* id);  // resolves a link id
};

// Reasoned: a node that loads its base data and a link to another object.
struct BSReference_LoadBinary_Node
{
    void NiObject_LoadBinary(BSReference_LoadBinary_Stream* stream); // the base load
    void BSReference_LoadBinary(BSReference_LoadBinary_Stream* stream);

    uint8_t unk00[0x10];
    void*   link; // 0x10
};

void BSReference_LoadBinary_Node::BSReference_LoadBinary(BSReference_LoadBinary_Stream* stream)
{
    NiObject_LoadBinary(stream);
    stream->NiStream_LoadCString(&link);
    void* object = stream->BSStream_GetObjectReference(link);
    if (object)
        stream->Register(object);
}

// @f4 0x141cfb720  bsmain/BSReference.cpp:95
class BSReference;

void BSReference_LinkObject(BSReference*)
{
}

// @f4 0x141cfb730  bsmain/BSReference.cpp:104
class BSReference;

bool BSReference_RegisterStreamables(const BSReference*)
{
    return true;
}

// @f4 0x141cfb740  bsmain/BSReference.cpp:113
extern "C" {
    void NiObject_SaveBinary(void* param);
    void NiStream_SaveCString(void* param1, void* param2);
}

void BSReference_SaveBinary(void* self, void* arStream) {
    NiObject_SaveBinary(self);
    void* arg_rdx = *(void* *)&((fields::BSReference *)self)->pName;
    NiStream_SaveCString(arStream, arg_rdx);
}

// @f4 0x141cfb780  bsmain/BSReference.cpp:128
uint64_t NiObject_IsEqual();

bool BSReference_IsEqual(uint64_t self, uint64_t apObject)
{
    const uint64_t callResult1 = NiObject_IsEqual();
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        if (!(value2 == 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(apObject + 0x10);
            if (!(value3 == 0)) {
                const uint32_t callResult2 = static_cast<uint32_t>(_stricmp(reinterpret_cast<const char*>(value2), reinterpret_cast<const char*>(value3)));
                return callResult2 == 0;
            }
            return static_cast<bool>(0);
        }
        return static_cast<bool>(0);
    }
    return static_cast<bool>(0);
}

// @f4 0x141cfb7e0  bsmain/BSReference.cpp:51
namespace ns_BSReference_CreateObject {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class RefBase_NiObject_ctor
{
public:
    RefBase_NiObject_ctor() throw();
    virtual ~RefBase_NiObject_ctor();
    char pad08[0x10 - 0x8];
};

class BSReference : public RefBase_NiObject_ctor
{
public:
    BSReference() throw() : target(0) {}
    virtual ~BSReference();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    static BSReference* BSReference_CreateObject();

    void* target;       // 0x10
};

BSReference* BSReference::BSReference_CreateObject()
{
    return new BSReference();
}
}   // namespace ns_BSReference_CreateObject

// @f4 0x141cfb850  bsmain/BSReference.cpp:32
namespace ns_BSReference_SetName {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct BSReference {
    void BSReference_SetName(const char* text);

    uint8_t unk00[0x10];
    char* pName;
};

// Replaces the block's name with a heap copy of text.
void BSReference::BSReference_SetName(const char* apName) {
    char* old = pName;
    GetMemoryManager().Deallocate(old, false);
    pName = 0;
    if (apName) {
        size_t length = strlen(apName);
        pName = static_cast<char*>(GetMemoryManager().Allocate(length + 1, 0, false));
        if (pName) {
            strcpy_s(pName, length + 1, apName);
        }
    }
}
}   // namespace ns_BSReference_SetName

// @f4 0x141cfb920  bsmain/BSReference.cpp:163
void NiObject_LoadBinary(void*, void*);
void NiStream_ReadMultipleLinkIDs(void*);

void BSNodeReferences_LoadBinary(void* apArg1, void* apArg2)
{
    NiObject_LoadBinary(apArg1, apArg2);
    NiStream_ReadMultipleLinkIDs(apArg2);
}

// @f4 0x141cfb950  bsmain/BSReference.cpp:179
namespace ns_BSNodeReferences_LinkObject {
struct ObjectStream;
struct SceneObject;
struct SceneNode;

typedef void (*AttachChild)(SceneNode* node, SceneObject* child, bool firstAvailable);

struct SceneNode
{
    const AttachChild* dispatch;
};

struct NodeReferenceStorage
{
    void* entries;
    uint32_t size;
    uint32_t capacity;
};

struct BSNodeReferences
{
    void* dispatch;
    uint32_t m_uiRefCount;
    NodeReferenceStorage RefNodeA;

    void BSNodeReferences_LinkObject(ObjectStream* stream);
};

void NiObject_LinkObject(BSNodeReferences* references, ObjectStream* stream);
uint32_t NiStream_GetNumberOfLinkIDs(ObjectStream* stream);
void NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetSize(NodeReferenceStorage* references, uint32_t count);
void* NiStream_GetObjectFromLinkID(ObjectStream* stream);

void BSNodeReferences::BSNodeReferences_LinkObject(ObjectStream* arStream)
{
    NiObject_LinkObject(this, arStream);
    const uint32_t linkCount = NiStream_GetNumberOfLinkIDs(arStream);
    if (linkCount)
    {
        NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetSize(&RefNodeA, linkCount);
        const uint32_t pairs = linkCount >> 1;
        if (pairs)
        {
            size_t pairCount = pairs;
            do
            {
                SceneNode* node = static_cast<SceneNode*>(NiStream_GetObjectFromLinkID(arStream));
                SceneObject* child = static_cast<SceneObject*>(NiStream_GetObjectFromLinkID(arStream));
                if (node && child)
                    node->dispatch[58](node, child, false);
            } while (--pairCount);
        }
    }
}
}   // namespace ns_BSNodeReferences_LinkObject

// @f4 0x141cfb9e0  bsmain/BSReference.cpp:211
void NiObject_RegisterStreamables();

void BSNodeReferences_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141cfb9f0  bsmain/BSReference.cpp:220
namespace ns_BSNodeReferences_SaveBinary {
class NiObject;

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void V08(); virtual void Seek(); virtual void GetPosition(); virtual void GetBufferInfo(); virtual void DoRead();
    virtual uint64_t Write(const void* apBuffer, uint32_t auiBytes);

    uint64_t uiAbsoluteCurrentPos;
};

class NiStream {
public:
    virtual ~NiStream();
    virtual void V08(); virtual void V10(); virtual void V18(); virtual void V20(); virtual void V28();
    virtual void V30(); virtual void RegisterFixedString(); virtual void RegisterSaveObject(); virtual void ChangeObject(); virtual void GetLinkIDFromObject();
    virtual void SaveLinkID(const NiObject* apObject);

    unsigned char pad008[0x398];
    NiBinaryStream* pOstr;
};

class NiObject {
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& arStream);
    unsigned char pad08[0x8];
};

struct NiAVObject : public NiObject {
    unsigned char pad10[0x18];
    NiObject* m_pkParent;
};

class BSNodeReferences : public NiObject {
public:
    virtual void SaveBinary(NiStream& arStream);

    void* pUnk10;
    NiAVObject** ppEntries;
    uint32_t uiPad20;
    uint16_t usCount;
};

// src: PC_PDB_2019 0x141cfb9f0
void BSNodeReferences::SaveBinary(NiStream& arStream)
{
    NiObject::SaveBinary(arStream);
    unsigned int uiCount = usCount;
    NiBinaryStream* pOstr = arStream.pOstr;
    unsigned int uiLinks = uiCount * 2;
    pOstr->uiAbsoluteCurrentPos += pOstr->Write(&uiLinks, 4);
    for (unsigned int i = 0; i < uiCount; ++i) {
        NiAVObject* pEntry = ppEntries[i];
        if (pEntry) {
            arStream.SaveLinkID(pEntry->m_pkParent);
            arStream.SaveLinkID(pEntry);
        }
    }
}
}   // namespace ns_BSNodeReferences_SaveBinary

// @f4 0x141cfba90  bsmain/BSReference.cpp:249
class BSNodeReferences;

bool BSNodeReferences_IsEqual(const BSNodeReferences*)
{
    return false;
}

// @f4 0x141cfbaa0  bsmain/BSReference.cpp:151
namespace ns_BSNodeReferences_CreateObject {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

class NiObjectBase_NiObject_ctor {
public:
    NiObjectBase_NiObject_ctor() throw();
    virtual ~NiObjectBase_NiObject_ctor();
    uint32_t refCount;
};


template <class T>
struct NiTPrimitiveArrayFields {
    NiTPrimitiveArrayFields() throw()
    {
        growBy = 0x10000;
        size = 0;
        data = 0;
    }
    T* data;
    uint32_t size;
    uint32_t growBy;
};

template <class T>
class NiTPrimitiveArray : public NiTPrimitiveArrayFields<T> {
public:
    NiTPrimitiveArray() throw() {}
    virtual ~NiTPrimitiveArray();
};

// src: RTTI (class name)
class BSNodeReferences : public NiObjectBase_NiObject_ctor {
public:
    BSNodeReferences() throw() {}
    virtual ~BSNodeReferences();
    NiTPrimitiveArray<NiAVObject*> nodes;
};

BSNodeReferences* BSNodeReferences_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(BSNodeReferences), 0, false);
    if (memory)
        return new (memory) BSNodeReferences;
    return 0;
}
}   // namespace ns_BSNodeReferences_CreateObject

// @f4 0x141cfbb30  bsmain/BSReference.cpp:262
namespace ns_BSNodeReferences_AddParentRef {
struct NiRTTI {
    const char* m_name;
    const NiRTTI* m_base;
};

extern "C" const NiRTTI NiAVObject_ms_RTTI;  // NiAVObject RTTI.

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* type) const {
        for (const NiRTTI* candidate = GetRTTI(); candidate; candidate = candidate->m_base) {
            if (candidate == type)
                return true;
        }
        return false;
    }
};

class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

private:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_extraData;
};

class NiNode;
class NiAVObject : public NiObjectNET {
public:
    NiNode* GetParent() const { return m_pkParent; }

private:
    NiNode* m_pkParent;
};

class NiNode : public NiAVObject {};

class BSStream {
public:
    NiObjectNET* GetObjectReference(const char* name);
};

template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    void SetSize(unsigned int size);

    void SetAtGrow(unsigned int index, const T& element) {
        if (index >= m_usMaxSize)
            SetSize(index + m_usGrowBy);
        if (index >= m_usSize) {
            ++m_usESize;
            m_usSize = static_cast<unsigned short>(index + 1);
        } else if (!m_pBase[index]) {
            ++m_usESize;
        }
        m_pBase[index] = element;
    }

    void Add(const T& element) { SetAtGrow(m_usSize, element); }

private:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class BSNodeReferences : public NiObject {
protected:
    bool AddParentRef(BSStream& stream, NiObject* object);

private:
    NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> m_parentReferences;
};

// src: PC_PDB_2019 0x141cfbb30
bool BSNodeReferences::AddParentRef(BSStream& arStream, NiObject* apObject) {
    if (apObject) {
        NiAVObject* child = apObject->IsKindOf(&NiAVObject_ms_RTTI) ? static_cast<NiAVObject*>(apObject) : nullptr;
        if (child) {
            NiNode* parent = child->GetParent();
            if (parent && arStream.GetObjectReference(parent->GetName().QString())) {
                m_parentReferences.Add(child);
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_BSNodeReferences_AddParentRef

// @f4 0x141cfbc30  bsmain/BSReference.cpp:54
// Same code as 0x14019c020 (matched). Original name unknown.
void BSReference_CreateObject();

void CreateNS_BSReference_Create(void)
{
    BSReference_CreateObject();
    return;
}

// @f4 0x141cfbc40  bsmain/BSReference.cpp:154
// Same code as 0x14019c020 (matched). Original name unknown.
void BSNodeReferences_CreateObject();

void CreateNS_BSNodeReferences_Create(void)
{
    BSNodeReferences_CreateObject();
    return;
}

// @f4 0x141cfbc50  bsmain/BSReference.h:54
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 uiValue;
};
extern void* BSReference_vftable[];
void NiObject_ctor(Object* apThis);

Object* BSReference_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = BSReference_vftable;
	apThis->uiValue = 0;
	return apThis;
}

// @f4 0x141cfbc80  gamebryo/corelibs/nimain/NiTArray.inl:203
namespace ns_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_Add {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetSize(unsigned int capacity);
    void NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetAt(unsigned int index, char*& element);
    unsigned int NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_Add(char*& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_Add(char*& element)
{
    unsigned int index = size;
    if (index >= capacity)
        NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetSize(index + growth);
    NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetAt(index, element);
    return index;
}
}   // namespace ns_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_Add

// @f4 0x141cfbd00  gamebryo/corelibs/nimain/NiTArray.inl:151
namespace ns_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetAt {
// src: New Vegas Pointer-array NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetAt with occupied-entry count reference.
struct PointerArray {
    virtual ~PointerArray();
    char** m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    void NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetAt(unsigned int uiIndex, char* const& element);
};
void PointerArray::NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetAt(unsigned int uiIndex, char* const& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (element != 0)
                m_usESize++;
        }
        else
        {
            if (element != 0)
            {
                if (m_pBase[uiIndex] == 0)
                    m_usESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != 0)
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }
}   // namespace ns_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetAt

// @f4 0x141cfbd70  gamebryo/corelibs/nimain/NiTArray.inl:189
namespace ns_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetAtGrow {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetSize(unsigned int capacity);
    void NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetAt(unsigned int index, char* const& element);
    unsigned int NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetAtGrow(unsigned int index, char* const& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetAtGrow(unsigned int uiIndex, char* const& element)
{
    if (uiIndex >= capacity)
        NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetSize(uiIndex + growth);
    NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetAt(uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetAtGrow

// @f4 0x141cfbdc0  gamebryo/corelibs/nimain/NiTArray.inl:77
namespace ns_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetSize {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);

void NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetSize(PointerArray* array, uint16_t uiMaxSize)
{
    if (uiMaxSize == array->capacity)
        return;

    if (uiMaxSize < array->size)
    {
        for (uint16_t i = uiMaxSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = uiMaxSize;
    }

    void** oldData = array->data;
    array->capacity = uiMaxSize;

    if (uiMaxSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc_uint64(static_cast<size_t>(uiMaxSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_NiMemoryDefines(oldData);
}
}   // namespace ns_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_SetSize

// @f4 0x142af5860  bsmain/BSReference.cpp:25
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSNodeReferences_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNodeReferences type by name.  src: STRING "BSNodeReferences"
void init_BSNodeReferences_ms_RTTI()
{
    NiRTTI_ctor(&BSNodeReferences_ms_RTTI, "BSNodeReferences", &NiObject_ms_RTTI);
}

// @f4 0x142af5880  bsmain/BSReference.cpp:24
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSReference_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSReference type by name.  src: STRING "BSReference"
void init_BSReference_ms_RTTI()
{
    NiRTTI_ctor(&BSReference_ms_RTTI, "BSReference", &NiObject_ms_RTTI);
}
