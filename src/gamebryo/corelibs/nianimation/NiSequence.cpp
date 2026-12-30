// Functions of gamebryo/corelibs/nianimation/NiSequence in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <DirectXMath.h>
#include <stdint.h>
#include <cstdint>
#include "BSTArray.h"
#include "Setting.h"
#include "shared/OwnedRef.h"
#include "shared/NiTMallocInterface.h"
#include "shared/NiTNewInterface.h"
#include "types/NiTextKeyExtraData.h"
#include "types/NiTransformController.h"
#include "types/NiRTTI.h"

// @f4 0x141c44c90  gamebryo/corelibs/nianimation/NiSequence.cpp:155
namespace ns_NiSequence_LoadBinary {
// Layouts from the 1.10.155 PDB (src: PDB 1.10.155).
struct NiStream;

struct NiBinaryStream
{
    virtual ~NiBinaryStream();
    virtual bool GetIsLittleEndian() const;
    virtual void SetIsLittleEndian(bool bLittleEndian);
    virtual void Seek(__int64 iOffset);
    virtual __int64 GetPosition();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes);
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes);

    unsigned __int64 m_uiAbsoluteCurrentPos; // 0x08
};

struct NiTPrimitiveArrayCharPtr
{
    virtual ~NiTPrimitiveArrayCharPtr();
    char** m_pBase;             // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

struct NiStream
{
    char _padStream[0x398];
    NiBinaryStream* m_pkIstr; // 0x398
};

struct NiSequence
{
    char _padNiObject[0x10];                // NiObject base
    char* m_pcName;                         // 0x10
    NiTPrimitiveArrayCharPtr m_kObjectName; // 0x18
    char _padCtrl[0x18];                    // m_kCtrl
    NiTextKeyExtraData* m_spTextKeys;                     // 0x48
    unsigned int m_uiTextKeyReference;      // 0x50

    void LoadBinary(NiStream& kStream);
};

void NiObject_LoadBinary(NiSequence* pThis, NiStream* kStream);                   // NiObject::LoadBinary
void NiStream_LoadCString(NiStream* kStream, char** ppcString);                    // NiStream::LoadCString
void NiStream_ReadLinkID(NiStream* kStream);                                      // NiStream::ReadLinkID
void NiTArray_char_NiTMallocInterface_char_SetSize(NiTPrimitiveArrayCharPtr* pArray, unsigned int uiCount); // NiTArray::SetSize

// NiSequence::LoadBinary (src: PDB 1.10.155)
void NiSequence::LoadBinary(NiStream& kStream)
{
    NiObject_LoadBinary(this, &kStream);

    m_pcName = nullptr;
    NiStream_LoadCString(&kStream, &m_pcName);

    NiBinaryStream* pIstr = kStream.m_pkIstr;
    pIstr->m_uiAbsoluteCurrentPos += pIstr->DoRead(&m_uiTextKeyReference, 4);

    NiStream_ReadLinkID(&kStream);

    unsigned int uiNumKeys;
    pIstr = kStream.m_pkIstr;
    pIstr->m_uiAbsoluteCurrentPos += pIstr->DoRead(&uiNumKeys, 4);

    NiTPrimitiveArrayCharPtr* pArray = &m_kObjectName;
    NiTArray_char_NiTMallocInterface_char_SetSize(pArray, uiNumKeys);

    for (unsigned int i = 0; i < uiNumKeys; ++i)
    {
        char* pcKeyName = nullptr;
        NiStream_LoadCString(&kStream, &pcKeyName);

        if (i >= pArray->m_usSize)
        {
            pArray->m_usSize = (unsigned short)(i + 1);
            if (pcKeyName != nullptr)
                ++pArray->m_usESize;
        }
        else if (pcKeyName != nullptr)
        {
            if (pArray->m_pBase[i] == nullptr)
                ++pArray->m_usESize;
        }
        else if (pArray->m_pBase[i] != nullptr)
        {
            --pArray->m_usESize;
        }
        pArray->m_pBase[i] = pcKeyName;

        NiStream_ReadLinkID(&kStream);
    }
}
}   // namespace ns_NiSequence_LoadBinary

// @f4 0x141c44db0  gamebryo/corelibs/nianimation/NiSequence.cpp:179
namespace ns_NiSequence_LinkObject {
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual __int64 s1();
};

extern unsigned char atexit_NiTArray_tcmp_NiTransformController[];
extern unsigned char NiTArray_tcmp_NiTransformController[];
extern unsigned char NiTArray_local_static_guard_NiTransformController[];
void NiObject_LinkObject();
__int64 NiStream_GetObjectFromLinkID(__int64);
__int64 NiTArray_SetSize_NiTransformController(__int64, int);
void atexit_atonexit(__int64);

void NiSequence_LinkObject(__int64 self, __int64 kStream)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1024;
    __int64 objectFromLinkID;
    __int64 v1038;
    __int64 v1039;
    unsigned int v1053;
    __int64 v1054;
    unsigned int v1055;
    __int64 v1060;
    __int64 v1069;
    unsigned int v1070;
    __int64 v1071;
    unsigned int v1072;
    __int64 v1073;
    __int64 objectFromLinkID2;
    __int64 v1087;
    unsigned int v1088;
    unsigned int v1089;
    __int64 v1090;
    unsigned int v1104;
    unsigned int v1105;
    __int64 v1106;
    __int64 v1108;
    __int64 v1109;
    __int64 v1122;
    __int64 v1123;
    __int64 t4;
    int t6;
    __int64 t8;
    int t10;
    __int64 t18;
    int t20;
    unsigned char t21;
    __int64 t31;
    int t33;
    __int64 t35;
    int t37;
    __int64 t41;
    int t43;
    v1009 = (__int64)((__int64)(kStream));
    v1010 = (__int64)((__int64)(self));
    NiObject_LinkObject();
    v1024 = (__int64)(v1009);
    objectFromLinkID = (__int64)NiStream_GetObjectFromLinkID((__int64)(v1024));
    v1038 = (__int64)(*(__int64*)((char*)(v1010) + 72));
    if (v1038 != objectFromLinkID) {
        if (objectFromLinkID != (__int64)0) {
            t4 = (__int64)((__int64)&*(int*)((char*)(objectFromLinkID) + 8));
            t6 = (int)_InterlockedIncrement((long*)(t4));
        }
        *(__int64*)((char*)(v1010) + 72) = (__int64)(objectFromLinkID);
        if (v1038 != (__int64)0) {
            t8 = (__int64)((__int64)&*(int*)((char*)(v1038) + 8));
            t10 = (int)_InterlockedDecrement((long*)(t8));
            if (t10 == (int)0) {
                v1039 = (__int64)(*(__int64*)((char*)(v1038)));
                ((NiRefObject*)(v1038))->s1();
            }
        }
    }
    v1053 = (unsigned int)(*(unsigned short*)((char*)(v1010) + 42));
    v1054 = (__int64)(v1010 + (__int64)48);
    v1055 = (unsigned int)(v1053);
    v1060 = (__int64)NiTArray_SetSize_NiTransformController((__int64)(v1054), (int)((int)(v1055)));
    v1069 = (unsigned int)((unsigned int)0);
    v1070 = (unsigned int)((unsigned int)(v1069));
    if (v1053 != (unsigned int)0) {
        v1071 = (unsigned int)((unsigned int)(v1069));
        v1072 = (unsigned int)((int)65535);
        do {
            v1073 = (__int64)(v1009);
            objectFromLinkID2 = (__int64)NiStream_GetObjectFromLinkID((__int64)(v1073));
            v1087 = (__int64)(objectFromLinkID2);
            if (objectFromLinkID2 != (__int64)0) {
                t18 = (__int64)((__int64)&*(int*)((char*)(objectFromLinkID2) + 8));
                t20 = (int)_InterlockedIncrement((long*)(t18));
            }
            v1088 = (unsigned int)((int)(*(int*)NiTArray_local_static_guard_NiTransformController));
            t21 = (unsigned char)((unsigned char)(v1088) & (unsigned char)1);
            if (t21 == (unsigned char)0) {
                v1089 = (unsigned int)(v1088 | (unsigned int)1);
                v1090 = (__int64)((__int64)atexit_NiTArray_tcmp_NiTransformController);
                *(__int64*)NiTArray_tcmp_NiTransformController = (__int64)(v1069);
                *(int*)NiTArray_local_static_guard_NiTransformController = (int)(v1089);
                atexit_atonexit((__int64)(v1090));
            }
            v1104 = (unsigned int)(*(unsigned short*)((char*)(v1010) + 66));
            if (v1070 >= v1104) {
                v1105 = (unsigned int)(v1070 + (unsigned int)1);
                *(unsigned short*)((char*)(v1010) + 66) = (unsigned short)((unsigned short)(v1105));
                if (v1087 == (__int64)(*(__int64*)NiTArray_tcmp_NiTransformController)) goto LocalL;
                *(unsigned short*)((char*)(v1010) + 68) += (unsigned short)1;
                goto LocalL;
            }
            v1106 = (__int64)((__int64)(*(__int64*)NiTArray_tcmp_NiTransformController));
            v1060 = (__int64)(*(__int64*)((char*)(v1010) + 56));
            if (v1087 != v1106) {
                if ((__int64)*(__int64*)((char*)(v1071) + v1060) != v1106) goto LocalL;
                *(unsigned short*)((char*)(v1010) + 68) += (unsigned short)1;
                goto LocalL;
            }
            if ((__int64)*(__int64*)((char*)(v1071) + v1060) != v1106) {
                *(unsigned short*)((char*)(v1010) + 68) += (unsigned short)(v1072);
            }
            LocalL:;
            v1060 = (__int64)(*(__int64*)((char*)(v1010) + 56));
            v1108 = (__int64)(*(__int64*)((char*)(v1071) + v1060));
            if (v1108 != v1087) {
                if (v1087 != (__int64)0) {
                    t31 = (__int64)((__int64)&*(int*)((char*)(v1087) + 8));
                    t33 = (int)_InterlockedIncrement((long*)(t31));
                }
                *(__int64*)((char*)(v1071) + v1060) = (__int64)(v1087);
                if (v1108 != (__int64)0) {
                    t35 = (__int64)((__int64)&*(int*)((char*)(v1108) + 8));
                    t37 = (int)_InterlockedDecrement((long*)(t35));
                    if (t37 == (int)0) {
                        v1109 = (__int64)(*(__int64*)((char*)(v1108)));
                        v1060 = (__int64)((vc1*)(v1108))->s1();
                    }
                }
            }
            if (v1087 != (__int64)0) {
                t41 = (__int64)((__int64)&*(int*)((char*)(v1087) + 8));
                t43 = (int)_InterlockedDecrement((long*)(t41));
                if (t43 == (int)0) {
                    v1122 = (__int64)(*(__int64*)((char*)(v1087)));
                    v1123 = (__int64)(v1087);
                    v1060 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1122) + 8)))((__int64)(v1123));
                }
            }
            v1070 = (unsigned int)(v1070 + (unsigned int)1);
            v1071 = (__int64)(v1071 + (__int64)8);
        } while (v1070 < v1053);
    }
    (__int64)(v1060);
}
}   // namespace ns_NiSequence_LinkObject

// @f4 0x141c44f20  gamebryo/corelibs/nianimation/NiSequence.cpp:136
void NiObject_RegisterStreamables();

void NiSequence_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141c44f30  gamebryo/corelibs/nianimation/NiSequence.cpp:142
void NiObject_SaveBinary();

void NiSequence_SaveBinary(void)
{
    NiObject_SaveBinary();
    return;
}

// @f4 0x141c44f40  gamebryo/corelibs/nianimation/NiSequence.cpp:194
void NiObject_IsEqual();

void NiSequence_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}

// @f4 0x141c44f50  gamebryo/corelibs/nianimation/NiSequence.cpp:148
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiSequence_ctor(void*, int, int, int);

void NiSequence_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 88, 0, 0);
    if (result != 0) {
        NiSequence_ctor(result, 0, 12, 12);
    }
}

// @f4 0x141c45150  gamebryo/corelibs/nianimation/NiSequence.cpp:59
namespace ns_NiSequence_CreateFromKFFile {
struct NiStream {
    uint8_t unk00[0x700];
};

struct Frame {
    uint8_t pad[0x10];
    NiStream context;
};

struct NiRefObject {
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    long m_uiRefCount;
};

void NiStream_ctor(NiStream* context);
bool NiStream_Load_char(NiStream* context, void* arg1);
void NiSequence_CreateFromKFFile_NiStream(NiStream* context, uint32_t arg2, NiRefObject** arg3, void* arg4);
void NiStream_dtor(NiStream* context);

void NiSequence_CreateFromKFFile(void* pcSequenceFile, uint32_t uiIndex, NiRefObject** aspSequence, void* pcSequenceName)
{
    Frame frame;
    NiStream_ctor(&frame.context);

    if (!NiStream_Load_char(&frame.context, pcSequenceFile))
    {
        NiRefObject* object = *aspSequence;
        if (object != 0)
        {
            *aspSequence = 0;
            if (_InterlockedDecrement(&object->m_uiRefCount) == 0)
                object->DeleteThis();
        }
    }
    else
        NiSequence_CreateFromKFFile_NiStream(&frame.context, uiIndex, aspSequence, pcSequenceName);

    NiStream_dtor(&frame.context);
}
}   // namespace ns_NiSequence_CreateFromKFFile

// @f4 0x141c45310  gamebryo/corelibs/nianimation/NiSequence.cpp:27
namespace ns_NiSequence_ctor {
// src: PC_PDB_2019 0x141c45310

void* NiMalloc(size_t size);

class NiObject {
protected:
    NiObject() throw();
    virtual ~NiObject() throw();
    char pad0[8];
};


class RefCounted {
public:
    virtual void unk00();
    virtual void Release() = 0;
    volatile long m_refCount;
};

class NiTextKeyExtraData : public RefCounted {
public:
    void Release();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
};



template <class T, class Alloc>
class NiTArray {
public:
    virtual ~NiTArray() throw();
    void SetSize(unsigned int size);

    NiTArray() throw()
    {
        m_usMaxSize = 0;
        m_usSize = 0;
        m_usESize = 0;
        m_usGrowBy = 1;
        m_pBase = 0;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray() throw() {}
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
public:
    NiTObjectArray() throw() {}
};

class NiSequence : public NiObject {
public:
    char* m_pcName;
    NiTPrimitiveArray<char*> m_kObjectName;
    NiTObjectArray<NiPointer<NiTransformController> > m_kCtrl;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    unsigned int m_uiTextKeyReference;

protected:
    NiSequence(char const* apcName, unsigned int auiInitSize, unsigned int auiGrowBy) throw();

    static void ReleaseKeys(NiPointer<NiTextKeyExtraData>* sp) throw()
    {
        NiTextKeyExtraData* previous = sp->m_pObject;
        if (previous) {
            sp->m_pObject = 0;
            if (_InterlockedDecrement(&previous->m_refCount) == 0)
                previous->Release();
        }
    }
};

NiSequence::NiSequence(char const* apcName, unsigned int auiInitSize, unsigned int auiGrowBy) throw()
{
    size_t length;
    if (apcName) {
        length = (size_t)-1;
        do {
            ++length;
        } while (apcName[length]);
        char* copy = (char*)NiMalloc(length + 1);
        m_pcName = copy;
        strcpy_s(copy, length + 1, apcName);
    } else {
        m_pcName = 0;
    }

    m_kObjectName.SetSize(auiInitSize);
    m_kObjectName.m_usGrowBy = (unsigned short)auiGrowBy;
    m_kCtrl.SetSize(auiInitSize);
    m_kCtrl.m_usGrowBy = (unsigned short)auiGrowBy;

    ReleaseKeys(&m_spTextKeys);

    m_uiTextKeyReference = 0;
}
}   // namespace ns_NiSequence_ctor

// @f4 0x141c45440  gamebryo/corelibs/nianimation/NiSequence.cpp:118
namespace ns_NiSequence_AddNameControllerPair {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// Counted reference passed to the array; it has no destructor, so the caller drops its reference by hand.
struct NiObjectPointer
{
    NiRefObject* object;

    NiObjectPointer(NiRefObject* incoming) : object(incoming)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
};

void* NiMalloc_uint64(size_t size);

// Array of heap-copied names that tracks how many slots are set.
struct NameArray
{
    const void* const* vtable;
    char** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t effectiveSize;
    uint16_t growBy;

    void NiTArray_char_NiTMallocInterface_char_SetSize(unsigned int newMaxSize);

    void SetAt(unsigned int index, char* const& element)
    {
        if (index >= size)
        {
            size = static_cast<uint16_t>(index + 1);
            if (element)
                ++effectiveSize;
        }
        else if (element)
        {
            if (!base[index])
                ++effectiveSize;
        }
        else if (base[index])
        {
            --effectiveSize;
        }
        base[index] = element;
    }

    void SetAtGrow(unsigned int index, char* const& element)
    {
        if (index >= maxSize)
            NiTArray_char_NiTMallocInterface_char_SetSize(index + growBy);
        SetAt(index, element);
    }
};

// Array of counted object references.
struct ObjectArray
{
    const void* const* vtable;
    NiObjectPointer* base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t effectiveSize;
    uint16_t growBy;

    void NiTArray_SetSize_NiTransformController(unsigned int newMaxSize);
    void NiTArray_SetAt_NiTransformController(unsigned int index, const NiObjectPointer& element);

    void SetAtGrow(unsigned int index, const NiObjectPointer& element)
    {
        if (index >= maxSize)
            NiTArray_SetSize_NiTransformController(index + growBy);
        NiTArray_SetAt_NiTransformController(index, element);
    }
};

struct NiSequence
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t m_pcName;
    NameArray names;
    ObjectArray objects;

    unsigned int NiSequence_AddNameControllerPair(const char* name, NiRefObject* object);
};

unsigned int NiSequence::NiSequence_AddNameControllerPair(const char* apcName, NiRefObject* apController)
{
    unsigned int index = names.size;
    size_t length = strlen(apcName) + 1;
    char* copy = static_cast<char*>(NiMalloc_uint64(length));
    strcpy_s(copy, length, apcName);
    names.SetAtGrow(index, copy);
    objects.SetAtGrow(index, NiObjectPointer(apController));
    // Drop the reference the temporary took; the array holds its own.
    if (apController && _InterlockedDecrement(&apController->refCount) == 0)
        apController->DeleteThis();
    return index;
}
}   // namespace ns_NiSequence_AddNameControllerPair

// @f4 0x141c45570  gamebryo/corelibs/nianimation/NiSequence.cpp:151
namespace ns_CreateNS_NiSequence_Create {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiSequence_ctor(void*, int, int, int);

void CreateNS_NiSequence_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 88, 0, 0);
    if (result != 0) {
        NiSequence_ctor(result, 0, 12, 12);
    }
}
}   // namespace ns_CreateNS_NiSequence_Create

// @f4 0x141c45600  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_char_NiTMallocInterface_char_ctor {
// NiTArray<char*, NiTMallocInterface<char*>> (Gamebryo array of 8-byte char* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_char {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<char*, NiTMallocInterface<char*>> (src: RTTI)
extern const void* const NiTArray_char_NiTMallocInterface_char_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTArray<char*, NiTMallocInterface<char*>>(maxSize, growBy)
NiTArray_char* ConstructNiTArray_char(NiTArray_char* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_char_NiTMallocInterface_char_vftable;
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
}   // namespace ns_NiTArray_char_NiTMallocInterface_char_ctor

// @f4 0x141c45650  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_ctor_NiTransformController {
// NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>> (Gamebryo array: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiPointer_NiTransformController {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>> (src: RTTI)
extern const void* const NiTArray_vftable_NiTransformController[];
// NiTNewInterface allocation (count elements)
void* NiTNewInterface_NiPointer_NiTransformController_Allocate(size_t count);

// src: RTTI: constructor of NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>>(maxSize, growBy)
NiTArray_NiPointer_NiTransformController* ConstructNiTArray_NiPointer_NiTransformController(NiTArray_NiPointer_NiTransformController* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_vftable_NiTransformController;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiTNewInterface_NiPointer_NiTransformController_Allocate(uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_ctor_NiTransformController

// @f4 0x141c456a0  gamebryo/corelibs/nimain/NiTArray.inl:464
namespace ns_NiTObjectArray_NiPointer_NiTransformController_ctor {
struct NiTObjectArray_NiPointer_NiTransformController { const void* const* vtable; void** m_pBase; uint16_t m_usMaxSize; uint16_t m_usSize; uint16_t m_usESize; uint16_t m_usGrowBy; };
extern const void* const NiTArray_vftable_NiTransformController[]; extern const void* const NiTObjectArray_NiPointer_NiTransformController_vftable[];
void* NiTNewInterface_NiPointer_NiTransformController_Allocate(size_t count);
NiTObjectArray_NiPointer_NiTransformController* ConstructNiTObjectArray_NiPointer_NiTransformController(NiTObjectArray_NiPointer_NiTransformController* a, uint16_t uiMaxSize, uint16_t uiGrowBy) { a->vtable = NiTArray_vftable_NiTransformController; a->m_usMaxSize = uiMaxSize; a->m_usGrowBy = uiGrowBy; a->m_usSize = 0; a->m_usESize = 0; if (uiMaxSize) a->m_pBase = (void**)NiTNewInterface_NiPointer_NiTransformController_Allocate(uiMaxSize); else a->m_pBase = nullptr; a->vtable = NiTObjectArray_NiPointer_NiTransformController_vftable; return a; }
}   // namespace ns_NiTObjectArray_NiPointer_NiTransformController_ctor

// @f4 0x141c45700  gamebryo/corelibs/nimain/NiTArray.inl:471
namespace ns_NiTPrimitiveArray_char_ctor {
// NiTPrimitiveArray<char*>, a NiTArray<char*, NiTMallocInterface<char*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_char {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<char*, NiTMallocInterface<char*>> base and of NiTPrimitiveArray<char*> (src: RTTI)
extern const void* const NiTArray_char_NiTMallocInterface_char_vftable[];
extern const void* const NiTPrimitiveArray_char_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<char*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_char* ConstructNiTPrimitiveArray_char(NiTPrimitiveArray_char* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_char_NiTMallocInterface_char_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = NiTPrimitiveArray_char_vftable;
    return array;
}
}   // namespace ns_NiTPrimitiveArray_char_ctor

// @f4 0x141c457e0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiTransformController_operator_assign_NiSequence(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x141c45840
namespace ns_NiPointer_NiTransformController_vector_deleting_dtor {
// src: PC_PDB_2019 0x14282c700

extern "C" char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* NiPointer_NiTransformController_vector_deleting_dtor(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace ns_NiPointer_NiTransformController_vector_deleting_dtor

// @f4 0x141c45930
namespace ns_NiTArray_char_NiTMallocInterface_char_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_char_NiTMallocInterface_char_vftable;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_NiMemoryDefines(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_char_NiTMallocInterface_char_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_char_NiTMallocInterface_char_vftable;
    NiFree_NiMemoryDefines(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTArray_char_NiTMallocInterface_char_scalar_deleting_dtor

// @f4 0x141c459a0
namespace ns_NiTArray_scalar_deleting_dtor_NiTransformController {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_NiTransformController;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_NiPointer_NiTransformController_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_scalar_deleting_dtor_NiTransformController(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_NiTransformController;
    NiTNewInterface_NiPointer_NiTransformController_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_NiTransformController

// @f4 0x141c45a10
namespace ns_NiTObjectArray_NiPointer_NiTransformController_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_NiTransformController;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_NiPointer_NiTransformController_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTObjectArray_NiPointer_NiTransformController_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_NiTransformController;
    NiTNewInterface_NiPointer_NiTransformController_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTObjectArray_NiPointer_NiTransformController_scalar_deleting_dtor

// @f4 0x141c45a80
namespace ns_NiTPrimitiveArray_char_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_char_NiTMallocInterface_char_vftable;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_NiMemoryDefines(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTPrimitiveArray_char_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_char_NiTMallocInterface_char_vftable;
    NiFree_NiMemoryDefines(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTPrimitiveArray_char_scalar_deleting_dtor

// @f4 0x141c45af0
namespace ns_NiSequence_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiSequence_dtor(void*, int);

void* NiSequence_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiSequence_dtor(apArg1, apArg2);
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
}   // namespace ns_NiSequence_scalar_deleting_dtor

// @f4 0x141c45c10  gamebryo/corelibs/nimain/NiTCollection.h:42
namespace ns_NiTNewInterface_NiPointer_NiTransformController_Deallocate {
struct NiRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_NiPointer_NiTransformController_Deallocate(NiRefObject** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        NiRefObject** cursor = items + count;
        while (--count >= 0) {
            NiRefObject* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, header, false);
    }
}
}   // namespace ns_NiTNewInterface_NiPointer_NiTransformController_Deallocate

// @f4 0x141c45cb0  gamebryo/corelibs/nianimation/NiSequence.h:42
namespace ns_NiSequence_GetRTTI {
extern const NiRTTI NiSequence_ms_RTTI;

class NiSequence {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSequence::GetRTTI() const
{
    return &NiSequence_ms_RTTI;
}
}   // namespace ns_NiSequence_GetRTTI

// @f4 0x141c45cc0  gamebryo/corelibs/nimain/NiTArray.inl:53
// Stand-in for the object that owns a pointer array and a 16-bit element count.
class Unk {
public:
    void* unk00;
    void* unk08;
    unsigned short unk10;
    unsigned short unk12;

    unsigned short NiTArray_GetSize_NiTransformController();
};

static_assert(offsetof(Unk, unk12) == 0x12, "element count offset");

// Returns the number of elements currently held.
unsigned short Unk::NiTArray_GetSize_NiTransformController()
{
    return unk12;
}

// @f4 0x141c45cd0  gamebryo/corelibs/nimain/NiTArray.inl:298
namespace ns_NiTArray_char_NiTMallocInterface_char_RemoveAt {
class NiObject;

// An NiTArray of object pointers.  src: modding community (NiTArray)
struct NiObjectArray {
    NiObject* NiTArray_char_NiTMallocInterface_char_RemoveAt(uint32_t index);

    uint64_t vtable;
    NiObject** data;
    uint16_t maxSize;
    uint16_t size;
    uint16_t effectiveSize;
    uint16_t growBy;
};

// Removes and returns the element at index; shrinks the size when it was the last one.
NiObject* NiObjectArray::NiTArray_char_NiTMallocInterface_char_RemoveAt(uint32_t uiIndex) {
    if (uiIndex >= size) {
        return 0;
    }
    NiObject* element = data[uiIndex];
    data[uiIndex] = 0;
    if (element) {
        --effectiveSize;
    }
    if (uiIndex == static_cast<uint32_t>(static_cast<uint16_t>(size - 1))) {
        --size;
    }
    return element;
}
}   // namespace ns_NiTArray_char_NiTMallocInterface_char_RemoveAt

// @f4 0x141c45d20  gamebryo/corelibs/nimain/NiTArray.inl:298
namespace ns_NiTArray_RemoveAt_NiTransformController {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        unsigned int newRefCount = (unsigned int)_InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    long refCount; // 0x08
};

class NiAVObject : public NiRefObject
{
};

class NiPointer
{
public:
    NiPointer() throw() : object(0) {}

    NiPointer(NiAVObject* p) throw() : object(p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }

    NiPointer(const NiPointer& other) throw()
    {
        object = other.object;
        NiAVObject* p = other.object;
        if (p)
            _InterlockedIncrement(&p->refCount);
        object = p;
    }

    ~NiPointer() throw()
    {
        if (object)
            object->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& other) throw()
    {
        object = other.object;
        if (object)
            _InterlockedIncrement(&object->refCount);
        return *this;
    }

    void Reset() throw()
    {
        NiAVObject* p = object;
        if (p)
        {
            object = 0;
            p->DecRefCount();
        }
    }

    NiAVObject* object;
};

class NiTArrayAV
{
public:
    NiPointer NiTArray_RemoveAt_NiTransformController(uint32_t index) throw();

    void* vtable;        // 0x00
    NiPointer* base;     // 0x08
    uint16_t maxSize;    // 0x10
    uint16_t size;       // 0x12
    uint16_t usedSize;   // 0x14
    uint16_t growBy;     // 0x16
};

NiPointer NiTArrayAV::NiTArray_RemoveAt_NiTransformController(uint32_t uiIndex) throw()
{
    if (uiIndex >= size)
        return NiPointer();

    NiPointer element = base[uiIndex];
    base[uiIndex].Reset();
    if (element.object)
        --usedSize;

    uint32_t last = (uint16_t)(size - 1);
    if (uiIndex == last)
        size = (uint16_t)last;

    return element;
}
}   // namespace ns_NiTArray_RemoveAt_NiTransformController

// @f4 0x141c45df0  gamebryo/corelibs/nimain/NiTArray.inl:151
namespace ns_NiTArray_char_NiTMallocInterface_char_SetAt {
// Stores a pointer into a slot of a sparse pointer array, growing the used size and keeping the occupied count.

struct SlotArray
{
    void*           owner;
    void**          slots;
    unsigned short  capacity;
    unsigned short  size;
    unsigned short  occupied;
};

void NiTArray_char_NiTMallocInterface_char_SetAt(SlotArray* array, unsigned int uiIndex, void** element)
{
    if (uiIndex >= array->size) {
        array->size = (unsigned short)(uiIndex + 1);
        if (*element) {
            ++array->occupied;
        }
    } else if (*element) {
        if (!array->slots[uiIndex]) {
            ++array->occupied;
        }
    } else if (array->slots[uiIndex]) {
        --array->occupied;
    }
    array->slots[uiIndex] = *element;
}
}   // namespace ns_NiTArray_char_NiTMallocInterface_char_SetAt

// @f4 0x141c45e60  gamebryo/corelibs/nimain/NiTArray.inl:151
namespace ns_NiTArray_SetAt_NiTransformController {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;  // 08
};

class NiTransformController : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
    T* m_pObject;

    bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
    bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
    NiPointer& operator=(const NiPointer& p)
    {
        T* old = m_pObject;
        T* next = p.m_pObject;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

extern "C" {
    extern unsigned int NiTArray_local_static_guard_NiTransformController;
    extern NiPointer<NiTransformController> NiTArray_tcmp_NiTransformController;
    void atexit_NiTArray_tcmp_NiTransformController();
    int atexit_atonexit(void (*)());
}

template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController> > >
{
public:
    virtual ~NiTArray();
    NiPointer<NiTransformController>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<NiTransformController>& element);
};

// src: PC_PDB_2019 0x141c45e60
void NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController> > >::SetAt(unsigned int uiIndex, const NiPointer<NiTransformController>& element)
{
    if (!(NiTArray_local_static_guard_NiTransformController & 1)) {
        NiTArray_local_static_guard_NiTransformController |= 1;
        NiTArray_tcmp_NiTransformController.m_pObject = 0;
        atexit_atonexit(atexit_NiTArray_tcmp_NiTransformController);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != NiTArray_tcmp_NiTransformController)
            ++m_usESize;
    } else if (element != NiTArray_tcmp_NiTransformController) {
        if (m_pBase[uiIndex] == NiTArray_tcmp_NiTransformController)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != NiTArray_tcmp_NiTransformController) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace ns_NiTArray_SetAt_NiTransformController

// @f4 0x141c45f30  gamebryo/corelibs/nimain/NiTArray.inl:189
namespace ns_NiTArray_char_NiTMallocInterface_char_SetAtGrow {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_char_NiTMallocInterface_char_SetSize(Object* object, uint32_t index);
void NiTArray_char_NiTMallocInterface_char_SetAt(Object* object, uint32_t index, void* context);

uint32_t NiTArray_char_NiTMallocInterface_char_SetAtGrow(Object* object, uint32_t uiIndex, void* element)
{
    if (uiIndex >= object->count)
    {
        NiTArray_char_NiTMallocInterface_char_SetSize(object, object->offset + uiIndex);
    }
    NiTArray_char_NiTMallocInterface_char_SetAt(object, uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTArray_char_NiTMallocInterface_char_SetAtGrow

// @f4 0x141c45f80  gamebryo/corelibs/nimain/NiTArray.inl:189
namespace ns_NiTArray_SetAtGrow_NiTransformController {
struct ArrayEntry;

struct IndexedArray
{
    ArrayEntry* entries;
    void* allocator;
    uint16_t capacity;
    uint16_t count;
    uint16_t firstFree;
    uint16_t growth;

    uint32_t NiTArray_SetAtGrow_NiTransformController(uint32_t index, const ArrayEntry& entry);
};

void NiTArray_SetSize_NiTransformController(IndexedArray* array, uint32_t capacity);
void NiTArray_SetAt_NiTransformController(IndexedArray* array, uint32_t index, const ArrayEntry& entry);

uint32_t IndexedArray::NiTArray_SetAtGrow_NiTransformController(uint32_t uiIndex, const ArrayEntry& element)
{
    if (uiIndex >= static_cast<uint32_t>(capacity))
        NiTArray_SetSize_NiTransformController(this, uiIndex + growth);
    NiTArray_SetAt_NiTransformController(this, uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTArray_SetAtGrow_NiTransformController

// @f4 0x141c45ff0  gamebryo/corelibs/nimain/NiTArray.inl:77
namespace ns_NiTArray_char_NiTMallocInterface_char_SetSize {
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

void NiTArray_char_NiTMallocInterface_char_SetSize(PointerArray* array, uint16_t uiMaxSize)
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
}   // namespace ns_NiTArray_char_NiTMallocInterface_char_SetSize

// @f4 0x142af1cb0  gamebryo/corelibs/nianimation/NiSequence.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSequence_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSequence type by name.  src: STRING "NiSequence"
void init_NiSequence_ms_RTTI()
{
    NiRTTI_ctor(&NiSequence_ms_RTTI, "NiSequence", &NiObject_ms_RTTI);
}

// @f4 0x142bfe220
namespace ns_atexit_NiTArray_tcmp_NiTransformController {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* NiTArray_tcmp_NiTransformController;

void atexit_NiTArray_tcmp_NiTransformController()
{
    NiRefObject* object = NiTArray_tcmp_NiTransformController;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NiTArray_tcmp_NiTransformController
