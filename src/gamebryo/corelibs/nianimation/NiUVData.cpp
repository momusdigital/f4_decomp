// Functions of gamebryo/corelibs/nianimation/NiUVData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "shared/NiBinaryStream.h"
#include "NiObject.h"
#include "shared/BSStreamHeader.h"
#include "shared/NiAnimationKey.h"
#include "types/NiFloatKey.h"
#include "types/NiUVData.h"
#include "types/NiRTTI.h"

// @f4 0x141c47000  gamebryo/corelibs/nianimation/NiUVData.cpp:263
namespace ns_NiUVData_LoadBinary {
class NiStream {
public:
    char streamState[0x398];
    NiBinaryStream* m_pkIstr;
    template<class T> void Read(T& value) { m_pkIstr->Read(&value, sizeof(T)); }
};
struct NiAnimationKey {
    enum KeyType { NoInterp, Linear, Bezier, TCB, Euler, Step };
};
typedef NiAnimationKey::KeyType KeyType;
typedef NiFloatKey* (*CreateKeys)(NiStream&, unsigned);
typedef void (*FillKeys)(NiFloatKey*, unsigned, unsigned char);
extern unsigned char NiAnimationKey_ms_keysizes[];
extern CreateKeys NiAnimationKey_ms_loaders[];
extern FillKeys NiAnimationKey_ms_fillderived[];
class NiUVData : public NiObject {
public:
    virtual void LoadBinary(NiStream& kStream);
    unsigned m_uiNumUOffsetKeys;
    NiFloatKey* m_pkUOffsetKeys;
    KeyType m_eUOffsetType;
    unsigned m_uiNumVOffsetKeys;
    NiFloatKey* m_pkVOffsetKeys;
    KeyType m_eVOffsetType;
    unsigned m_uiNumUTilingKeys;
    NiFloatKey* m_pkUTilingKeys;
    KeyType m_eUTilingType;
    unsigned m_uiNumVTilingKeys;
    NiFloatKey* m_pkVTilingKeys;
    KeyType m_eVTilingType;
    float m_fLastUOffset;
    float m_fLastVOffset;
    float m_fLastUTiling;
    float m_fLastVTiling;
    unsigned char m_ucUOffsetSize;
    unsigned char m_ucVOffsetSize;
    unsigned char m_ucUTilingSize;
    unsigned char m_ucVTilingSize;
};
void NiObject_LoadBinary(NiObject*, NiStream&);
void NiUVData_ReplaceUOffsetAnim(NiUVData*, NiFloatKey*, unsigned, KeyType);
void NiUVData_ReplaceVOffsetAnim(NiUVData*, NiFloatKey*, unsigned, KeyType);
void NiUVData_ReplaceUTilingAnim(NiUVData*, NiFloatKey*, unsigned, KeyType);
void NiUVData_ReplaceVTilingAnim(NiUVData*, NiFloatKey*, unsigned, KeyType);

// src: PC_PDB_2019 0x141c47000
void NiUVData::LoadBinary(NiStream& kStream) {
    NiObject_LoadBinary(this, kStream);
    unsigned uiNumKeys;
    kStream.Read(uiNumKeys);
    if (uiNumKeys > 0) {
        KeyType eUOffsetType;
        kStream.Read(eUOffsetType);
        m_ucUOffsetSize = NiAnimationKey_ms_keysizes[eUOffsetType];
        CreateKeys create = NiAnimationKey_ms_loaders[eUOffsetType];
        NiFloatKey* keys = create(kStream, uiNumKeys);
        NiAnimationKey_ms_fillderived[eUOffsetType](keys, uiNumKeys, m_ucUOffsetSize);
        NiUVData_ReplaceUOffsetAnim(this, keys, uiNumKeys, eUOffsetType);
    }
    kStream.Read(uiNumKeys);
    if (uiNumKeys > 0) {
        KeyType eVOffsetType;
        kStream.Read(eVOffsetType);
        m_ucVOffsetSize = NiAnimationKey_ms_keysizes[eVOffsetType];
        CreateKeys create = NiAnimationKey_ms_loaders[eVOffsetType];
        NiFloatKey* keys = create(kStream, uiNumKeys);
        NiAnimationKey_ms_fillderived[eVOffsetType](keys, uiNumKeys, m_ucVOffsetSize);
        NiUVData_ReplaceVOffsetAnim(this, keys, uiNumKeys, eVOffsetType);
    }
    kStream.Read(uiNumKeys);
    if (uiNumKeys > 0) {
        KeyType eUTilingType;
        kStream.Read(eUTilingType);
        m_ucUTilingSize = NiAnimationKey_ms_keysizes[eUTilingType];
        CreateKeys create = NiAnimationKey_ms_loaders[eUTilingType];
        NiFloatKey* keys = create(kStream, uiNumKeys);
        NiAnimationKey_ms_fillderived[eUTilingType](keys, uiNumKeys, m_ucUTilingSize);
        NiUVData_ReplaceUTilingAnim(this, keys, uiNumKeys, eUTilingType);
    }
    kStream.Read(uiNumKeys);
    if (uiNumKeys > 0) {
        KeyType eVTilingType;
        kStream.Read(eVTilingType);
        m_ucVTilingSize = NiAnimationKey_ms_keysizes[eVTilingType];
        CreateKeys create = NiAnimationKey_ms_loaders[eVTilingType];
        NiFloatKey* keys = create(kStream, uiNumKeys);
        NiAnimationKey_ms_fillderived[eVTilingType](keys, uiNumKeys, m_ucVTilingSize);
        NiUVData_ReplaceVTilingAnim(this, keys, uiNumKeys, eVTilingType);
    }
}
}   // namespace ns_NiUVData_LoadBinary

// @f4 0x141c47280  gamebryo/corelibs/nianimation/NiUVData.cpp:366
void NiObject_LinkObject();

void NiUVData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141c47290  gamebryo/corelibs/nianimation/NiUVData.cpp:371
void NiObject_RegisterStreamables();

void NiUVData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141c472a0  gamebryo/corelibs/nianimation/NiUVData.cpp:376
namespace ns_NiUVData_SaveBinary {
class NiStream;

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual size_t WriteBytes(const void* pvBuffer, unsigned int uiBytes);  // +0x30

    size_t m_uiAbsoluteCurrentPos;  // +0x08

    void BinaryWrite(const void* pvBuffer, unsigned int uiBytes)
    {
        m_uiAbsoluteCurrentPos += WriteBytes(pvBuffer, uiBytes);
    }
};

class NiSearchPath;

struct NiObjectGroupSmallArray { uint8_t m_data[0x30]; };
struct NiTLargeArrayStandIn { void* m_pBase; uint32_t m_uiMaxSize; uint32_t m_uiSize; uint32_t m_uiESize; uint32_t m_uiGrowBy; void* m_pAllocator; };

class NiStream {
public:
    virtual ~NiStream();
    BSStreamHeader m_BSStreamHeader;               // +0x008
    NiObjectGroupSmallArray m_kGroups;             // +0x1d0
    uint32_t m_uiNifFileVersion;                   // +0x200
    uint32_t m_uiNifFileUserDefinedVersion;        // +0x204
    char m_acFileName[260];                        // +0x208
    bool m_bSaveLittleEndian;                      // +0x30c
    bool m_bSourceIsLittleEndian;                  // +0x30d
    NiSearchPath* m_pkSearchPath;                  // +0x310
    NiTLargeArrayStandIn m_kObjects;               // +0x318
    NiTLargeArrayStandIn m_kObjectSizes;           // +0x338
    NiTLargeArrayStandIn m_kTopObjects;            // +0x358
    NiTLargeArrayStandIn m_kFixedStrings;          // +0x378
    NiBinaryStream* m_pkIstr;  // +0x398
    NiBinaryStream* m_pkOstr;  // +0x3a0
};

template <class T>
inline void NiStreamSaveBinary(NiStream& kStream, const T& value)
{
    kStream.m_pkOstr->BinaryWrite(&value, sizeof(T));
}

class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
    typedef void (*SaveFunction)(NiStream& kStream, NiAnimationKey* pkKeys, unsigned int uiNumKeys);
};

// Save function table of the animation keys, indexed by key type (float keys first).
extern NiAnimationKey::SaveFunction NiAnimationKey_ms_saves[];

class NiFloatKey : public NiAnimationKey {
public:
    static SaveFunction GetSaveFunction(KeyType eType) { return NiAnimationKey_ms_saves[eType]; }
};

class NiObject {
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& kStream);
    uint32_t m_uiRefCount;  // +0x08
};

class NiUVData : public NiObject {
public:
    virtual void SaveBinary(NiStream& kStream);

    uint32_t m_uiNumUOffsetKeys;                 // +0x10
    NiFloatKey* m_pkUOffsetKeys;                 // +0x18
    NiAnimationKey::KeyType m_eUOffsetType;      // +0x20
    uint32_t m_uiNumVOffsetKeys;                 // +0x24
    NiFloatKey* m_pkVOffsetKeys;                 // +0x28
    NiAnimationKey::KeyType m_eVOffsetType;      // +0x30
    uint32_t m_uiNumUTilingKeys;                 // +0x34
    NiFloatKey* m_pkUTilingKeys;                 // +0x38
    NiAnimationKey::KeyType m_eUTilingType;      // +0x40
    uint32_t m_uiNumVTilingKeys;                 // +0x44
    NiFloatKey* m_pkVTilingKeys;                 // +0x48
    NiAnimationKey::KeyType m_eVTilingType;      // +0x50
    float m_fLastUOffset;                        // +0x54
    float m_fLastVOffset;                        // +0x58
    float m_fLastUTiling;                        // +0x5c
    float m_fLastVTiling;                        // +0x60
    uint8_t m_ucUOffsetSize;                     // +0x64
    uint8_t m_ucVOffsetSize;                     // +0x65
    uint8_t m_ucUTilingSize;                     // +0x66
    uint8_t m_ucVTilingSize;                     // +0x67
};

// src: PC_PDB_2019 0x141c472a0
void NiUVData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiNumUOffsetKeys);
    if (m_uiNumUOffsetKeys > 0)
    {
        NiStreamSaveBinary(kStream, m_eUOffsetType);
        NiAnimationKey::SaveFunction save = NiFloatKey::GetSaveFunction(m_eUOffsetType);
        save(kStream, m_pkUOffsetKeys, m_uiNumUOffsetKeys);
    }

    NiStreamSaveBinary(kStream, m_uiNumVOffsetKeys);
    if (m_uiNumVOffsetKeys > 0)
    {
        NiStreamSaveBinary(kStream, m_eVOffsetType);
        NiAnimationKey::SaveFunction save = NiFloatKey::GetSaveFunction(m_eVOffsetType);
        save(kStream, m_pkVOffsetKeys, m_uiNumVOffsetKeys);
    }

    NiStreamSaveBinary(kStream, m_uiNumUTilingKeys);
    if (m_uiNumUTilingKeys > 0)
    {
        NiStreamSaveBinary(kStream, m_eUTilingType);
        NiAnimationKey::SaveFunction save = NiFloatKey::GetSaveFunction(m_eUTilingType);
        save(kStream, m_pkUTilingKeys, m_uiNumUTilingKeys);
    }

    NiStreamSaveBinary(kStream, m_uiNumVTilingKeys);
    if (m_uiNumVTilingKeys > 0)
    {
        NiStreamSaveBinary(kStream, m_eVTilingType);
        NiAnimationKey::SaveFunction save = NiFloatKey::GetSaveFunction(m_eVTilingType);
        save(kStream, m_pkVTilingKeys, m_uiNumVTilingKeys);
    }
}
}   // namespace ns_NiUVData_SaveBinary

// @f4 0x141c47440  gamebryo/corelibs/nianimation/NiUVData.cpp:437
// src: PC_PDB_2019 0x141c47440




// Tests two keys of the same type for equality; NiAnimationKey_ms_equals is the table of those tests per KeyType.
typedef bool (*NiKeyEqualFunc)(const NiFloatKey* pkKey0, const NiFloatKey* pkKey1);
extern NiKeyEqualFunc NiAnimationKey_ms_equals[];


bool NiUVData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiUVData* pkOther = (NiUVData*)pkObject;

    if (m_uiNumUOffsetKeys != pkOther->m_uiNumUOffsetKeys ||
        m_eUOffsetType != pkOther->m_eUOffsetType ||
        m_uiNumVOffsetKeys != pkOther->m_uiNumVOffsetKeys ||
        m_eVOffsetType != pkOther->m_eVOffsetType ||
        m_uiNumUTilingKeys != pkOther->m_uiNumUTilingKeys ||
        m_eUTilingType != pkOther->m_eUTilingType ||
        m_uiNumVTilingKeys != pkOther->m_uiNumVTilingKeys ||
        m_eVTilingType != pkOther->m_eVTilingType ||
        m_ucUOffsetSize != pkOther->m_ucUOffsetSize ||
        m_ucVOffsetSize != pkOther->m_ucVOffsetSize ||
        m_ucUTilingSize != pkOther->m_ucUTilingSize ||
        m_ucVTilingSize != pkOther->m_ucVTilingSize)
    {
        return false;
    }

    NiKeyEqualFunc pfnUOffset = NiAnimationKey_ms_equals[m_eUOffsetType];
    for (unsigned int i = 0; i < m_uiNumUOffsetKeys; i++)
    {
        if (!pfnUOffset(
                (const NiFloatKey*)((const char*)m_pkUOffsetKeys + i * m_ucUOffsetSize),
                (const NiFloatKey*)((const char*)pkOther->m_pkUOffsetKeys + i * m_ucUOffsetSize)))
        {
            return false;
        }
    }

    NiKeyEqualFunc pfnVOffset = NiAnimationKey_ms_equals[m_eVOffsetType];
    for (unsigned int i = 0; i < m_uiNumVOffsetKeys; i++)
    {
        if (!pfnVOffset(
                (const NiFloatKey*)((const char*)m_pkVOffsetKeys + i * m_ucVOffsetSize),
                (const NiFloatKey*)((const char*)pkOther->m_pkVOffsetKeys + i * m_ucVOffsetSize)))
        {
            return false;
        }
    }

    NiKeyEqualFunc pfnUTiling = NiAnimationKey_ms_equals[m_eUTilingType];
    for (unsigned int i = 0; i < m_uiNumUTilingKeys; i++)
    {
        if (!pfnUTiling(
                (const NiFloatKey*)((const char*)m_pkUTilingKeys + i * m_ucUTilingSize),
                (const NiFloatKey*)((const char*)pkOther->m_pkUTilingKeys + i * m_ucUTilingSize)))
        {
            return false;
        }
    }

    NiKeyEqualFunc pfnVTiling = NiAnimationKey_ms_equals[m_eVTilingType];
    for (unsigned int i = 0; i < m_uiNumVTilingKeys; i++)
    {
        if (!pfnVTiling(
                (const NiFloatKey*)((const char*)m_pkVTilingKeys + i * m_ucVTilingSize),
                (const NiFloatKey*)((const char*)pkOther->m_pkVTilingKeys + i * m_ucVTilingSize)))
        {
            return false;
        }
    }

    return true;
}

// @f4 0x141c476d0  gamebryo/corelibs/nianimation/NiUVData.cpp:24
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned int u58;
	unsigned int u5c;
	unsigned __int64 u60;
};
extern void* NiUVData_vftable[];
void NiObject_ctor(Object* apThis);

Object* NiUVData_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiUVData_vftable;
	apThis->u5c = 0x3f800000;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0x3f800000;
	return apThis;
}

// @f4 0x141c47730  gamebryo/corelibs/nianimation/NiUVData.cpp:51
namespace ns_NiUVData_dtor {
// How many reference-counted scene objects exist.
extern volatile long NiRefObject_ms_uiObjects;

// The base of intrusively reference-counted scene objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();

    uint32_t refCount;
};

// The base of the scene objects.  src: modding community
class NiObject : public NiRefObject {
};

// The routines that free a key array, by key type.
extern void (*NiAnimationKey_ms_deletes[])(void* keys) throw();

// One animated channel: its keys and their type.
struct UVChannel {
    // Frees the keys with the routine for their type.
    void Free() throw()
    {
        if (keys) {
            NiAnimationKey_ms_deletes[keyType](keys);
        }
    }

    void* keys;
    int32_t keyType;
};

// Texture coordinate animation data: four key channels.  src: RTTI
class NiUVData : public NiObject {
public:
    virtual ~NiUVData() throw();

    uint64_t unk10;
    UVChannel channel0;
    UVChannel channel1;
    UVChannel channel2;
    UVChannel channel3;
};

// Frees the keys of the four channels.
// src: RTTI (the vtable this destructor installs)
NiUVData::~NiUVData() throw()
{
    channel0.Free();
    channel1.Free();
    channel2.Free();
    channel3.Free();
}
}   // namespace ns_NiUVData_dtor

// @f4 0x141c477b0  gamebryo/corelibs/nianimation/NiUVData.cpp:85
namespace ns_NiUVData_ReplaceUOffsetAnim {
class NiAnimationKey {
public:
    enum KeyType : unsigned int {
        NOINTERP = 0,
        LINEAR = 1,
        BEZIER = 2,
        TV_CUBIC = 3,
        TV_EASE = 4
    };

    unsigned char pad00[4];
};

class NiFloatKey : public NiAnimationKey {
public:
    float m_fValue;
};

class NiObject {
public:
    virtual ~NiObject();
};

class NiUVData : public NiObject {
public:
    unsigned char pad08[8];
    unsigned int m_uiNumUOffsetKeys;
    unsigned char pad14[4];
    NiFloatKey* m_pkUOffsetKeys;
    NiAnimationKey::KeyType m_eUOffsetType;
    unsigned char pad24[0x40];
    unsigned char m_ucUOffsetSize;

    void ReplaceUOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
};

extern unsigned char lambda_1472f570_operator_call_helper[];

// src: PC_PDB_2019 0x141c477b0
void NiUVData::ReplaceUOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (m_pkUOffsetKeys)
    {
        void** table = (void**)(lambda_1472f570_operator_call_helper + 0x5c0b360);
        void (__stdcall* release)(NiFloatKey*) = (void (__stdcall*)(NiFloatKey*))table[(int)m_eUOffsetType];
        release(m_pkUOffsetKeys);
    }

    unsigned char size;
    if (pkKeys && uiNumKeys)
    {
        m_uiNumUOffsetKeys = uiNumKeys;
        m_pkUOffsetKeys = pkKeys;
        m_eUOffsetType = eType;
        size = lambda_1472f570_operator_call_helper[0x5c0b7e0 + (uint64_t)(int)eType];
    }
    else
    {
        m_uiNumUOffsetKeys = 0;
        m_pkUOffsetKeys = nullptr;
        m_eUOffsetType = NiAnimationKey::NOINTERP;
        size = 0;
    }
    m_ucUOffsetSize = size;
}
}   // namespace ns_NiUVData_ReplaceUOffsetAnim

// @f4 0x141c47840  gamebryo/corelibs/nianimation/NiUVData.cpp:100
namespace ns_NiUVData_ReplaceVOffsetAnim {
// src: PC_PDB_2019 0x141c47840

class NiAnimationKey {
public:
    enum KeyType {
        NOINTERP = 0,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES,
    };
    typedef void (*DeleteFunction)(NiAnimationKey* pkKeys);

    float m_fTime;
};

// The per-key-type delete functions and key sizes of NiFloatKey (runtime-initialized tables).
extern NiAnimationKey::DeleteFunction NiAnimationKey_ms_deletes[];
extern unsigned char NiAnimationKey_ms_keysizes[];

class NiFloatKey : public NiAnimationKey {
public:
    static DeleteFunction GetDeleteFunction(KeyType eType) { return NiAnimationKey_ms_deletes[eType]; }
    static unsigned char GetKeySize(KeyType eType) { return NiAnimationKey_ms_keysizes[eType]; }

    float m_fValue;
};


class NiUVData : public NiObject {
public:
    void ReplaceVOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetVOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) {
        if (!pkKeys || !uiNumKeys) {
            m_uiNumVOffsetKeys = 0;
            m_pkVOffsetKeys = 0;
            m_eVOffsetType = NiAnimationKey::NOINTERP;
            m_ucVOffsetSize = 0;
            return;
        }
        m_uiNumVOffsetKeys = uiNumKeys;
        m_pkVOffsetKeys = pkKeys;
        m_eVOffsetType = eType;
        m_ucVOffsetSize = NiFloatKey::GetKeySize(eType);
    }

    unsigned int m_uiNumUOffsetKeys;
    NiFloatKey* m_pkUOffsetKeys;
    NiAnimationKey::KeyType m_eUOffsetType;
    unsigned int m_uiNumVOffsetKeys;
    NiFloatKey* m_pkVOffsetKeys;
    NiAnimationKey::KeyType m_eVOffsetType;
    unsigned int m_uiNumUTilingKeys;
    NiFloatKey* m_pkUTilingKeys;
    NiAnimationKey::KeyType m_eUTilingType;
    unsigned int m_uiNumVTilingKeys;
    NiFloatKey* m_pkVTilingKeys;
    NiAnimationKey::KeyType m_eVTilingType;
    float m_fLastUOffset;
    float m_fLastVOffset;
    float m_fLastUTiling;
    float m_fLastVTiling;
    unsigned char m_ucUOffsetSize;
    unsigned char m_ucVOffsetSize;
    unsigned char m_ucUTilingSize;
    unsigned char m_ucVTilingSize;
};

void NiUVData::ReplaceVOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (m_pkVOffsetKeys) {
        NiAnimationKey::DeleteFunction pfnDeleteFunc = NiFloatKey::GetDeleteFunction(m_eVOffsetType);
        pfnDeleteFunc(m_pkVOffsetKeys);
    }
    SetVOffsetAnim(pkKeys, uiNumKeys, eType);
}
}   // namespace ns_NiUVData_ReplaceVOffsetAnim

// @f4 0x141c47950  gamebryo/corelibs/nianimation/NiUVData.cpp:115
namespace ns_NiUVData_ReplaceUTilingAnim {
class NiAnimationKey { public: enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES }; };
class NiFloatKey : public NiAnimationKey {};
typedef void (*DeleteFunction)(NiAnimationKey* pkKeys);
extern DeleteFunction NiAnimationKey_ms_deletes[];    // NiFloatKey::ms_delete
extern unsigned char NiAnimationKey_ms_keysizes[];     // NiFloatKey key sizes
class NiUVData {
public:
    void ReplaceUTilingAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t m_pkUOffsetKeys;
    uint64_t unk20;
    uint64_t m_pkVOffsetKeys;
    uint32_t m_eVOffsetType;
    unsigned int m_uiNumUTilingKeys;          // 34
    NiFloatKey* m_pkUTilingKeys;              // 38
    NiAnimationKey::KeyType m_eUTilingType;   // 40
    uint32_t m_uiNumVTilingKeys;
    uint64_t m_pkVTilingKeys;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t m_fLastVTiling;
    uint16_t unk64;
    unsigned char m_ucUTilingSize;            // 66
};

// src: PC_PDB_2019 0x141c47950
void NiUVData::ReplaceUTilingAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) {
    if (m_pkUTilingKeys)
        NiAnimationKey_ms_deletes[m_eUTilingType](m_pkUTilingKeys);
    if (pkKeys && uiNumKeys) {
        m_uiNumUTilingKeys = uiNumKeys;
        m_pkUTilingKeys = pkKeys;
        m_eUTilingType = eType;
        m_ucUTilingSize = NiAnimationKey_ms_keysizes[eType];
    } else {
        m_uiNumUTilingKeys = 0;
        m_pkUTilingKeys = 0;
        m_eUTilingType = NiAnimationKey::NOINTERP;
        m_ucUTilingSize = 0;
    }
}
}   // namespace ns_NiUVData_ReplaceUTilingAnim

// @f4 0x141c479e0  gamebryo/corelibs/nianimation/NiUVData.cpp:130
namespace ns_NiUVData_ReplaceVTilingAnim {
/* NiFloatKey forward — src: PDB 1.10.155 */

/* NiAnimationKey::KeyType — src: PDB 1.10.155 */
enum NiAnimationKeyType {
    NOINTERP = 0,
};

/* NiUVData partial layout (fields used by this function) — src: PDB 1.10.155 */

/* Image base data block — the original loads address of lambda_1472f570_operator_call_helper into r14,
   then indexes ms_deletes at +0x5c0b360 and ms_keysizes at +0x5c0b7e0 — src: reasoned */
struct ImageDataBlock {
    char pad_5c0b360[0x5c0b360];
    void (*ms_deletes[16])(NiFloatKey *);
    char pad_5c0b7e0[0x400];
    unsigned __int8 ms_keysizes[16];
};

extern "C" ImageDataBlock lambda_1472f570_operator_call_helper;

/* NiUVData::ReplaceVTilingAnim — src: PDB 1.10.155 */
void NiUVData_ReplaceVTilingAnim(
    NiUVData *thisPtr,
    NiFloatKey *pkKeys,
    unsigned int uiNumKeys,
    int eType)
{
    NiFloatKey *pkVTilingKeys = thisPtr->m_pkVTilingKeys;
    if (pkVTilingKeys != nullptr) {
        lambda_1472f570_operator_call_helper.ms_deletes[thisPtr->m_eVTilingType](pkVTilingKeys);
    }
    if (pkKeys != nullptr && uiNumKeys != 0) {
        thisPtr->m_uiNumVTilingKeys = uiNumKeys;
        thisPtr->m_pkVTilingKeys = pkKeys;
        thisPtr->m_eVTilingType = eType;
        unsigned __int8 size = lambda_1472f570_operator_call_helper.ms_keysizes[eType];
        thisPtr->m_ucVTilingSize = size;
    } else {
        thisPtr->m_uiNumVTilingKeys = 0;
        thisPtr->m_pkVTilingKeys = nullptr;
        thisPtr->m_eVTilingType = NOINTERP;
        thisPtr->m_ucVTilingSize = 0;
    }
}
}   // namespace ns_NiUVData_ReplaceVTilingAnim

// @f4 0x141c47af0  gamebryo/corelibs/nianimation/NiUVData.cpp:220
uint64_t NiAnimationKey_GuaranteeKeyAtStartAndEnd(uint32_t, uint32_t, uint64_t, uint64_t, float, float);

struct ObservedLayout1 {
    uint8_t unknown0[16];
    uint32_t field10;
    uint8_t unknown14[4];
    uint64_t field18;
    uint32_t field20;
    uint32_t field24;
    uint64_t field28;
    uint32_t field30;
    uint32_t field34;
    uint64_t field38;
    uint32_t field40;
    uint32_t field44;
    uint64_t field48;
    uint32_t field50;
};

void NiUVData_GuaranteeKeysAtStartAndEnd(ObservedLayout1* typed1, float fStartTime, float fEndTime)
{
    uint64_t outputValue1;
    const uint32_t value61 = typed1->field10;
    if (!(value61 == 0)) {
        const uint64_t value351 = typed1->field18;
        const uint32_t value391 = typed1->field20;
        outputValue1 = value351;
        NiAnimationKey_GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY, value391, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(typed1) + 0x10, fStartTime, fEndTime);
        const uint64_t value711 = outputValue1;
        typed1->field18 = value711;
    }
    const uint32_t value801 = typed1->field24;
    if (!(value801 == 0)) {
        const uint64_t value901 = typed1->field28;
        const uint32_t value941 = typed1->field30;
        outputValue1 = value901;
        NiAnimationKey_GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY, value941, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(typed1) + 0x24, fStartTime, fEndTime);
        const uint64_t value1261 = outputValue1;
        typed1->field28 = value1261;
    }
    const uint32_t value1351 = typed1->field34;
    if (!(value1351 == 0)) {
        const uint64_t value1451 = typed1->field38;
        const uint32_t value1491 = typed1->field40;
        outputValue1 = value1451;
        NiAnimationKey_GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY, value1491, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(typed1) + 0x34, fStartTime, fEndTime);
        const uint64_t value1811 = outputValue1;
        typed1->field38 = value1811;
    }
    const uint32_t value1901 = typed1->field44;
    if (!(value1901 == 0)) {
        const uint64_t value2001 = typed1->field48;
        const uint32_t value2041 = typed1->field50;
        outputValue1 = value2001;
        NiAnimationKey_GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY, value2041, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(typed1) + 0x44, fStartTime, fEndTime);
        const uint64_t value2361 = outputValue1;
        typed1->field48 = value2361;
    }
}

// @f4 0x141c47c00  gamebryo/corelibs/nianimation/NiUVData.cpp:260
// Same code as 0x14019c020 (matched). Original name unknown.
void NiUVData_CreateObject();

void CreateNS_NiUVData_Create(void)
{
    NiUVData_CreateObject();
    return;
}

// @f4 0x141c47c10
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiUVData_dtor(void*, int);

void* NiUVData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiUVData_dtor(apArg1, apArg2);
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

// @f4 0x141c47c70  gamebryo/corelibs/nianimation/NiUVData.h:38
namespace ns_NiUVData_GetRTTI {
extern const NiRTTI NiUVData_ms_RTTI;

class NiUVData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiUVData::GetRTTI() const
{
    return &NiUVData_ms_RTTI;
}
}   // namespace ns_NiUVData_GetRTTI

// @f4 0x142af1d30  gamebryo/corelibs/nianimation/NiUVData.cpp:20
extern unsigned char NiObject_ms_RTTI[];  // NiObject::ms_RTTI  // src: PDB 1.10.155
extern const char str_NiUVData[];     // "NiUVData"
extern unsigned char NiUVData_ms_RTTI[];  // NiUVData::ms_RTTI  // src: PDB 1.10.155

// NiRTTI::NiRTTI: builds a class RTTI record in rtti from its name and base class RTTI.
extern void NiRTTI_ctor(unsigned char* rtti, const char* name, const unsigned char* baseRTTI);

// Dynamic initializer for 'NiUVData::ms_RTTI': constructs the class's RTTI record.
// src: PDB 1.10.155
void init_NiUVData_ms_RTTI()
{
    NiRTTI_ctor(NiUVData_ms_RTTI, str_NiUVData, NiObject_ms_RTTI);
}
