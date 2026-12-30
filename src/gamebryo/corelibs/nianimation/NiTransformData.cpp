// Functions of gamebryo/corelibs/nianimation/NiTransformData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <type_traits>
#include <stdint.h>
#include "NiObject.h"
#include "fields/NiTransformData.h"
#include "types/NiRotKey.h"
#include "types/NiPosKey.h"
#include "types/NiFloatKey.h"

// @f4 0x141c2ee00  gamebryo/corelibs/nianimation/NiTransformData.cpp:293
namespace ns_NiTransformData_LoadBinary {
// src: PC_PDB_2019 0x141c2ee00

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Read(T& value) { absoluteCurrentPos += DoRead(&value, sizeof(T)); }
    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void LoadBinary(NiStream& stream);
    void NiObject_LoadBinary(NiStream&);
    unsigned int refCount;
};
class NiAnimationKey
{
public:
    enum KeyType : int { NoKey };
    enum KeyContent { FloatKey, PosKey, RotKey };
    typedef NiAnimationKey* (*LoadFunction)(NiStream&, unsigned int);
    typedef void (*FillFunction)(NiAnimationKey*, unsigned int, unsigned char);
};
extern "C" NiAnimationKey::LoadFunction NiAnimationKey_ms_loaders[][6];
extern "C" NiAnimationKey::FillFunction NiAnimationKey_ms_fillderived[][6];
extern "C" unsigned char NiAnimationKey_ms_keysizes[][6];
class NiRotKey : public NiAnimationKey {};
class NiPosKey : public NiAnimationKey {};
class NiFloatKey : public NiAnimationKey {};
class NiTransformData : public NiObject
{
public:
    virtual void LoadBinary(NiStream& stream);
    void ReplaceRotAnim(NiRotKey*, unsigned int, NiAnimationKey::KeyType);
    void ReplacePosAnim(NiPosKey*, unsigned int, NiAnimationKey::KeyType);
    void ReplaceScaleAnim(NiFloatKey*, unsigned int, NiAnimationKey::KeyType);
    unsigned short m_usNumRotKeys, m_usNumPosKeys, m_usNumScaleKeys;
    NiAnimationKey::KeyType m_eRotType, m_ePosType, m_eScaleType;
    unsigned char m_ucRotSize, m_ucPosSize, m_ucScaleSize;
    NiRotKey* m_pkRotKeys;
    NiPosKey* m_pkPosKeys;
    NiFloatKey* m_pkScaleKeys;
};
static_assert(sizeof(NiTransformData) == 64, "packet layout");

void NiTransformData::LoadBinary(NiStream& stream)
{
    NiObject::NiObject_LoadBinary(stream);
    unsigned int uiNumKeys;
    stream.m_pkIstr->Read(uiNumKeys);
    if (uiNumKeys > 0)
    {
        NiAnimationKey::KeyType eRotType;
        stream.m_pkIstr->Read(eRotType);
        const unsigned char keySize = NiAnimationKey_ms_keysizes[NiAnimationKey::RotKey][eRotType];
        NiAnimationKey::LoadFunction loadKeys = NiAnimationKey_ms_loaders[NiAnimationKey::RotKey][eRotType];
        NiRotKey* keys = static_cast<NiRotKey*>(loadKeys(stream, uiNumKeys));
        NiAnimationKey_ms_fillderived[NiAnimationKey::RotKey][eRotType](keys, uiNumKeys, keySize);
        ReplaceRotAnim(keys, uiNumKeys, eRotType);
    }

    stream.m_pkIstr->Read(uiNumKeys);
    if (uiNumKeys > 0)
    {
        NiAnimationKey::KeyType ePosType;
        stream.m_pkIstr->Read(ePosType);
        const unsigned char keySize = NiAnimationKey_ms_keysizes[NiAnimationKey::PosKey][ePosType];
        NiAnimationKey::LoadFunction loadKeys = NiAnimationKey_ms_loaders[NiAnimationKey::PosKey][ePosType];
        NiPosKey* keys = static_cast<NiPosKey*>(loadKeys(stream, uiNumKeys));
        NiAnimationKey_ms_fillderived[NiAnimationKey::PosKey][ePosType](keys, uiNumKeys, keySize);
        ReplacePosAnim(keys, uiNumKeys, ePosType);
    }

    stream.m_pkIstr->Read(uiNumKeys);
    if (uiNumKeys > 0)
    {
        NiAnimationKey::KeyType eScaleType;
        stream.m_pkIstr->Read(eScaleType);
        const unsigned char keySize = NiAnimationKey_ms_keysizes[NiAnimationKey::FloatKey][eScaleType];
        NiAnimationKey::LoadFunction loadKeys = NiAnimationKey_ms_loaders[NiAnimationKey::FloatKey][eScaleType];
        NiFloatKey* keys = static_cast<NiFloatKey*>(loadKeys(stream, uiNumKeys));
        NiAnimationKey_ms_fillderived[NiAnimationKey::FloatKey][eScaleType](keys, uiNumKeys, keySize);
        ReplaceScaleAnim(keys, uiNumKeys, eScaleType);
    }
}
}   // namespace ns_NiTransformData_LoadBinary

// @f4 0x141c2efe0  gamebryo/corelibs/nianimation/NiTransformData.cpp:375
void NiObject_LinkObject();

void NiTransformData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141c2eff0  gamebryo/corelibs/nianimation/NiTransformData.cpp:380
void NiObject_RegisterStreamables();

void NiTransformData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141c2f000  gamebryo/corelibs/nianimation/NiTransformData.cpp:385
namespace ns_NiTransformData_SaveBinary {
// src: PC_PDB_2019 0x141c2f000

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Write(const T& value) { absoluteCurrentPos += DoWrite(&value, sizeof(T)); }
    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& stream);
    unsigned int refCount;
};
class NiAnimationKey
{
public:
    enum KeyType : int { NoKey };
    enum KeyContent { FloatKey, PosKey, RotKey };
    typedef void (*SaveFunction)(NiStream&, NiAnimationKey*, unsigned int);
};
extern "C" NiAnimationKey::SaveFunction NiAnimationKey_ms_saves[][6];
class NiRotKey : public NiAnimationKey {};
class NiPosKey : public NiAnimationKey {};
class NiFloatKey : public NiAnimationKey {};
class NiTransformData : public NiObject
{
public:
    virtual void SaveBinary(NiStream& stream);
    unsigned short m_usNumRotKeys, m_usNumPosKeys, m_usNumScaleKeys;
    NiAnimationKey::KeyType m_eRotType, m_ePosType, m_eScaleType;
    unsigned char m_ucRotSize, m_ucPosSize, m_ucScaleSize;
    NiRotKey* m_pkRotKeys;
    NiPosKey* m_pkPosKeys;
    NiFloatKey* m_pkScaleKeys;
};
static_assert(sizeof(NiTransformData) == 64, "packet layout");

void NiTransformData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    unsigned int uiNumKeys;
    uiNumKeys = m_usNumRotKeys;
    stream.m_pkOstr->Write(uiNumKeys);
    if (m_usNumRotKeys > 0)
    {
        stream.m_pkOstr->Write(m_eRotType);
        uiNumKeys = m_usNumRotKeys;
        NiAnimationKey_ms_saves[NiAnimationKey::RotKey][m_eRotType](stream, m_pkRotKeys, uiNumKeys);
    }

    uiNumKeys = m_usNumPosKeys;
    stream.m_pkOstr->Write(uiNumKeys);
    if (m_usNumPosKeys > 0)
    {
        stream.m_pkOstr->Write(m_ePosType);
        uiNumKeys = m_usNumPosKeys;
        NiAnimationKey_ms_saves[NiAnimationKey::PosKey][m_ePosType](stream, m_pkPosKeys, uiNumKeys);
    }

    uiNumKeys = m_usNumScaleKeys;
    stream.m_pkOstr->Write(uiNumKeys);
    if (m_usNumScaleKeys > 0)
    {
        stream.m_pkOstr->Write(m_eScaleType);
        uiNumKeys = m_usNumScaleKeys;
        NiAnimationKey_ms_saves[NiAnimationKey::FloatKey][m_eScaleType](stream, m_pkScaleKeys, uiNumKeys);
    }
}
}   // namespace ns_NiTransformData_SaveBinary

// @f4 0x141c2f170  gamebryo/corelibs/nianimation/NiTransformData.cpp:445
namespace ns_NiTransformData_IsEqual {
// src: PC_PDB_2019 0x141c2f170


class NiAnimationKey
{
public:
    enum KeyType
    {
        LINEARKEY = 0,
        QUADRATICKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        CONSTKEY,
        NUMKEYTYPES
    };
};


// Comparison routine for one key type; the table holds one row of them per key array kind
// (float/scalar keys, position keys, rotation keys).
typedef bool (*NiKeyEqualFunc)(const void* pkKey0, const void* pkKey1);
extern NiKeyEqualFunc NiAnimationKey_ms_equals[3][6];

class NiTransformData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    unsigned short m_usNumRotKeys;              // 0x10
    unsigned short m_usNumPosKeys;              // 0x12
    unsigned short m_usNumScaleKeys;            // 0x14
    NiAnimationKey::KeyType m_eRotType;         // 0x18
    NiAnimationKey::KeyType m_ePosType;         // 0x1c
    NiAnimationKey::KeyType m_eScaleType;       // 0x20
    unsigned char m_ucRotSize;                  // 0x24
    unsigned char m_ucPosSize;                  // 0x25
    unsigned char m_ucScaleSize;                // 0x26
    NiRotKey* m_pkRotKeys;                      // 0x28
    NiPosKey* m_pkPosKeys;                      // 0x30
    NiFloatKey* m_pkScaleKeys;                  // 0x38
};

// Two transform data blocks are equal when the animation description and every key match.
bool NiTransformData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiTransformData* pkOther = (NiTransformData*) pkObject;

    if (m_usNumRotKeys != pkOther->m_usNumRotKeys ||
        m_eRotType != pkOther->m_eRotType ||
        m_usNumPosKeys != pkOther->m_usNumPosKeys ||
        m_ePosType != pkOther->m_ePosType ||
        m_usNumScaleKeys != pkOther->m_usNumScaleKeys ||
        m_eScaleType != pkOther->m_eScaleType ||
        m_ucRotSize != pkOther->m_ucRotSize ||
        m_ucPosSize != pkOther->m_ucPosSize ||
        m_ucScaleSize != pkOther->m_ucScaleSize)
    {
        return false;
    }

    // The keys are packed arrays whose element size is only known at run time.
    NiKeyEqualFunc pfnRotEqual = NiAnimationKey_ms_equals[2][m_eRotType];
    for (unsigned int uiIndex = 0; uiIndex < m_usNumRotKeys; uiIndex++)
    {
        if (!pfnRotEqual((const char*) m_pkRotKeys + uiIndex * m_ucRotSize,
                         (const char*) pkOther->m_pkRotKeys + uiIndex * m_ucRotSize))
            return false;
    }

    NiKeyEqualFunc pfnPosEqual = NiAnimationKey_ms_equals[1][m_ePosType];
    for (unsigned int uiIndex = 0; uiIndex < m_usNumPosKeys; uiIndex++)
    {
        if (!pfnPosEqual((const char*) m_pkPosKeys + uiIndex * m_ucPosSize,
                         (const char*) pkOther->m_pkPosKeys + uiIndex * m_ucPosSize))
            return false;
    }

    NiKeyEqualFunc pfnScaleEqual = NiAnimationKey_ms_equals[0][m_eScaleType];
    for (unsigned int uiIndex = 0; uiIndex < m_usNumScaleKeys; uiIndex++)
    {
        if (!pfnScaleEqual((const char*) m_pkScaleKeys + uiIndex * m_ucScaleSize,
                         (const char*) pkOther->m_pkScaleKeys + uiIndex * m_ucScaleSize))
            return false;
    }

    return true;
}
}   // namespace ns_NiTransformData_IsEqual

// @f4 0x141c2f3a0  gamebryo/corelibs/nianimation/NiTransformData.cpp:25
namespace ns_NiTransformData_ctor {
struct NiTransformData
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	unsigned short u14;
	char pad16[0x2];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned short u24;
	unsigned char u26;
	char pad27[0x1];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};
extern void* NiTransformData_vftable[];
void NiObject_ctor(NiTransformData* apThis);

NiTransformData* NiTransformData_ctor(NiTransformData* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiTransformData_vftable;
	apThis->u10 = 0;
	apThis->u28 = 0;
	apThis->u18 = 0;
	apThis->u24 = 0;
	apThis->u30 = 0;
	apThis->u14 = 0;
	apThis->u38 = 0;
	apThis->u20 = 0;
	apThis->u26 = 0;
	return apThis;
}
}   // namespace ns_NiTransformData_ctor

// @f4 0x141c2f3f0  gamebryo/corelibs/nianimation/NiTransformData.cpp:45
namespace ns_NiTransformData_dtor {
extern "C" {
extern void* NiTransformData_vftable[];           // vtable of the transform data class
extern void* NiRefObject_vftable[];           // vtable of the reference-counted base
extern long NiRefObject_ms_uiObjects;              // live object counter
extern void (*NiAnimationKey_ms_deletes[])(void*);  // per-key-type dispatch table
void NiEulerRotKey_CleanUp(void* keys);
}

struct NiTransformData {
    void* vtable;                // 0x00
    uint8_t unk08[0x10];         // 0x08
    int rotationType;            // 0x18
    int translationType;         // 0x1c
    int scaleType;               // 0x20
    uint8_t unk24[0x04];         // 0x24
    NiRotKey* rotationKeys;          // 0x28
    NiPosKey* translationKeys;       // 0x30
    NiFloatKey* scaleKeys;             // 0x38
};

extern "C" void NiTransformData_dtor(NiTransformData* self)
{
    void* rotationKeys = self->rotationKeys;
    self->vtable = NiTransformData_vftable;
    if (rotationKeys) {
        if (self->rotationType == 4) {
            NiEulerRotKey_CleanUp(rotationKeys);
        }
        NiAnimationKey_ms_deletes[self->rotationType + 12](rotationKeys);
    }
    if (self->translationKeys) {
        NiAnimationKey_ms_deletes[self->translationType + 6](self->translationKeys);
    }
    if (self->scaleKeys) {
        NiAnimationKey_ms_deletes[self->scaleType](self->scaleKeys);
    }
    self->vtable = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NiTransformData_dtor

// @f4 0x141c2f480  gamebryo/corelibs/nianimation/NiTransformData.cpp:69
namespace ns_NiTransformData_ReplaceRotAnim {
class NiRotKey;
struct NiTransformData {
    uint8_t unk00[0x10];
    uint16_t unk10;
    uint8_t unk12[0x6];
    int32_t unk18;
    uint8_t unk1c[0x8];
    uint8_t unk24;
    uint8_t unk25[0x3];
    void* unk28;
};

typedef void (*FreeFn)(void*);
extern FreeFn NiAnimationKey_ms_deletes_12[];
extern uint8_t NiAnimationKey_ms_keysizes_12[];

void NiEulerRotKey_CleanUp(void* p);

void NiTransformData_ReplaceRotAnim(NiTransformData* obj, NiRotKey* pkKeys, uint32_t uiNumKeys, int32_t eType)
{
    void* old = obj->unk28;
    if (old)
    {
        if (obj->unk18 == 4)
            NiEulerRotKey_CleanUp(old);
        NiAnimationKey_ms_deletes_12[obj->unk18](old);
    }

    uint8_t result;
    if (pkKeys && uiNumKeys)
    {
        obj->unk10 = (uint16_t)uiNumKeys;
        obj->unk28 = pkKeys;
        obj->unk18 = eType;
        result = NiAnimationKey_ms_keysizes_12[eType];
    }
    else
    {
        result = 0;
        obj->unk10 = 0;
        obj->unk28 = 0;
        obj->unk18 = 0;
    }
    obj->unk24 = result;
}
}   // namespace ns_NiTransformData_ReplaceRotAnim

// @f4 0x141c2f560  gamebryo/corelibs/nianimation/NiTransformData.cpp:80
namespace ns_NiTransformData_ReplacePosAnim {
class NiPosKey;
typedef void (*ReleaseStorage)(void* storage);
extern ReleaseStorage const NiAnimationKey_ms_deletes_6[];
extern uint8_t const NiAnimationKey_ms_keysizes_6[];

struct NiTransformData
{
    std::aligned_storage<0x10, 8>::type header;
    uint16_t storageFlags;
    uint16_t count;
    uint32_t capacity;
    uint32_t stride;
    int32_t format;
    uint32_t storageOffset;
    uint8_t storageKind;
    uint8_t elementSize;
    void* allocator;
    void* data;

    void NiTransformData_ReplacePosAnim(NiPosKey* replacement, uint32_t size, int32_t replacementFormat);
};

void NiTransformData::NiTransformData_ReplacePosAnim(NiPosKey* pkKeys, uint32_t uiNumKeys, int32_t eType)
{
    if (data)
    {
        NiAnimationKey_ms_deletes_6[format](data);
    }
    uint8_t newElementSize;
    if (pkKeys && uiNumKeys != 0)
    {
        count = static_cast<uint16_t>(uiNumKeys);
        data = pkKeys;
        format = eType;
        newElementSize = NiAnimationKey_ms_keysizes_6[eType];
    }
    else
    {
        count = 0;
        data = 0;
        format = 0;
        newElementSize = 0;
    }
    elementSize = newElementSize;
}
}   // namespace ns_NiTransformData_ReplacePosAnim

// @f4 0x141c2f600  gamebryo/corelibs/nianimation/NiTransformData.cpp:135
namespace ns_NiTransformData_SetPosAnim {
// Position-key row of NiAnimationKey::ms_keysizes: bytes per key for each key type.
extern unsigned char NiAnimationKey_ms_keysizes_6[];

struct NiPosKey;

// src: PDB 1.10.155
struct NiTransformData
{
	unsigned char pad00[0x12];
	unsigned __int16 m_usNumPosKeys;   // 0x12
	unsigned char pad14[0x08];
	int m_ePosType;                    // 0x1c
	unsigned char pad20[0x05];
	unsigned __int8 m_ucPosSize;       // 0x25
	unsigned char pad26[0x0a];
	NiPosKey *m_pkPosKeys;             // 0x30

	void SetPosAnim(NiPosKey *pkKeys, unsigned int uiNumKeys, int eType);
};

void NiTransformData::SetPosAnim(NiPosKey *pkKeys, unsigned int uiNumKeys, int eType)
{
	if (pkKeys != nullptr && uiNumKeys != 0)
	{
		m_pkPosKeys = pkKeys;
		m_usNumPosKeys = static_cast<unsigned __int16>(uiNumKeys);
		m_ePosType = eType;
		m_ucPosSize = NiAnimationKey_ms_keysizes_6[eType];
	}
	else
	{
		m_usNumPosKeys = 0;
		m_pkPosKeys = nullptr;
		m_ePosType = 0;
		m_ucPosSize = 0;
	}
}
}   // namespace ns_NiTransformData_SetPosAnim

// @f4 0x141c2f640  gamebryo/corelibs/nianimation/NiTransformData.cpp:95
namespace ns_NiTransformData_ReplaceScaleAnim {
class NiFloatKey;
extern void (*NiAnimationKey_ms_deletes[])(void*);
extern uint8_t NiAnimationKey_ms_keysizes[];

struct NiTransformData
{
    char pad00[0x14];
    uint16_t count;         // 0x14
    char pad16[0xa];
    int type;               // 0x20
    char pad24[2];
    uint8_t flag;           // 0x26
    char pad27[0x11];
    void* data;             // 0x38

    void NiTransformData_ReplaceScaleAnim(NiFloatKey* newData, unsigned int newCount, int newType);
};

void NiTransformData::NiTransformData_ReplaceScaleAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, int eType)
{
    if (data)
        NiAnimationKey_ms_deletes[type](data);
    uint8_t f;
    if (pkKeys && uiNumKeys)
    {
        count = uiNumKeys;
        data = pkKeys;
        type = eType;
        f = NiAnimationKey_ms_keysizes[eType];
    }
    else
    {
        f = 0;
        count = 0;
        data = 0;
        type = 0;
    }
    flag = f;
}
}   // namespace ns_NiTransformData_ReplaceScaleAnim

// @f4 0x141c2f6e0  gamebryo/corelibs/nianimation/NiTransformData.cpp:160
namespace ns_NiTransformData_SetScaleAnim {
class NiFloatKey;
extern unsigned char NiAnimationKey_ms_keysizes[];

struct NiTransformData
{
    uint8_t unknown000[0x14];
    uint16_t value;
    uint8_t unknown016[0xa];
    uint32_t index;
    uint8_t unknown024[0x2];
    uint8_t selection;
    uint8_t unknown027[0x11];
    void* pointer;
    void SetScaleAnim(NiFloatKey* pointer, uint32_t value, int32_t index);
};

void NiTransformData::SetScaleAnim(NiFloatKey* pkKeys, uint32_t uiNumKeys, int32_t eType)
{
    if (pkKeys != nullptr && uiNumKeys != 0)
    {
        this->pointer = pkKeys;
        this->value = uiNumKeys;
        this->index = eType;
        selection = NiAnimationKey_ms_keysizes[eType];
        return;
    }
    this->value = 0;
    this->pointer = nullptr;
    this->index = 0;
    selection = 0;
}
}   // namespace ns_NiTransformData_SetScaleAnim

// @f4 0x141c2f720  gamebryo/corelibs/nianimation/NiTransformData.cpp:204
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct NiTransformData;

struct NiTransformData
{
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
    uint8_t pad0[0x10];
    unsigned short m_usNumRotKeys; // +0x10
    unsigned short m_usNumPosKeys; // +0x12
    unsigned short m_usNumScaleKeys; // +0x14
    uint8_t pad16[0x2];
    int m_eRotType; // +0x18
    int m_ePosType; // +0x1c
    int m_eScaleType; // +0x20
    uint8_t pad24[0x4];
    void* m_pkRotKeys; // +0x28
    void* m_pkPosKeys; // +0x30
    void* m_pkScaleKeys; // +0x38
};

void NiAnimationKey_GuaranteeKeyAtStartAndEnd(int, int, void*, void*, float, float);

// src: PC_PDB_2019 0x141c2f720
void NiTransformData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime)
{
    int tmp;
    void* tmp2;
    if (this->m_usNumRotKeys != 0)
    {
        int value = this->m_eRotType;
        tmp = this->m_usNumRotKeys;
        tmp2 = this->m_pkRotKeys;
        NiAnimationKey_GuaranteeKeyAtStartAndEnd(NiAnimationKey::ROTKEY, value, &tmp2, &tmp, fStartTime, fEndTime);
        this->m_usNumRotKeys = (*(unsigned short*)&tmp);
        this->m_pkRotKeys = tmp2;
    }
    if (this->m_usNumPosKeys != 0)
    {
        int value2 = this->m_ePosType;
        tmp = this->m_usNumPosKeys;
        tmp2 = this->m_pkPosKeys;
        NiAnimationKey_GuaranteeKeyAtStartAndEnd(NiAnimationKey::POSKEY, value2, &tmp2, &tmp, fStartTime, fEndTime);
        this->m_usNumPosKeys = (*(unsigned short*)&tmp);
        this->m_pkPosKeys = tmp2;
    }
    if (this->m_usNumScaleKeys != 0)
    {
        int value3 = this->m_eScaleType;
        tmp = this->m_usNumScaleKeys;
        tmp2 = this->m_pkScaleKeys;
        NiAnimationKey_GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY, value3, &tmp2, &tmp, fStartTime, fEndTime);
        this->m_usNumScaleKeys = (*(unsigned short*)&tmp);
        this->m_pkScaleKeys = tmp2;
    }
}

// @f4 0x141c2f840  gamebryo/corelibs/nianimation/NiTransformData.cpp:244
// rewrite: frame (insights hand-0x142105bb0)

// src: PC_PDB_2019 0x141c2f840 (declaration types; members are read and written at byte offsets)

void NiObject_CreateDeepCopy(uint8_t*, uint8_t*);
void NiAnimationKey_CopySequence(int32_t, int32_t, uint8_t*, uint32_t, float, float, uint8_t*, uint8_t*);
void NiTransformData_ReplaceRotAnim(uint8_t*, uint8_t*, uint32_t, int32_t);
void NiTransformData_ReplacePosAnim(uint8_t*, uint8_t*, uint32_t, int32_t);
void NiTransformData_ReplaceScaleAnim(uint8_t*, uint8_t*, uint32_t, int32_t);

void NiTransformData_GetSequenceData(uint8_t* self, float fStartTime, float fEndTime, uint8_t* aspTransformData)
{
    uint64_t l38;
    uint64_t l30[1];
    uint32_t h8;
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t t0;
    uint16_t t1;
    uint64_t t2;
    int32_t interlockedDecrement;
    int32_t interlockedDecrement2;
    uint64_t t5;
    int32_t interlockedDecrement3;
    *(uint64_t*)(l30) = (uint64_t)0;
    NiObject_CreateDeepCopy(self, ((uint8_t*)l30));
    t0 = *(uint64_t*)(l30);
    if ((t0 != (uint64_t)0)) {
        _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    t1 = ((fields::NiTransformData *)self)->m_usNumRotKeys;
    l38 = (uint64_t)0;
    h8 = 0;
    if (((uint16_t)t1 != (uint16_t)0x0)) {
        NiAnimationKey_CopySequence(2, (int32_t)*(uint32_t *)&((fields::NiTransformData *)self)->m_eRotType, (uint8_t*)*(uint64_t *)&((fields::NiTransformData *)self)->m_pkRotKeys, (uint32_t)(uint16_t)t1, fStartTime, fEndTime, (uint8_t*)(uint8_t*)&l38, (uint8_t*)(uint8_t*)&h8);
        NiTransformData_ReplaceRotAnim((uint8_t*)v0, (uint8_t*)l38, h8, (int32_t)*(uint32_t *)&((fields::NiTransformData *)self)->m_eRotType);
    }
    if (((uint16_t)((fields::NiTransformData *)self)->m_usNumPosKeys != (uint16_t)0x0)) {
        NiAnimationKey_CopySequence(1, (int32_t)*(uint32_t *)&((fields::NiTransformData *)self)->m_ePosType, (uint8_t*)*(uint64_t *)&((fields::NiTransformData *)self)->m_pkPosKeys, (uint32_t)(uint16_t)((fields::NiTransformData *)self)->m_usNumPosKeys, fStartTime, fEndTime, (uint8_t*)(uint8_t*)&l38, (uint8_t*)(uint8_t*)&h8);
        NiTransformData_ReplacePosAnim((uint8_t*)v0, (uint8_t*)l38, h8, (int32_t)*(uint32_t *)&((fields::NiTransformData *)self)->m_ePosType);
    }
    if (((uint16_t)((fields::NiTransformData *)self)->m_usNumScaleKeys != (uint16_t)0x0)) {
        NiAnimationKey_CopySequence(0, (int32_t)*(uint32_t *)&((fields::NiTransformData *)self)->m_eScaleType, (uint8_t*)*(uint64_t *)&((fields::NiTransformData *)self)->m_pkScaleKeys, (uint32_t)(uint16_t)((fields::NiTransformData *)self)->m_usNumScaleKeys, fStartTime, fEndTime, (uint8_t*)(uint8_t*)&l38, (uint8_t*)(uint8_t*)&h8);
        NiTransformData_ReplaceScaleAnim((uint8_t*)v0, (uint8_t*)l38, h8, (int32_t)*(uint32_t *)&((fields::NiTransformData *)self)->m_eScaleType);
    }
    t2 = *(uint64_t*)(aspTransformData);
    if ((t2 != v0)) {
        if ((v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)v0 + 0x8));
            v1 = v0;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(aspTransformData) = v1;
        if ((t2 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))(t2);
            }
        }
        v2 = v1;
    } else {
        v2 = v0;
    }
    if ((v2 != (uint64_t)0)) {
        interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)v2 + 0x8));
        if ((interlockedDecrement2 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)v2) + 0x8))(v2);
        }
        v3 = v2;
    } else {
        v3 = (uint64_t)0;
    }
    t5 = *(uint64_t*)(l30);
    if ((t5 != (uint64_t)0)) {
        interlockedDecrement3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t5 + 0x8));
        if ((interlockedDecrement3 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t5) + 0x8))(t5);
        }
        v4 = t5;
    } else {
        v4 = (uint64_t)0;
    }
}

// @f4 0x141c2fa20  gamebryo/corelibs/nianimation/NiTransformData.cpp:186
namespace ns_NiTransformData_CleanRotAnim {
typedef void (*StoredCallback1)(uint64_t);
extern uint8_t NiAnimationKey_ms_deletes_12[];
void NiEulerRotKey_CleanUp(uint64_t);

void NiTransformData_CleanRotAnim(int64_t self,int64_t pkRotKeys,uint64_t uiRotKeys,int eType)

{

  if (pkRotKeys != 0) {

    if (eType == NiAnimationKey::EULERKEY) {

      NiEulerRotKey_CleanUp((uint64_t)(pkRotKeys));

    }

    (*reinterpret_cast<const StoredCallback1*>(((int64_t)((fields::NiTransformData *)self)->m_eRotType * 8 + reinterpret_cast<uintptr_t>(NiAnimationKey_ms_deletes_12))))((uint64_t)(pkRotKeys));

  }

  return;

}
}   // namespace ns_NiTransformData_CleanRotAnim

// @f4 0x141c2fa70  gamebryo/corelibs/nianimation/NiTransformData.cpp:290
// Same code as 0x14019c020 (matched). Original name unknown.
void NiTransformData_CreateObject();

void CreateNS_NiTransformData_Create(void)
{
    NiTransformData_CreateObject();
    return;
}

// @f4 0x141c2fa80
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiTransformData_dtor(void*, int);

void* NiTransformData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiTransformData_dtor(apArg1, apArg2);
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

// @f4 0x141c2fb70  gamebryo/corelibs/nianimation/NiTransformData.h:38
namespace ns_NiTransformData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiTransformData_ms_RTTI;

class NiTransformData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTransformData::GetRTTI() const
{
    return &NiTransformData_ms_RTTI;
}
}   // namespace ns_NiTransformData_GetRTTI

// @f4 0x141c2fb80  gamebryo/corelibs/nianimation/NiPosKey.inl:152
extern void* NiAnimationKey_ms_saves_6[];

void* NiPosKey_GetSaveFunction(int32_t index)
{
    return NiAnimationKey_ms_saves_6[index];
}

// @f4 0x141c2fb90  gamebryo/corelibs/nianimation/NiRotKey.inl:118
extern void* NiAnimationKey_ms_saves_12[];

void* NiRotKey_GetSaveFunction(int32_t index)
{
    return NiAnimationKey_ms_saves_12[index];
}

// @f4 0x142af13c0  gamebryo/corelibs/nianimation/NiTransformData.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTransformData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTransformData type by name.  src: STRING "NiTransformData"
void init_NiTransformData_ms_RTTI()
{
    NiRTTI_ctor(&NiTransformData_ms_RTTI, "NiTransformData", &NiObject_ms_RTTI);
}
