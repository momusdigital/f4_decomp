// Functions of gamebryo/corelibs/nianimation/BSAnimNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include "shared/NiBinaryStream.h"
#include "shared/VirtualObject.h"
#include "types/NiStream.h"

// @f4 0x141c47c80  gamebryo/corelibs/nianimation/BSAnimNote.cpp:66
namespace ns_BSAnimNote_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
    NiBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSAnimNote@@); the two fields this function streams
struct BSAnimNote {
    void* vtable;
    void* unk08;
    uint32_t eType;  // 10
    uint32_t fTime;  // 14
};

void NiObject_LoadBinary(BSAnimNote* object, NiStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSAnimNote) and RTTI. Streams the base part, then
// the fields at +0x10 and +0x14.
void LoadBinary(BSAnimNote* object, NiStream& arStream)
{
    NiObject_LoadBinary(object, arStream);
    PairLoadBinary(arStream, object->eType);
    PairLoadBinary(arStream, object->fTime);
}
}   // namespace ns_BSAnimNote_LoadBinary

// @f4 0x141c47cf0  gamebryo/corelibs/nianimation/BSAnimNote.cpp:78
void NiObject_LinkObject();

void BSAnimNote_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141c47d00  gamebryo/corelibs/nianimation/BSAnimNote.cpp:90
unsigned char NiObject_RegisterStreamables();

bool BSAnimNote_RegisterStreamables()
{
    unsigned char result = NiObject_RegisterStreamables();
    return result != 0;
}

// @f4 0x141c47d20  gamebryo/corelibs/nianimation/BSAnimNote.cpp:104
namespace ns_BSAnimNote_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
    NiBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSAnimNote@@); the two fields this function streams
struct BSAnimNote {
    void* vtable;
    void* unk08;
    uint32_t eType;  // 10
    uint32_t fTime;  // 14
};

void NiObject_SaveBinary(BSAnimNote* object, NiStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSAnimNote) and RTTI. Streams the base part, then
// the fields at +0x10 and +0x14.
void SaveBinary(BSAnimNote* object, NiStream& arStream)
{
    NiObject_SaveBinary(object, arStream);
    PairSaveBinary(arStream, object->eType);
    PairSaveBinary(arStream, object->fTime);
}
}   // namespace ns_BSAnimNote_SaveBinary

// @f4 0x141c47de0  gamebryo/corelibs/nianimation/BSAnimNote.cpp:40
class BSAnimNote;

BSAnimNote* BSAnimNote_CreateClone(BSAnimNote* self)
{
    return self;
}

// @f4 0x141c47df0  gamebryo/corelibs/nianimation/BSAnimNote.cpp:50
namespace ns_BSAnimNote_CopyMembers {
struct BSAnimNote;
struct Arg1;

struct BSAnimNote
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int fTime;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

void NiObject_CopyMembers();

void BSAnimNote::CopyMembers(Arg1* pDest)
{
	NiObject_CopyMembers();
	pDest->u10 = u10;
	unsigned int u142 = fTime;
	pDest->u14 = u142;
}
}   // namespace ns_BSAnimNote_CopyMembers

// @f4 0x141c47e30  gamebryo/corelibs/nianimation/BSAnimNote.cpp:30
namespace ns_BSAnimNote_dtor {
struct BSAnimNote {
    void* m_vt;
};
extern "C" char NiRefObject_vftable;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void BSAnimNote_dtor(BSAnimNote* self) { self->m_vt = &NiRefObject_vftable; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace ns_BSAnimNote_dtor

// @f4 0x141c47e50  gamebryo/corelibs/nianimation/BSAnimNote.cpp:155
namespace ns_BSAnimNote_ParseTextKey {
// BSAnimNote is not in the shared headers yet; only the fields this
// function touches are declared here.
class BSAnimNote
{
public:
    bool ParseTextKey(uint32_t* value);

    void* unk00;
    uint32_t m_uiRefCount;
    uint32_t unk0C;
    uint32_t eType;
    uint32_t fTime;
};

static_assert(offsetof(BSAnimNote, fTime) == 0x14, "field offset");

// Copies a 32-bit value from the caller's buffer into the note and
// reports success.
bool BSAnimNote::ParseTextKey(uint32_t* apTextKey)
{
    fTime = *apTextKey;
    return true;
}
}   // namespace ns_BSAnimNote_ParseTextKey

// @f4 0x141c47e60  gamebryo/corelibs/nianimation/BSAnimNote.cpp:219
namespace ns_BSAnimNotes_LoadBinary {
class Stream;

class NiBinaryStream
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(void* buffer, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream
{
public:
    uint64_t unk000[115];
    NiBinaryStream* m_pkIstr;   // 398
};

struct BSAnimNotes
{
    uint8_t field00[0x10];
    void** NoteA;       // 10
    uint16_t usNumNotes;     // 18
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
void NiObject_LoadBinary(void*,Stream*);
void NiStream_ReadLinkID(NiStream* stream);
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct ArrayItem
{
    void* value;
    static void* operator new[](size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
};

static inline void ReadBytes(NiStream* stream, void* buffer, uint32_t size)
{
    NiBinaryStream* r = stream->m_pkIstr;
    r->m_uiAbsoluteCurrentPos += r->DoRead(buffer, size);
}

void BSAnimNotes_LoadBinary(BSAnimNotes* self, NiStream& arStream)
{
    NiObject_LoadBinary(self, (Stream*)&arStream);
    ReadBytes(&arStream, &self->usNumNotes, 2);
    if (self->usNumNotes != 0)
        self->NoteA = (void**)new ArrayItem[self->usNumNotes];
    for (int i = 0; i < self->usNumNotes; ++i)
        NiStream_ReadLinkID(&arStream);
}
}   // namespace ns_BSAnimNotes_LoadBinary

// @f4 0x141c47f30  gamebryo/corelibs/nianimation/BSAnimNote.cpp:238
namespace ns_BSAnimNotes_LinkObject {
class NiStream;

// src: RTTI (.?AVBSAnimNote@@) and the modding community (NiRefObject: reference count at +0x08)
class BSAnimNote {
public:
    virtual ~BSAnimNote();

    volatile long refCount;  // 08
};

BSAnimNote* NiStream_GetObjectFromLinkID(NiStream& stream);  // NiStream::GetObjectFromLinkID

// src: RTTI (.?AVBSAnimNotes@@); fields from this function
class BSAnimNotes {
public:
    virtual ~BSAnimNotes();

    void* unk08;
    BSAnimNote** notes;   // 10
    uint16_t noteCount;   // 18
};

void NiObject_LinkObject(BSAnimNotes* notes, NiStream& stream);  // NiObject::LinkObject

// src: modding community (NiObject::LinkObject, slot 28, overridden by BSAnimNotes) and RTTI. Resolves every note
// from the stream and takes a reference on it.
void LinkObject(BSAnimNotes* notes, NiStream& arStream)
{
    NiObject_LinkObject(notes, arStream);
    for (int i = 0; i < notes->noteCount; ++i) {
        notes->notes[i] = NiStream_GetObjectFromLinkID(arStream);
        _InterlockedIncrement(&notes->notes[i]->refCount);
    }
}
}   // namespace ns_BSAnimNotes_LinkObject

// @f4 0x141c47fb0  gamebryo/corelibs/nianimation/BSAnimNote.cpp:258
namespace ns_BSAnimNotes_RegisterStreamables {
class NiStream;

// src: RTTI (.?AVBSAnimNote@@) seen through NiObject's RegisterStreamables (vtable slot 29); a separate stand-in name
// because another function of this file declares BSAnimNote without its virtual functions.
class BSAnimNote {
public:
    virtual ~BSAnimNote();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual bool RegisterStreamables(NiStream& stream);
};

// src: RTTI (.?AVBSAnimNotes@@), the same layout another function of this file declares as BSAnimNotes
struct BSAnimNotes {
    void* vtable;
    void* unk08;
    BSAnimNote** NoteA;  // 10
    uint16_t usNumNotes;          // 18
};

bool NiObject_RegisterStreamables(BSAnimNotes* notes, NiStream& stream);  // NiObject::RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by BSAnimNotes) and RTTI. Registers the
// base object, then each note while every registration so far has succeeded.
bool RegisterStreamables(BSAnimNotes* notes, NiStream& arStream)
{
    bool result = true;
    if (!NiObject_RegisterStreamables(notes, arStream)) {
        result = false;
    }
    for (int i = 0; i < notes->usNumNotes && result; ++i) {
        result = notes->NoteA[i]->RegisterStreamables(arStream);
    }
    return result;
}
}   // namespace ns_BSAnimNotes_RegisterStreamables

// @f4 0x141c48030  gamebryo/corelibs/nianimation/BSAnimNote.cpp:276
namespace ns_BSAnimNotes_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    NiBinaryStream* input;   // 398
    NiBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    NiBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    NiBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

class NiObject;

// src: modding community (NiStream: SaveLinkID is vtable slot 11; its output stream at +0x3A0)
class NiStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void RegisterFixedString();
    virtual void RegisterSaveObject();
    virtual void ChangeObject();
    virtual void GetLinkIDFromObject();
    virtual void SaveLinkID(NiObject* object);  // slot 11

    uint8_t unk008[0x3a0 - 8];
    NiBinaryStream* output;  // 3A0
};

// src: RTTI (.?AVBSAnimNotes@@, a NiObject); fields from this function
struct BSAnimNotes {
    void* vtable;
    void* unk08;
    NiObject** NoteA;      // 10
    uint16_t noteCount;    // 18
};

void NiObject_SaveBinary(BSAnimNotes* notes, NiStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSAnimNotes) and RTTI. Saves the base part,
// the note count, and a link to each note.
void SaveBinary(BSAnimNotes* notes, NiStream& arStream)
{
    NiObject_SaveBinary(notes, arStream);
    NiBinaryStream* output = arStream.output;
    output->bytesDone += output->Write(&notes->noteCount, sizeof(notes->noteCount));
    for (unsigned int i = 0; i < notes->noteCount; ++i) {
        arStream.SaveLinkID(notes->NoteA[i]);
    }
}
}   // namespace ns_BSAnimNotes_SaveBinary

// @f4 0x141c480c0  gamebryo/corelibs/nianimation/BSAnimNote.cpp:292
void NiObject_IsEqual();

void BSAnimNotes_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}

// @f4 0x141c480d0  gamebryo/corelibs/nianimation/BSAnimNote.cpp:165
namespace ns_BSAnimNotes_CreateObject {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiObject_ctor_
{
public:
    NiObject_ctor_() throw();
    virtual void Slot0();
    long references;
    char unknown0c[4];
};

class BSAnimNote;

class NiObject : public NiObject_ctor_ {};

class BSAnimNotes : public NiObject
{
public:
    BSAnimNotes() throw() : NoteA(0), usNumNotes(0) {}
    virtual void Slot0();

    static NiObject* CreateObject();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    BSAnimNote** NoteA;         // 0x10
    uint16_t usNumNotes;        // 0x18
};

// src: PC_PDB_2019 0x141c480d0
NiObject* BSAnimNotes::CreateObject()
{
    ScopedMemoryContext context(0x74);
    return new BSAnimNotes;
}
}   // namespace ns_BSAnimNotes_CreateObject

// @f4 0x141c48190  gamebryo/corelibs/nianimation/BSAnimNote.cpp:196
class BSAnimNotes;

BSAnimNotes* BSAnimNotes_CreateClone(BSAnimNotes* self)
{
    return self;
}

// @f4 0x141c481a0  gamebryo/corelibs/nianimation/BSAnimNote.cpp:206
namespace ns_BSAnimNotes_CopyMembers {
class NiCloningProcess;
class BSAnimNote;

// src: PC_PDB_2019 0x141c481a0
class NiObject : public NiRefObject
{
public:
    void CopyMembers(NiObject* pDest, NiCloningProcess& arCloneData);
};

class BSAnimNotes : public NiObject
{
public:
    void CopyMembers(BSAnimNotes* pDest, NiCloningProcess& arCloneData);

    BSAnimNote** NoteA;
    unsigned short usNumNotes;
};

// src: PC_PDB_2019 0x141c481a0
void BSAnimNotes::CopyMembers(BSAnimNotes* pDest, NiCloningProcess& arCloneData)
{
    NiObject::CopyMembers(pDest, arCloneData);
}
}   // namespace ns_BSAnimNotes_CopyMembers

// @f4 0x141c481b0  gamebryo/corelibs/nianimation/BSAnimNote.cpp:173
namespace ns_BSAnimNotes_ctor {
struct BSAnimNotes
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 NoteA;
	unsigned short usNumNotes;
};
extern void* BSAnimNotes_vftable[];
void NiObject_ctor(BSAnimNotes* apThis);

BSAnimNotes* BSAnimNotes_ctor(BSAnimNotes* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = BSAnimNotes_vftable;
	apThis->NoteA = 0;
	apThis->usNumNotes = 0;
	return apThis;
}
}   // namespace ns_BSAnimNotes_ctor

// @f4 0x141c481f0  gamebryo/corelibs/nianimation/BSAnimNote.cpp:179
namespace ns_BSAnimNotes_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();

    volatile long refCount;   // 0x08
};

class BSAnimNote
{
public:
    virtual ~BSAnimNote() throw();
};

// src: RTTI
class BSAnimNotes : public NiRefObject
{
public:
    virtual ~BSAnimNotes() throw();

    BSAnimNote** notes;   // 0x10
    uint16_t count;       // 0x18
};

BSAnimNotes::~BSAnimNotes() throw()
{
    for (uint32_t i = 0; i < count; ++i)
    {
        BSAnimNote* note = notes[i];
        if (note)
            delete note;
    }
    BSAnimNote** data = notes;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(data, false);
}
}   // namespace ns_BSAnimNotes_dtor

// @f4 0x141c482c0  gamebryo/corelibs/nianimation/BSAnimNote.cpp:165
// Same code as 0x14019c020 (matched). Original name unknown.
void BSAnimNotes_CreateObject();

void CreateNS_BSAnimNotes_Create(void)
{
    BSAnimNotes_CreateObject();
    return;
}

// @f4 0x141c482d0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_BSAnimNote_AnimNoteType {
struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(uint64_t value, uint64_t count);
    uint64_t m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_BSAnimNote_AnimNoteType(NiBinaryStream* is, uint64_t apValue, uint32_t auiNumEls)
{
    is->m_uiAbsoluteCurrentPos += is->DoRead(apValue, (uint64_t)auiNumEls << 2);
}
}   // namespace ns_NiBinaryStreamLoad_BSAnimNote_AnimNoteType

// @f4 0x141c482f0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
// The same machine code as NiBinaryStreamSave<uint>(NiBinaryStream&,uint*,uint) (0x140541140); the declarations below are named after that copy's types.


// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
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
void NiBinaryStreamSave_BSAnimNote_AnimNoteType(NiBinaryStream& stream, uint32_t* values, uint32_t count)
{
    uint32_t elementSize = sizeof(uint32_t);
    stream.Write(values, count * elementSize);
}

// @f4 0x141c48320  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_BSAnimNote_AnimNoteType {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiStreamLoadBinary_BSAnimNote_AnimNoteType(char* kStream, void* value)
{
	NiBinaryStream* pStream = *reinterpret_cast<NiBinaryStream**>(kStream + 0x398);
	pStream->m_uiAbsoluteCurrentPos += pStream->Read(value, 4);
}
}   // namespace ns_NiStreamLoadBinary_BSAnimNote_AnimNoteType

// @f4 0x141c48350  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_BSAnimNote_AnimNoteType {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveBinary_BSAnimNote_AnimNoteType(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_BSAnimNote_AnimNoteType

// @f4 0x141c48380
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSAnimNotes_dtor(void*, int);

void* BSAnimNotes_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSAnimNotes_dtor(apArg1, apArg2);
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

// @f4 0x141c483e0  gamebryo/corelibs/nianimation/BSAnimNote.h:84
namespace ns_BSAnimNotes_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSAnimNotes_ms_RTTI;

class BSAnimNotes {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSAnimNotes::GetRTTI() const
{
    return &BSAnimNotes_ms_RTTI;
}
}   // namespace ns_BSAnimNotes_GetRTTI

// @f4 0x142af1d50  gamebryo/corelibs/nianimation/BSAnimNote.cpp:28
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSAnimNote_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSAnimNote type by name.  src: STRING "BSAnimNote"
void init_BSAnimNote_ms_RTTI()
{
    NiRTTI_ctor(&BSAnimNote_ms_RTTI, "BSAnimNote", &NiObject_ms_RTTI);
}

// @f4 0x142af1d70  gamebryo/corelibs/nianimation/BSAnimNote.cpp:163
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSAnimNotes_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSAnimNotes type by name.  src: STRING "BSAnimNotes"
void init_BSAnimNotes_ms_RTTI()
{
    NiRTTI_ctor(&BSAnimNotes_ms_RTTI, "BSAnimNotes", &NiObject_ms_RTTI);
}
