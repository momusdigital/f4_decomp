// Functions of gamebryo/corelibs/nianimation/NiTextKeyExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "types/NiTextKey.h"

// @f4 0x141c46af0  gamebryo/corelibs/nianimation/NiTextKeyExtraData.cpp:74
void NiExtraData_LinkObject();

void NiTextKeyExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141c46b00  gamebryo/corelibs/nianimation/NiTextKeyExtraData.cpp:79
// Validates the owner before iterating.  src: reasoned name
extern "C" bool NiExtraData_RegisterStreamables(void* self, void* arg2);
// Applies arg2 to one element.  src: reasoned name
extern "C" void NiTextKey_RegisterStreamables(void* element, void* arg2);

// One 0x10-byte element.  src: reasoned name
struct Element {
    char pad000[0x10];
};

// Owner of the element block.  src: reasoned name
struct Obj {
    char pad000[0x18];
    uint32_t count;     // +0x18
    char pad01c[4];
    Element* data;      // +0x20
};

// Applies the argument to every element of the block.  src: reasoned name
bool NiTextKeyExtraData_RegisterStreamables(Obj* self, void* stream)
{
    if (!NiExtraData_RegisterStreamables(self, stream))
        return false;

    for (uint32_t i = 0; i < self->count; ++i)
        NiTextKey_RegisterStreamables(&self->data[i], stream);
    return true;
}

// @f4 0x141c46b70  gamebryo/corelibs/nianimation/NiTextKeyExtraData.cpp:90
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: modding community (Gamebryo NiTextKey: a time and a string, 0x10 bytes)
struct TextKeySaveKey {
    float time;
    uint32_t pad04;
    const char* text;
};

void NiTextKey_SaveBinary(TextKeySaveKey* key, PairStream& stream);  // NiTextKey::SaveBinary

// src: RTTI (.?AVNiTextKeyExtraData@@, a NiExtraData); fields from this function, names from the modding community
struct TextKeyExtraDataSaveView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t numKeys;       // 18
    uint32_t unk1C;
    TextKeySaveKey* keys;   // 20
};

void NiExtraData_SaveBinary(TextKeyExtraDataSaveView* data, PairStream& stream);  // NiExtraData::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiTextKeyExtraData) and RTTI. Saves the base
// part, the key count, then each key.
void SaveBinary(TextKeyExtraDataSaveView* data, PairStream& stream)
{
    NiExtraData_SaveBinary(data, stream);
    PairSaveBinary(stream, data->numKeys);
    for (unsigned int i = 0; i < data->numKeys; ++i) {
        NiTextKey_SaveBinary(&data->keys[i], stream);
    }
}

// @f4 0x141c46d50  gamebryo/corelibs/nianimation/NiTextKeyExtraData.cpp:53
// Same code as 0x14019c020 (matched). Original name unknown.
void NiTextKeyExtraData_CreateObject();

void CreateNS_NiTextKeyExtraData_Create(void)
{
    NiTextKeyExtraData_CreateObject();
    return;
}

// @f4 0x141c46d60  gamebryo/corelibs/nianimation/NiTextKey.inl:17
void BSFixedString_ctor(void*);

void* NiTextKey_ctor_NiTextKeyExtraData(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSFixedString_ctor(ptr);
    return apArg1;
}

// @f4 0x141c46d80  gamebryo/corelibs/nianimation/NiTextKeyExtraData.inl:17
namespace ns_NiTextKeyExtraData_ctor {
struct NiTextKeyExtraData
{
	void** pVtable;
	char pad08[0x10];
	unsigned int m_uiNumKeys;
	char pad1c[0x4];
	unsigned __int64 m_pKeys;
};
extern void* NiTextKeyExtraData_vftable[];
void NiExtraData_ctor(NiTextKeyExtraData* apThis);

NiTextKeyExtraData* NiTextKeyExtraData_ctor(NiTextKeyExtraData* apThis)
{
	NiExtraData_ctor(apThis);
	apThis->pVtable = NiTextKeyExtraData_vftable;
	apThis->m_uiNumKeys = 0;
	apThis->m_pKeys = 0;
	return apThis;
}
}   // namespace ns_NiTextKeyExtraData_ctor

// @f4 0x141c46db0  gamebryo/corelibs/nianimation/NiTextKeyExtraData.inl:30
namespace ns_NiTextKeyExtraData_dtor {
struct NiObject
{
    void *m_vftable;
    unsigned int m_uiRefCount;
    unsigned int m_uiPad0;
};

struct NiExtraData : NiObject
{
    BSFixedString m_kName;
};


struct NiTextKeyExtraData : NiExtraData
{
    unsigned int m_uiNumKeys;
    NiTextKey *m_pKeys;

    ~NiTextKeyExtraData();
};

extern const unsigned char NiTextKeyExtraData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(unsigned char *buffer, void *ptr, bool flag);
void MemoryManager_UpdateInitState(unsigned char *buffer, unsigned *initFence);
void NiExtraData_dtor(NiObject *obj);
void NiTextKey_dtor(NiTextKey *key);

// Sets the class vtable, destroys the key array (element count in the four bytes before it, freed with the
// memory manager) and runs the base destructor.
NiTextKeyExtraData::~NiTextKeyExtraData()
{
    this->m_vftable = (void *)NiTextKeyExtraData_vftable;

    NiTextKey *keys = this->m_pKeys;
    if (keys != nullptr)
    {
        int iCount = *(int *)((char *)keys - 8);
        NiTextKey *key = &keys[iCount];
        for (--iCount; iCount >= 0; --iCount)
        {
            --key;
            NiTextKey_dtor(key);
        }

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (char *)keys - 8, false);
    }

    NiExtraData_dtor(this);
}
}   // namespace ns_NiTextKeyExtraData_dtor

// @f4 0x141c46e70
namespace ns_NiTextKey_vector_deleting_dtor {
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
struct NiTextKey
{
	~NiTextKey() { NiTextKey_dtor(); }

	void NiTextKey_dtor() throw();  // destructor body
	void* NiTextKey_vector_deleting_dtor(uint32_t a_flags);

	uint64_t unk00;  // 00
	uint64_t m_kText;  // 08
};

void* NiTextKey::NiTextKey_vector_deleting_dtor(uint32_t a_flags)
{
	if (a_flags & 2) {
		int32_t* header = reinterpret_cast<int32_t*>(this) - 2;
		int32_t count = *header;
		NiTextKey* element = this + count;
		while (--count >= 0)
			(--element)->~NiTextKey();
		if (a_flags & 1)
			MemoryManager::GetSingleton().Deallocate(header, false);
		return header;
	}
	this->~NiTextKey();
	if (a_flags & 1)
		MemoryManager::GetSingleton().Deallocate(this, false);
	return this;
}
}   // namespace ns_NiTextKey_vector_deleting_dtor

// @f4 0x141c46f60
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiTextKeyExtraData_dtor(void*, int);

void* NiTextKeyExtraData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiTextKeyExtraData_dtor(apArg1, apArg2);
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

// @f4 0x141c46fc0  gamebryo/corelibs/nianimation/NiTextKeyExtraData.h:29
namespace ns_NiTextKeyExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiTextKeyExtraData_ms_RTTI;

class NiTextKeyExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTextKeyExtraData::GetRTTI() const
{
    return &NiTextKeyExtraData_ms_RTTI;
}
}   // namespace ns_NiTextKeyExtraData_GetRTTI

// @f4 0x141c46fd0  gamebryo/corelibs/nianimation/NiTextKeyExtraData.h:44
class NiTextKeyExtraData;

bool NiTextKeyExtraData_KeepForExporterOnly(const NiTextKeyExtraData*)
{
    return true;
}

// @f4 0x141c46fe0  gamebryo/corelibs/nianimation/NiTextKeyExtraData.inl:36
struct Record
{
    unsigned __int64 field00, field08, field10;
    unsigned int value;
    unsigned int field1c;
    void* object;
};

// src: reasoned - assigns the record's 32-bit value and pointer.
void SetRecordValueAndPointer(Record* record, void* object, unsigned int value)
{
    record->value = value;
    record->object = object;
}

// @f4 0x141c46ff0  gamebryo/corelibs/nianimation/NiTextKey.inl:21
struct Self {
    float value;
};

// src: reasoned - float field setter at offset 0
void NiTextKey_SetTime(Self* self, float value)
{
    self->value = value;
}

// @f4 0x142af1d10  gamebryo/corelibs/nianimation/NiTextKeyExtraData.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTextKeyExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTextKeyExtraData type by name.  src: STRING "NiTextKeyExtraData"
void init_NiTextKeyExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiTextKeyExtraData_ms_RTTI, "NiTextKeyExtraData", &NiExtraData_ms_RTTI);
}
