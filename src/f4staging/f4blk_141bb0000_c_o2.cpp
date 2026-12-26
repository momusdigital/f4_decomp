// src/f4staging/f4blk_141bb0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x141bbc240
namespace f4m_141bbc240 {
struct ErrorReporter_141bbc240 {
    uint8_t unk000[0x4e8];   
    uint32_t errorCode;      
    char message[0x104];     
};

void FUN_141bbc240(ErrorReporter_141bbc240* reporter, const char* name)
{
    reporter->errorCode = 5;
    strcpy_s(reporter->message, 0x104, name);
    strcat_s(reporter->message, 0x104, ": cannot find create function.");
}
}   // namespace f4m_141bbc240

// @f4 0x141bbc290
namespace f4m_141bbc290 {
extern uint64_t FUN_141b41fe0(uint64_t);

uint32_t FUN_141bbc290(int64_t argument1,int64_t *argument2)
{
  uint32_t value1;
  int64_t value2;
  int64_t *value3;
  uint32_t stringCount;
  int64_t stringHandle;

  value2 = FUN_141b41fe0((uint64_t)(argument2));
  if (value2 != 0) {
    stringCount = *(uint32_t *)(argument1 + 0x38c);
    value1 = 0;
    if (stringCount != 0) {
      stringHandle = *argument2;
      value3 = *(int64_t **)(argument1 + 0x380);
      do {
        if (stringHandle == *value3) {
          return value1;
        }
        value1 = value1 + 1;
        value3 = value3 + 1;
      } while (value1 < stringCount);
    }
  }
  return 0xffffffff;
}
}   // namespace f4m_141bbc290

// @f4 0x141bbc2f0
namespace f4m_141bbc2f0 {
// src: PC_PDB_2019 0x141bbc2f0
// Gamebryo/CoreLibs/NiMain/NiStream.cpp

class NiBinaryStream
{
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int iNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& kInfo);

    unsigned __int64 Write(const void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesWritten = DoWrite(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesWritten;
        return uiBytesWritten;
    }

protected:
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes) = 0;

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

template <class T>
inline void NiStreamSaveBinary(NiBinaryStream& kStream, const T& kValue)
{
    kStream.Write(&kValue, sizeof(T));
}

template <class T>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    unsigned int GetSize() const { return m_uiSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T* GetBase() const { return m_pBase; }

protected:
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T>
{
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T>
{
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    unsigned int uiCapacityAndLocalFlag;
    union
    {
        T* pHeap;
        T aLocal[N];
    } kData;
    unsigned int uiSize;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject;
class NiObjectGroup;
class NiSearchPath;

// Export information written after the NIF header (NiStream::SaveHeader writes the four strings).
struct BSStreamHeader
{
    unsigned int uiVersion;
    char acAuthor[64];
    char acProcessScript[64];
    char acExportScript[64];
    char acMaxFilePath[64];
    char acExtraInfo[196];  // not identified yet
};

class NiStream
{
public:
    virtual ~NiStream();

protected:
    void SaveFixedStringTable();

    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<unsigned int> m_kObjectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

void NiStream::SaveFixedStringTable()
{
    NiStreamSaveBinary(*m_pkOstr, m_kFixedStrings.GetSize());

    // Longest string in the table, so a loader can size one buffer for all of them.
    unsigned __int64 uiLongest = 0;
    for (unsigned short us = 0; us < m_kFixedStrings.GetSize(); us++)
    {
        unsigned __int64 uiLength = m_kFixedStrings.GetBase()[us].QLength();
        if (uiLength > uiLongest)
            uiLongest = uiLength;
    }
    unsigned int uiMaxLength = (unsigned int)uiLongest;
    NiStreamSaveBinary(*m_pkOstr, uiMaxLength);

    for (unsigned short us = 0; us < m_kFixedStrings.GetSize(); us++)
    {
        const BSFixedString& kString = m_kFixedStrings.GetAt(us);
        unsigned int uiLength = kString.QLength();
        const char* pcString = kString.QString();
        NiStreamSaveBinary(*m_pkOstr, uiLength);
        if (uiLength)
            m_pkOstr->Write(pcString, uiLength);
    }
}
}   // namespace f4m_141bbc2f0

// @f4 0x141bbc580
namespace f4m_141bbc580 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline void* Unknown141bbc580Allocate(MemoryManager& manager, size_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&manager, &DAT_1438cce00);
    }
    return manager.Allocate(size, 0, false);
}

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c62ea8[];
extern const void* DAT_142c496c8[];

// The block of a BSTSmallArray: up to 32 bytes kept in place, more on the heap.  src: RTTI (BSTSmallArrayHeapAllocator<32>)
class Unknown141bbc580Allocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[32];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> >, its vtable set by hand.
struct Unknown141bbc580Functor {
    const void* const* vtable;
    Unknown141bbc580Allocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, Unknown141bbc580Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A block of objects loaded together.  src: f4decomp_symbols.json (NiObjectGroup)
class NiObjectGroup {
public:
    NiObjectGroup(uint32_t size) throw();
};

static const size_t kNiObjectGroupSize = 0x20;

// A BSTSmallArray of object groups.  src: PC_PDB_2019 (BSTSmallArray<NiObjectGroup *,4>)
class Unknown141bbc580Groups {
public:
    uint32_t GetCapacity() const { return allocator.capacity & 0x7fffffff; }
    NiObjectGroup** GetData() { return static_cast<NiObjectGroup**>((allocator.capacity & 0x80000000) ? static_cast<void*>(&allocator.heap) : allocator.heap); }

    void SetCapacity(uint32_t count)
    {
        Unknown141bbc580Functor functor;
        functor.vtable = DAT_142c62ea8;
        functor.allocator = &allocator;
        FUN_141b10f40(&base, functor, GetCapacity(), count, sizeof(NiObjectGroup*));
    }

    uint32_t AddUninitialized()
    {
        Unknown141bbc580Functor functor;
        functor.vtable = DAT_142c62ea8;
        functor.allocator = &allocator;
        return base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), GetCapacity(), sizeof(NiObjectGroup*));
    }

    void Add(NiObjectGroup* item)
    {
        Unknown141bbc580Functor functor;
        functor.vtable = DAT_142c62ea8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), GetCapacity(), sizeof(NiObjectGroup*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            NiObjectGroup** slot = GetData() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    Unknown141bbc580Allocator allocator;
    BSTArrayBase base;
};

// A stream of bytes.  src: PC_PDB_2019 NiBinaryStream
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual uint64_t DoRead(void* buffer, uint32_t bytes);

    void Read(void* buffer, uint32_t bytes) { m_uiAbsoluteCurrentPos += DoRead(buffer, bytes); }

    uint64_t m_uiAbsoluteCurrentPos;
};

// A reader or writer of NIF files.  src: PC_PDB_2019 NiStream
class NiStream {
protected:
    void LoadObjectGroups();

public:
    char unk00[0x1d0];
    Unknown141bbc580Groups m_kGroups;
    char unk200[0x398 - 0x200];
    NiBinaryStream* m_pkIstr;
};

// Reads the sizes of the object groups and makes a group for each; group 0 stays empty.
// src: PC_PDB_2019 0x141bbc580
void NiStream::LoadObjectGroups()
{
    uint32_t uiNumGroups;
    m_pkIstr->Read(&uiNumGroups, 4);
    ++uiNumGroups;
    m_kGroups.SetCapacity(uiNumGroups);
    uint32_t index = m_kGroups.AddUninitialized();
    NiObjectGroup** slot = m_kGroups.GetData() + index;
    if (slot) {
        *slot = nullptr;
    }
    for (uint32_t i = 1; i < uiNumGroups; ++i) {
        uint32_t uiSize;
        m_pkIstr->Read(&uiSize, 4);
        m_kGroups.Add(new (Unknown141bbc580Allocate(DAT_1438cc980, kNiObjectGroupSize)) NiObjectGroup(uiSize));
    }
}
}   // namespace f4m_141bbc580

// @f4 0x141bbc760
namespace f4m_141bbc760 {
struct Cls_141bbc760 {
    uint8_t unk00[0x1d0];
    uint32_t unk1d0;
    uint8_t unk1d4[4];
    void* unk1d8;
    uint8_t unk1e0[0x18];
    uint32_t unk1f8;
    uint8_t unk1fc[0x1a4];
    void* unk3a0;
};

extern "C" void FUN_141bbc760(Cls_141bbc760* self)
{
    uint32_t eax = self->unk1f8;
    void* rbx = self->unk3a0;
    void* rdi = self;
    uint32_t local = eax - 1;
    void** vtbl = *reinterpret_cast<void***>(rbx);
    uint64_t rax = reinterpret_cast<uint64_t(*)(void*, uint32_t*, uint32_t)>(vtbl[6])(rbx, &local, 4);
    uint32_t ebp = 1;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 8) += rax;
    if (self->unk1f8 <= ebp) {
        return;
    }
    do {
        void* rax2;
        if (self->unk1d0 & 0x80000000U) {
            rax2 = &self->unk1d8;
        } else {
            rax2 = self->unk1d8;
        }
        void* rbx2 = self->unk3a0;
        uint32_t ecx = ebp;
        void* rdx = reinterpret_cast<void**>(rax2)[ecx];
        uint32_t eax3 = *reinterpret_cast<uint32_t*>(rdx);
        local = eax3;
        void** vtbl2 = *reinterpret_cast<void***>(rbx2);
        uint64_t rax4 = reinterpret_cast<uint64_t(*)(void*, uint32_t*, uint32_t)>(vtbl2[6])(rbx2, &local, 4);
        ++ebp;
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx2) + 8) += rax4;
    } while (ebp < self->unk1f8);
}
}   // namespace f4m_141bbc760

// @f4 0x141bbca80
namespace f4m_141bbca80 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual __int64 Op(const void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_141bbca80(Stream* apThis, const void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_141bbca80

// @f4 0x141bbcaa0
namespace f4m_141bbcaa0 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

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

// Writes one value to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<bool>(NiStream& stream, bool& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}
}   // namespace f4m_141bbcaa0

// @f4 0x141bbcae0
namespace f4m_141bbcae0 {
// The vtable of BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>.
// src: symbol (??_7?$BSTArrayAllocatorFunctor@V?$BSTSmallArrayHeapAllocator@$0CA@@@@@6B@)
extern "C" char DAT_142c62ea8[];

// Initialises the small-array allocator's size field.  src: reasoned name
extern "C" void FUN_141b10d00(void* pField);

// Fills the array with uiCount default elements through the functor.
// src: reasoned name
extern "C" void FUN_141b10d50(void* pArray, void* pFunctor, uint32_t uiCount,
                              uint32_t uiItemSize);

// The array owner: the small-array size at +0 and the allocator at +0x28.
// src: reasoned name
struct ArrayOwner {
    uint32_t m_uiSize;   // +0x00
    char pad04[0x24];    // +0x04
    uint32_t m_uiAlloc;  // +0x28
};

// The 16-byte allocator functor handed to the fill routine.  src: reasoned name
struct AllocFunctor {
    void* m_pVtable;  // +0x00
    void* m_pOwner;   // +0x08
};

// Builds the array with uiCount elements and returns it.  src: reasoned name
ArrayOwner* FUN_141bbcae0(ArrayOwner* pArray, uint32_t uiCount)
{
    pArray->m_uiSize = 0x80000000;
    FUN_141b10d00(&pArray->m_uiAlloc);

    AllocFunctor kFunctor;
    kFunctor.m_pVtable = DAT_142c62ea8;
    kFunctor.m_pOwner = pArray;

    FUN_141b10d50(&pArray->m_uiAlloc, &kFunctor, uiCount, 8);
    return pArray;
}
}   // namespace f4m_141bbcae0

// @f4 0x141bbcb40
namespace f4m_141bbcb40 {
struct Object;
struct Localm18;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x24];
	Member28_Object k28;
};

struct Localm18
{
	void** pVtable;
	Object* p8;
};

extern void* DAT_142c62ea8[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, unsigned int, unsigned int);

Object* FUN_141bbcb40(Object* apThis, unsigned int auiArg1)
{
	Localm18 kLocalm18;
	apThis->u0 = 0x80000000;
	FUN_141b10d00(&apThis->k28);
	kLocalm18.pVtable = DAT_142c62ea8;
	kLocalm18.p8 = apThis;
	FUN_141b10d50(&apThis->k28, &kLocalm18, (unsigned int)auiArg1, 8);
	return apThis;
}
}   // namespace f4m_141bbcb40

// @f4 0x141bbcbc0
namespace f4m_141bbcbc0 {
uint64_t FUN_141b3d6c0(uint64_t);

extern unsigned char DAT_142e173d8[];

uint64_t FUN_141bbcbc0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = static_cast<uint16_t>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e173d8);
    *reinterpret_cast<uint16_t*>(arg1 + 0x16) = static_cast<uint16_t>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x12) = 0;
    if (!(static_cast<uint16_t>(arg2) == 0)) {
        const uint64_t callResult1 = FUN_141b3d6c0((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg2))) << 3));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace f4m_141bbcbc0

// @f4 0x141bbcc10
namespace f4m_141bbcc10 {
uint64_t FUN_141b3d6c0(uint64_t);

extern unsigned char DAT_142e17150[];

uint64_t FUN_141bbcc10(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e17150);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x14) = static_cast<uint64_t>(0);
    if (!(static_cast<uint32_t>(arg2) == 0)) {
        const uint64_t callResult1 = FUN_141b3d6c0((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) << 2));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace f4m_141bbcc10

// @f4 0x141bbcc60
namespace f4m_141bbcc60 {
uint64_t FUN_141b95770(uint32_t);

extern unsigned char DAT_142e17130[];

uint64_t FUN_141bbcc60(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e17130);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x14) = static_cast<uint64_t>(0);
    if (!(static_cast<uint32_t>(arg2) == 0)) {
        const uint64_t callResult1 = FUN_141b95770(static_cast<uint32_t>(arg2));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace f4m_141bbcc60

// @f4 0x141bbccb0
namespace f4m_141bbccb0 {
void* FUN_141bbe2b0(uint32_t count); // allocates count fixed strings

class BSFixedString;
template <class T> class NiTNewInterface;

// src: RTTI
template <class T, class Alloc>
class NiTLargeArray
{
public:
    NiTLargeArray(uint32_t maxSize, uint32_t growBy);
    virtual ~NiTLargeArray();

    T*       base;    // 0x08
    uint32_t maxSize; // 0x10
    uint32_t size;    // 0x14
    uint32_t eSize;   // 0x18
    uint32_t growBy;  // 0x1C
};

// Constructor.
template <class T, class Alloc>
NiTLargeArray<T, Alloc>::NiTLargeArray(uint32_t m, uint32_t g) : maxSize(m), growBy(g)
{
    size = eSize = 0;
    if (maxSize > 0)
        base = static_cast<T*>(FUN_141bbe2b0(maxSize));
    else
        base = NULL;
}

template NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString> >::NiTLargeArray(uint32_t, uint32_t);
}   // namespace f4m_141bbccb0

// @f4 0x141bbcd00
namespace f4m_141bbcd00 {
extern unsigned char DAT_142e17130[];
extern unsigned char DAT_142e17140[];

void* FUN_141b95770(uint32_t count);

struct LargeArray
{
    uint8_t* vtbl;
    void* items;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t unknown018;
    uint32_t count;
};

LargeArray* FUN_141bbcd00(LargeArray* object, uint32_t capacity, uint32_t count)
{
    object->vtbl = DAT_142e17130;
    object->capacity = capacity;
    object->count = count;
    object->unknown014 = 0;
    object->unknown018 = 0;
    if (capacity != 0)
        object->items = FUN_141b95770(capacity);
    else
        object->items = NULL;
    object->vtbl = DAT_142e17140;
    return object;
}
}   // namespace f4m_141bbcd00

// @f4 0x141bbcd60
namespace f4m_141bbcd60 {
extern unsigned char DAT_142e17170[];
extern unsigned char DAT_142e17180[];

void* FUN_141bbe2b0(uint32_t count);

struct LargeArray
{
    uint8_t* vtbl;
    void* items;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t unknown018;
    uint32_t count;
};

LargeArray* FUN_141bbcd60(LargeArray* object, uint32_t capacity, uint32_t count)
{
    object->vtbl = DAT_142e17170;
    object->capacity = capacity;
    object->count = count;
    object->unknown014 = 0;
    object->unknown018 = 0;
    if (capacity != 0)
        object->items = FUN_141bbe2b0(capacity);
    else
        object->items = NULL;
    object->vtbl = DAT_142e17180;
    return object;
}
}   // namespace f4m_141bbcd60

// @f4 0x141bbcdc0
namespace f4m_141bbcdc0 {
uint64_t FUN_141b3d6c0(uint64_t);

extern unsigned char DAT_142e17150[];
extern unsigned char DAT_142e17160[];

uint64_t FUN_141bbcdc0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e17150);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x14) = static_cast<uint64_t>(0);
    if (!(static_cast<uint32_t>(arg2) == 0)) {
        const uint64_t callResult421 = FUN_141b3d6c0((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) << 2));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult421;
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e17160);
    return arg1;
}
}   // namespace f4m_141bbcdc0

// @f4 0x141bbce20
namespace f4m_141bbce20 {
extern "C" void *FUN_141b3d6c0(unsigned int bytes);
extern "C" char DAT_142e17568;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *FUN_141bbce20(unsigned int buckets_);
};

MapStub *MapStub::FUN_141bbce20(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142e17568;
    this->size = 0;

    void *table = FUN_141b3d6c0(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_141bbce20

// @f4 0x141bbce70
namespace f4m_141bbce70 {
extern "C" void *FUN_141b3d6c0(unsigned int bytes);
extern "C" char DAT_142e172d8;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *FUN_141bbce70(unsigned int buckets_);
};

MapStub *MapStub::FUN_141bbce70(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142e172d8;
    this->size = 0;

    void *table = FUN_141b3d6c0(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_141bbce70

// @f4 0x141bbcec0
namespace f4m_141bbcec0 {
extern "C" void *FUN_141b3d6c0(unsigned int bytes);
extern "C" char DAT_142e17198;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *Construct(unsigned int buckets_);
};

MapStub *MapStub::Construct(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142e17198;
    this->size = 0;

    void *table = FUN_141b3d6c0(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_141bbcec0

// @f4 0x141bbcf10
namespace f4m_141bbcf10 {
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* FUN_141b3d6c0(unsigned int size);
void* FUN_142936d38(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(FUN_141b3d6c0(hashSize * 8));
        FUN_142936d38(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    NiTPointerMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTPointerMap@PEBDG@@6B@)
template <>
NiTPointerMap<const char*, unsigned short>::NiTPointerMap(unsigned int hashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, unsigned short>(hashSize)
{
}
}   // namespace f4m_141bbcf10

// @f4 0x141bbcf70
namespace f4m_141bbcf70 {
class NiObject;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* FUN_141b3d6c0(unsigned int size);
void* FUN_142936d38(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(FUN_141b3d6c0(hashSize * 8));
        FUN_142936d38(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    NiTPointerMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTPointerMap@PEBDP6APEAVNiObject@@XZ@@6B@)
template <>
NiTPointerMap<const char*, NiObject* (*)()>::NiTPointerMap(unsigned int hashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, NiObject* (*)()>(hashSize)
{
}
}   // namespace f4m_141bbcf70

// @f4 0x141bbcfd0
namespace f4m_141bbcfd0 {
class NiObject;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* FUN_141b3d6c0(unsigned int size);
void* FUN_142936d38(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(FUN_141b3d6c0(hashSize * 8));
        FUN_142936d38(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    NiTPointerMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTPointerMap@PEBVNiObject@@I@@6B@)
template <>
NiTPointerMap<const NiObject*, unsigned int>::NiTPointerMap(unsigned int hashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, const NiObject*, unsigned int>(hashSize)
{
}
}   // namespace f4m_141bbcfd0
