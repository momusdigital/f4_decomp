// Functions of bsshader/BSShaderTextureSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "shared/NiBinaryStream.h"
#include "shared/NiTNewInterface.h"
#include "NiPointer.h"
#include "types/NiGeometry.h"
#include "types/BSTriShape.h"
#include "types/NiStream.h"

// @f4 0x1427bcd50  bsshader/BSShaderTextureSet.cpp:32
namespace ns_BSTextureSet_LoadBinary {
void NiObject_LoadBinary();

void BSTextureSet_LoadBinary(void)
{
    NiObject_LoadBinary();
    return;
}
}   // namespace ns_BSTextureSet_LoadBinary

// @f4 0x1427bcd60  bsshader/BSShaderTextureSet.cpp:37
namespace ns_BSTextureSet_LinkObject {
void NiObject_LinkObject();

void BSTextureSet_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_BSTextureSet_LinkObject

// @f4 0x1427bcd70  bsshader/BSShaderTextureSet.cpp:42
namespace ns_BSTextureSet_RegisterStreamables {
void NiObject_RegisterStreamables();

void BSTextureSet_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_BSTextureSet_RegisterStreamables

// @f4 0x1427bcd80  bsshader/BSShaderTextureSet.cpp:47
void NiObject_SaveBinary();

void BSTextureSet_SaveBinary(void)
{
    NiObject_SaveBinary();
    return;
}

// @f4 0x1427bcd90  bsshader/BSShaderTextureSet.cpp:52
void NiObject_IsEqual();

void BSTextureSet_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}

// @f4 0x1427bcda0  bsshader/BSShaderTextureSet.cpp:92
namespace ns_BSTextureSet_GetTexture {
// src: PC_PDB_2019 0x1427bcda0
// Fallout 4's deferred texture lookup: when the prefetched resource handle is
// already resolved this stores its texture; otherwise it falls back to the
// texture set's own accessor for the requested texture type.


// src: PC_PDB_2019 (NiTexture)
class NiTexture : public NiRefObject
{
};


// src: PC_PDB_2019 (NiObject)
class NiObject : public NiRefObject
{
};

namespace BSTextureDB
{
    struct DBTraits;
}

namespace BSResource
{
    enum ErrorCode
    {
        kErrorNone = 0
    };

    template <class TDB>
    class EntryDB;

    template <class TDB, class TEntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // src: PC_PDB_2019 (BSResource::Entry); the resolved value sits at +0x20.
    template <class TValue, class TArgs>
    class Entry
    {
    public:
        uint8_t unknown000[0x20];
        TValue value;
    };

    // src: PC_PDB_2019 (BSResource::RHandleType): a strong reference to a database entry.
    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        TEntry* pEntry;
    };
}

namespace BSTextureDB
{
    typedef BSResource::Entry<NiPointer<NiTexture>,
        BSResource::EntryDBTraits<BSTextureDB::DBTraits,
            BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;
    typedef BSResource::RHandleType<TextureEntry,
        BSResource::EntryDB<BSTextureDB::DBTraits> > TextureHandle;

    BSResource::ErrorCode WaitFor(const TextureHandle& arHandle, bool abWait);
}

namespace BSShaderProperty
{
    enum TextureTypeEnum
    {
        kTextureTypeNone = 0
    };
}

// src: RTTI (BSTextureSet, virtual function slot 42).
class BSTextureSet : public NiObject
{
public:
    // The interface's remaining virtual slots are the other texture accessors;
    // they are declared in order so that the two below land on slots 42 and 43.
    virtual void GetRTTI();
    virtual void Slot01();
    virtual void Slot02();
    virtual void IsSwitchNode();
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
    virtual void GetTextureFilenameFS();
    virtual void GetTextureFilename();

    virtual void GetTexture(const BSTextureDB::TextureHandle& arPrefetchedHandle,
        BSShaderProperty::TextureTypeEnum aiType,
        NiPointer<NiTexture>& aspTexture,
        bool abSRGB) const;

    // The texture set's own lookup, used when the prefetched handle has no
    // texture ready yet.
    virtual void ApplyTexture(BSShaderProperty::TextureTypeEnum aiType,
        NiPointer<NiTexture>& aspTexture,
        bool abSRGB) const;
};

void BSTextureSet::GetTexture(const BSTextureDB::TextureHandle& arPrefetchedHandle,
    BSShaderProperty::TextureTypeEnum aiType,
    NiPointer<NiTexture>& aspTexture,
    bool abSRGB) const
{
    if (arPrefetchedHandle.pEntry != 0
        && BSTextureDB::WaitFor(arPrefetchedHandle, true) == BSResource::kErrorNone)
        aspTexture = arPrefetchedHandle.pEntry->value;
    else
        ApplyTexture(aiType, aspTexture, abSRGB);
}
}   // namespace ns_BSTextureSet_GetTexture

// @f4 0x1427bce40  bsshader/BSShaderTextureSet.cpp:66
namespace ns_BSTextureSet_AttemptPrefetch {
class NiTexture;

class BSShaderProperty {
public:
    enum TextureTypeEnum : int;
};

extern __declspec(thread) bool bAllowDegrade;

namespace BSResource {
enum ErrorCode : int;

template <class T, class A>
class Entry;

template <class T>
class EntryDB;

template <class DB, class DBEntry>
struct EntryDBTraits {
    struct CArgs;
};

template <class E, class DB>
class RHandleType {
public:
    E* pEntry;
};
}  // namespace BSResource

namespace BSTextureDB {
struct DBTraits;

class NameContext {
public:
    NameContext(const char* name) throw();
    ~NameContext() throw();

    char m_buffer[260];
    const char* m_resolved;
};

BSResource::ErrorCode RequestStreamerPrefetch(
    const char* name,
    BSResource::RHandleType<
        BSResource::Entry<NiPointer<NiTexture>,
                          BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
        BSResource::EntryDB<DBTraits> >& handle,
    bool useAlternate, unsigned int levelA, unsigned int priority, bool bSRGB, bool flag) throw();
}  // namespace BSTextureDB

class NiTexture {
public:
    static unsigned int QLoadLevel() throw();
};

typedef BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiTexture>,
                      BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSTextureDB::DBTraits> >
    TextureHandle;

class BSTextureSet {
public:
    struct PrefetchArgs {
        BSShaderProperty::TextureTypeEnum eTextureType;
        bool bSRGB;
    };

    void AttemptPrefetch(TextureHandle* apOutHandles, PrefetchArgs const* apArgsA, unsigned int auiArgCount,
                         unsigned int auiPriority) const;
};

typedef const char* (*TextureNameFn)(const BSTextureSet* self, int textureType);

// src: PC_PDB_2019 0x1427bce40
void BSTextureSet::AttemptPrefetch(TextureHandle* apOutHandles, PrefetchArgs const* apArgsA,
                                   unsigned int auiArgCount, unsigned int auiPriority) const {
    if (auiArgCount == 0) {
        return;
    }

    PrefetchArgs const* args = apArgsA;
    size_t remaining = auiArgCount;
    do {
        const int textureType = args->eTextureType;
        const bool bSRGB = args->bSRGB;
        TextureNameFn* vtbl = *(TextureNameFn* const*)this;
        const char* name = vtbl[41](this, textureType);
        if (name != nullptr) {
            BSTextureDB::NameContext ctx(name);
            const char* resolved = ctx.m_resolved;
            BSTextureDB::RequestStreamerPrefetch(resolved, apOutHandles[textureType], textureType == 4,
                                                 NiTexture::QLoadLevel(), auiPriority, bSRGB, bAllowDegrade);
        }
        ++args;
    } while (--remaining != 0);
}
}   // namespace ns_BSTextureSet_AttemptPrefetch

// @f4 0x1427bcf70  bsshader/BSShaderTextureSet.cpp:118
namespace ns_BSTextureSet_GetTextureFileID {
extern "C" void BSTextureDB_NameContext_ctor(void* self, void* obj);
extern "C" void* BSResource_ID_ctor_char_BSResourceID(void* self, void* a);
extern "C" void BSTextureDB_NameContext_dtor(void* self);

struct BSTextureSet {
    uint8_t unk00[0x148];
};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

extern "C" bool BSTextureSet_GetTextureFileID(BSTextureSet* self, void* aiType, ID* arResult)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void* (*Fn_148)(BSTextureSet*, void*);
    void* rax = reinterpret_cast<Fn_148>(vtbl[0x148 / 8])(self, aiType);
    bool bl = rax != nullptr;
    if (bl) {
        uint8_t buf[0x120];
        BSTextureDB_NameContext_ctor(buf + 0x10, rax);
        void* rdx = *reinterpret_cast<void**>(buf + 0x118);
        void* rax2 = BSResource_ID_ctor_char_BSResourceID(buf, rdx);
        uint8_t* p = static_cast<uint8_t*>(rax2);
        arResult->uiDir = *reinterpret_cast<uint32_t*>(p + 8);
        uint32_t ecx = *reinterpret_cast<uint32_t*>(p);
        uint64_t rdx2 = *reinterpret_cast<uint32_t*>(p + 4);
        rdx2 <<= 0x20;
        rdx2 |= ecx;
        *reinterpret_cast<uint32_t*>(arResult) = static_cast<uint32_t>(rdx2);
        rdx2 >>= 0x20;
        arResult->uiExt = static_cast<uint32_t>(rdx2);
        BSTextureDB_NameContext_dtor(buf + 0x10);
    }
    return bl;
}
}   // namespace ns_BSTextureSet_GetTextureFileID

// @f4 0x1427bd000  bsshader/BSShaderTextureSet.cpp:133
namespace ns_BSTextureSet_CompareTextureNames {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

struct Vtbl {
    uint8_t unk00[0x148];
    const char* (__fastcall* get)(void* self, uint32_t id);
};

struct BSTextureSet {
    Vtbl* vtable;
};

extern "C" bool BSTextureSet_CompareTextureNames(BSTextureSet* apLhs, BSTextureSet* apRhs, uint32_t aeType)
{
    const char* a = apLhs->vtable->get(apLhs, aeType);
    const char* b = apRhs->vtable->get(apRhs, aeType);
    if (a != b) {
        if (a == nullptr || b == nullptr) {
            return false;
        }
        if (_stricmp(a, b) != 0) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_BSTextureSet_CompareTextureNames

// @f4 0x1427bd080  bsshader/BSShaderTextureSet.cpp:150
namespace ns_BSShaderTextureSet_LoadBinary {

// The binary input of a stream.
struct NiBinaryStream
{
    virtual void unk00();
    virtual void unk01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size); // slot 5

    uint64_t m_uiAbsoluteCurrentPos; // 0x08
};

// src: RTTI
class NiStream
{
public:
    void LoadCStringAsFixedString(BSFixedString* string); // reads a string

    uint8_t                unk000[0x398];
    NiBinaryStream* input; // 0x398
};

// src: RTTI
class BSShaderTextureSet
{
public:
    void LoadBinary(NiStream& stream);

    uint8_t                 unk00[0x10];
    BSFixedString textures[1]; // 0x10
};

void NiObject_LoadBinary(BSShaderTextureSet* object, NiStream* stream); // base class load

// Loads the texture paths: a count, then one string per texture.
void BSShaderTextureSet::LoadBinary(NiStream& kStream)
{
    NiObject_LoadBinary(this, &kStream);
    NiBinaryStream* in = kStream.input;
    int32_t count = 0;
    in->m_uiAbsoluteCurrentPos += in->Read(&count, 4);
    for (int32_t i = 0; i < count; ++i)
    {
        kStream.LoadCStringAsFixedString(&textures[i]);
    }
}
}   // namespace ns_BSShaderTextureSet_LoadBinary

// @f4 0x1427bd110  bsshader/BSShaderTextureSet.cpp:161
namespace ns_BSShaderTextureSet_LinkObject {
void NiObject_LinkObject();

void BSShaderTextureSet_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_BSShaderTextureSet_LinkObject

// @f4 0x1427bd120  bsshader/BSShaderTextureSet.cpp:166
namespace ns_BSShaderTextureSet_RegisterStreamables {
void NiObject_RegisterStreamables();

void BSShaderTextureSet_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_BSShaderTextureSet_RegisterStreamables

// @f4 0x1427bd130  bsshader/BSShaderTextureSet.cpp:171
namespace ns_BSShaderTextureSet_SaveBinary {
// src: modding community (NiBinaryStream: Write is slot 6, the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Seek(); virtual void GetPosition(); virtual void GetBufferInfo();
    virtual void DoRead();
    virtual size_t Write(const void* buffer, size_t bytes);   // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x3a0];
    NiBinaryStream* m_pkOstr;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void TextureSetSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSShaderTextureSet@@); the fields this function saves
struct BSShaderTextureSet {
    uint8_t unk00[0x10];
    uint8_t textures[10][8];   // 10 (ten BSFixedString paths)
};

void NiObject_SaveBinary(BSShaderTextureSet* set, NiStream& stream);   // NiObject::SaveBinary
const char* BSFixedString_QString(const void* path);                                // BSFixedString::c_str
void NiStream_SaveCString(NiStream& stream, const char* text);             // NiStream::SaveCString

// src: RTTI (slot 30 of BSShaderTextureSet's vtable) and Gamebryo (SaveBinary): the base object, the texture count
// (10), then each texture path.
void SaveBinary(BSShaderTextureSet* set, NiStream& stream)
{
    NiObject_SaveBinary(set, stream);
    uint32_t count = 10;
    TextureSetSaveBinary(stream, count);
    for (uint32_t i = 0; i < 10; ++i) {
        NiStream_SaveCString(stream, BSFixedString_QString(set->textures[i]));
    }
}
}   // namespace ns_BSShaderTextureSet_SaveBinary

// @f4 0x1427bd1c0  bsshader/BSShaderTextureSet.cpp:181
class BSShaderTextureSet;

bool BSShaderTextureSet_IsEqual(const BSShaderTextureSet*)
{
    return false;
}

// @f4 0x1427bd2b0  bsshader/BSShaderTextureSet.cpp:202
namespace ns_BSShaderTextureSet_GetTextureFilenameFS {

// Texture set of a shader property: reference-counted object with one path per texture slot.  src: RTTI
class BSShaderTextureSet {
public:
    BSFixedString* GetTextureFilenameFS(int texture);

    const void* const* vtable;
    uint32_t refCount;
    BSFixedString textures[10];
};

// Returns the path stored for a texture slot.
BSFixedString* BSShaderTextureSet::GetTextureFilenameFS(int aiType)
{
    return &textures[aiType];
}
}   // namespace ns_BSShaderTextureSet_GetTextureFilenameFS

// @f4 0x1427bd2d0  bsshader/BSShaderTextureSet.cpp:197
namespace ns_BSShaderTextureSet_GetTextureFilename {
struct BSShaderTextureSet {
    char pad00[0x10];
    char entries[1][8];  // 10
};
void BSFixedString_QString(void* entry);

// Calls BSFixedString_QString on 8-byte entry index of the array at +0x10.
void BSShaderTextureSet_GetTextureFilename(BSShaderTextureSet* object, int32_t aiType)
{
    BSFixedString_QString(object->entries[aiType]);
}
}   // namespace ns_BSShaderTextureSet_GetTextureFilename

// @f4 0x1427bd2f0  bsshader/BSShaderTextureSet.cpp:217
namespace ns_BSShaderTextureSet_GetTexture {

// src: RTTI (NiObject)
class NiObject : public NiRefObject {
};

// src: RTTI (NiTexture)
class NiTexture : public NiObject {
};

// src: PDB 1.10.155 (BSShaderProperty::TextureTypeEnum)
class BSShaderProperty {
public:
    enum TextureTypeEnum { TEXTYPE_DIFFUSE = 0, TEXTYPE_NORMAL = 1, TEXTYPE_GLOW = 2, TEXTYPE_HEIGHT = 3, TEXTYPE_ENV = 4 };
};

// src: PDB 1.10.155 (BSShaderTextureSet: size 0x60, GetTextureFilename at vtable offset 0x148, GetTexture at 0x158; the texture-name array at +0x10 is left as a gap)
class BSShaderTextureSet : public NiObject {
public:
    virtual ~BSShaderTextureSet();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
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
    virtual void GetTextureFilenameFS();
    virtual const char* GetTextureFilename(BSShaderProperty::TextureTypeEnum aiType) const;
    virtual void unknown150();
    virtual void GetTexture(BSShaderProperty::TextureTypeEnum aiType, NiPointer<NiTexture>& aspTexture, bool abSRGB) const;

    unsigned char unknownData010[0x50];
};

// src: PDB 1.10.155 (BSShaderManager::GetTexture, static: const char*, bool, NiPointer<NiTexture>&, bool, bool, bool)
class BSShaderManager {
public:
    static void GetTexture(const char*, bool, NiPointer<NiTexture>&, bool, bool, bool);
};

extern __declspec(thread) bool bAllowDegrade;
extern NiPointer<NiTexture> BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
extern NiPointer<NiTexture> BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;

// src: PC_PDB_2019 0x1427bd2f0
void BSShaderTextureSet::GetTexture(BSShaderProperty::TextureTypeEnum aiType, NiPointer<NiTexture>& aspTexture, bool abSRGB) const
{
    const char* pcName = GetTextureFilename(aiType);
    if (pcName && *pcName) {
        BSShaderManager::GetTexture(pcName, true, aspTexture, aiType == BSShaderProperty::TEXTYPE_ENV, abSRGB, bAllowDegrade);
        return;
    }
    aspTexture = abSRGB ? BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject : BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
}
}   // namespace ns_BSShaderTextureSet_GetTexture

// @f4 0x1427bd3c0  bsshader/BSShaderTextureSet.cpp:240
namespace ns_BSShaderTextureSet_SetTextureFilename {

struct BSShaderTextureSet
{
    void* dispatch;
    uint64_t referenceState;
    BSFixedString paths[8];

    void BSShaderTextureSet_SetTextureFilename(int32_t slot, const char* path);
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(BSFixedString* path, const char* text);
void BSFixedString_operator_shl(BSFixedString* path, const char* text);
void BSFixedString_operator_assign(BSFixedString* path, const BSFixedString* source);
void atexit_BSFixedString_QEmptyString_empty();
void atexit_atonexit(void (*cleanup)());

void BSShaderTextureSet::BSShaderTextureSet_SetTextureFilename(int32_t aiType, const char* apFilename)
{
    if (apFilename && *apFilename)
        return BSFixedString_operator_shl(&paths[aiType], apFilename);

    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_operator_assign(&paths[aiType], &BSFixedString_QEmptyString_empty);
}
}   // namespace ns_BSShaderTextureSet_SetTextureFilename

// @f4 0x1427bd450  bsshader/BSShaderTextureSet.cpp:253
namespace ns_BSShaderTextureSet_CopyTextureFileNames {
// Refcounted slot assignment: *dst = *src (src: callee at 0x141b41ed0).
void BSFixedString_operator_assign(void** dst, void** src);

struct BSShaderTextureSet {
    uint64_t m_header[2];
    void* m_slots[10];
    void CopyTextureFileNames(BSShaderTextureSet* other);
};

void BSShaderTextureSet::CopyTextureFileNames(BSShaderTextureSet* arRhs)
{
    for (int i = 0; i < 10; ++i) {
        BSFixedString_operator_assign(&m_slots[i], &arRhs->m_slots[i]);
    }
}
}   // namespace ns_BSShaderTextureSet_CopyTextureFileNames

// @f4 0x1427bd4a0  bsshader/BSShaderTextureSet.cpp:23
namespace ns_BSShaderTextureSet_SetAllowDegradeOverride {
// The thread-local byte written by the setter.  src: reasoned name
extern "C" __declspec(thread) uint8_t bAllowDegrade;

// Stores the flag in this thread's slot.  src: reasoned name
void ThreadFlag_Set(uint8_t aAllowDegrade)
{
    bAllowDegrade = aAllowDegrade;
}
}   // namespace ns_BSShaderTextureSet_SetAllowDegradeOverride

// @f4 0x1427bd4d0  bsshader/BSShaderTextureSet.cpp:147
void BSShaderTextureSet_CreateObject();

void CreateNS_BSShaderTextureSet_Create(void)
{
    BSShaderTextureSet_CreateObject();
    return;
}

// @f4 0x1427bd4e0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSShaderTextureSet_lambda_5536399b_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1427bd4f0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSShaderTextureSet_lambda_5536399b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x1427bd580  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderTextureSet_lambda_1db17da3_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShaderTextureSet_lambda_1db17da3_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSShaderTextureSet_lambda_1db17da3_operator_call

// @f4 0x1427bd5a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderTextureSet_lambda_1db17da3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShaderTextureSet_lambda_1db17da3_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSShaderTextureSet_lambda_1db17da3_helper_func_cdecl

// @f4 0x1427bd5d0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
namespace ns_NiBinaryStreamSave_BSShaderProperty_TextureTypeEnum {

// src: RTTI
class BSShaderProperty {
public:
    // src: modding community (Buffout 4 PDB)
    enum TextureTypeEnum {
    };
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& os, T* pValue, uint32_t uiNumEls)
{
    uint32_t elementSize = sizeof(T);
    os.Write(pValue, uiNumEls * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<BSShaderProperty::TextureTypeEnum>(NiBinaryStream& stream, BSShaderProperty::TextureTypeEnum* values, uint32_t count)
{
    uint32_t elementSize = sizeof(BSShaderProperty::TextureTypeEnum);
    stream.Write(values, count * elementSize);
}
}   // namespace ns_NiBinaryStreamSave_BSShaderProperty_TextureTypeEnum

// @f4 0x1427bd600  gamebryo/corelibs/nimain/NiStream.inl:48
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void NiStreamSaveBinary_BSShaderProperty_TextureTypeEnum(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveBinary_BSShaderProperty_TextureTypeEnum(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}

// @f4 0x142b49ba0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet

// @f4 0x142b49bb0  bsshader/BSShaderTextureSet.cpp:141
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSShaderTextureSet_ms_RTTI;
extern TypeInfo BSTextureSet_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderTextureSet type by name.  src: STRING "BSShaderTextureSet"
void init_BSShaderTextureSet_ms_RTTI()
{
    NiRTTI_ctor(&BSShaderTextureSet_ms_RTTI, "BSShaderTextureSet", &BSTextureSet_ms_RTTI);
}

// @f4 0x142b49bd0  bsshader/BSShaderTextureSet.cpp:18
namespace ns_init_BSTextureSet_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTextureSet_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTextureSet type by name.  src: STRING "BSTextureSet"
void init_BSTextureSet_ms_RTTI()
{
    NiRTTI_ctor(&BSTextureSet_ms_RTTI, "BSTextureSet", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSTextureSet_ms_RTTI

// @f4 0x142c07fd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet
