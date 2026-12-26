// src/f4staging/f4blk_141b90000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x141b96110
namespace f4m_141b96110 {
struct HashMap_141b96110
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141b94ff0(HashMap_141b96110* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141b95bf0(HashMap_141b96110* map);

void FUN_141b96110(HashMap_141b96110* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141b94ff0(map, map->entries, keyHash, key, value, &result))
        FUN_141b95bf0(map);
}
}   // namespace f4m_141b96110

// @f4 0x141b961a0
namespace f4m_141b961a0 {
struct HashMap_141b961a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141b95160(HashMap_141b961a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141b95d00(HashMap_141b961a0* map);

void FUN_141b961a0(HashMap_141b961a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141b95160(map, map->entries, keyHash, key, value, &result))
        FUN_141b95d00(map);
}
}   // namespace f4m_141b961a0

// @f4 0x141b96230
namespace f4m_141b96230 {
struct Object_141b96230 {
    virtual void unk00() = 0;                       
    virtual void unk08() = 0;                       
    long refCount;                                  
};

struct Pointer_141b96230 {
    Object_141b96230* ptr;                          
    bool operator!=(const Pointer_141b96230& other) const { return ptr != other.ptr; }
};

struct Object2_141b96230 {
    virtual void unk00() = 0;                       
    Pointer_141b96230* base;                        
    uint32_t maxSize;                               
    uint32_t size;                                  
    uint32_t eSize;                                 
    uint32_t growBy;                                
};

Pointer_141b96230* FUN_141b95770(uint32_t count);
void FUN_141b95850(Pointer_141b96230* block);

static inline void clear_141b96230(Pointer_141b96230* slot)
{
    Object_141b96230* object = slot->ptr;
    if (object != 0) {
        slot->ptr = 0;
        long remaining = _InterlockedDecrement(&object->refCount);
        if (remaining == 0)
            object->unk08();
    }
}

static inline void assign_141b96230(Pointer_141b96230* dest, const Pointer_141b96230* src)
{
    Object_141b96230* oldObject = dest->ptr;
    Object_141b96230* newObject = src->ptr;
    if (oldObject != newObject) {
        if (newObject != 0)
            _InterlockedIncrement(&newObject->refCount);
        dest->ptr = newObject;
        if (oldObject != 0) {
            long remaining = _InterlockedDecrement(&oldObject->refCount);
            if (remaining == 0)
                oldObject->unk08();
        }
    }
}

// src: PC_PDB_2019 0x141b96230
void FUN_141b96230(Object2_141b96230* array, uint32_t newSize)
{
    if (newSize == array->maxSize)
        return;

    Pointer_141b96230 zeroSlot = { 0 };

    if (newSize < array->size) {
        for (uint32_t i = newSize; i < array->size; ++i) {
            Pointer_141b96230* slot = &array->base[i];
            bool occupied = (array->base[i] != zeroSlot);
            if (occupied)
                clear_141b96230(slot);
            if (occupied)
                --array->eSize;
        }
        array->size = newSize;
    }

    Pointer_141b96230* oldBase = array->base;
    array->maxSize = newSize;

    if (newSize != 0) {
        array->base = FUN_141b95770(newSize);
        for (uint32_t i = 0; i < array->size; ++i)
            assign_141b96230(&array->base[i], &oldBase[i]);
        for (uint32_t i = array->size; i < array->maxSize; ++i)
            clear_141b96230(&array->base[i]);
    } else {
        array->base = 0;
    }

    FUN_141b95850(oldBase);
}
}   // namespace f4m_141b96230

// @f4 0x141b963c0
namespace f4m_141b963c0 {
// Inserts an entry into an intrusive container.  src: reasoned name (0x141b949a0)
extern "C" void FUN_141b949a0(void* key, void* value, void* container);

// Assigns one reference-counted pointer from another.  src: reasoned name
// (0x141b41ed0: compares, takes a reference, releases the old object)
extern "C" void* FUN_141b41ed0(void* dest, const void* source);

// A reference-counted pointer slot.  src: reasoned name
struct RefPointer
{
    void* object;   // 0x00
};

// An entry with a reference-counted pointer at +0x10.  src: reasoned name
struct Entry
{
    uint8_t unknown000[0x10];   // 0x00
    RefPointer pointer;         // 0x10
};

// Copies this entry's pointer into another entry.  src: reasoned name
void* FUN_141b963c0(Entry* self, Entry* dest, void* container)
{
    FUN_141b949a0(self, dest, container);
    return FUN_141b41ed0(&dest->pointer, &self->pointer);
}
}   // namespace f4m_141b963c0

// @f4 0x141b96400
namespace f4m_141b96400 {
class NiExtraData;
class NiStream;

void FUN_141b94a40(NiExtraData* object, NiStream& stream);
void FUN_141bb9a50(NiStream* stream, BSFixedString* string);

// Extra data on a scene graph object: its name at 0x10.  src: modding community (F4SE NiExtraData)
class NiExtraData {
public:
    void LoadBinary(NiStream& stream);

    void* vtable;
    uint64_t refCount;
    BSFixedString name;
};

// Reads the object, then the extra data's name.  src: modding community (F4SE 0.6.23, Internal_LoadBinary)
void NiExtraData::LoadBinary(NiStream& stream)
{
    FUN_141b94a40(this, stream);
    FUN_141bb9a50(&stream, &name);
}
}   // namespace f4m_141b96400

// @f4 0x141b96440
namespace f4m_141b96440 {
class BGSRetargetOnDeleteExtraData;

void FUN_141b96440(BGSRetargetOnDeleteExtraData*)
{
}
}   // namespace f4m_141b96440

// @f4 0x141b96450
namespace f4m_141b96450 {
// Registers extra data with the stream: its base object, then its name as a fixed string.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiBinaryStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    bool FUN_141b94a60(NiStream& stream);   // NiObject::RegisterStreamables, called directly

    unsigned char unknown008[0x8];
};

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual uint8_t RegisterFixedString(const BSFixedString& string);   // CommonLibF4 declares bool; the callers test a byte
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

};

// src: RTTI (NiExtraData); name after CommonLibF4 NiExtraData.h.
class NiExtraData : public NiObject
{
public:
    bool FUN_141b96450(NiStream& stream);

    BSFixedString name;
};

bool NiExtraData::FUN_141b96450(NiStream& stream)
{
    if (!NiObject::FUN_141b94a60(stream))
        return false;
    return stream.RegisterFixedString(name) != 0;
}
}   // namespace f4m_141b96450

// @f4 0x141b964a0
namespace f4m_141b964a0 {
class NiExtraData;
class NiStream;

void FUN_141b94a80(NiExtraData* object, NiStream& stream);
void FUN_141bb9af0(NiStream* stream, BSFixedString* string);

// Extra data on a scene graph object: its name at 0x10.  src: modding community (F4SE NiExtraData)
class NiExtraData {
public:
    void SaveBinary(NiStream& stream);

    void* vtable;
    uint64_t refCount;
    BSFixedString name;
};

// Writes the object, then the extra data's name.  src: modding community (F4SE 0.6.23, Internal_SaveBinary)
void NiExtraData::SaveBinary(NiStream& stream)
{
    FUN_141b94a80(this, stream);
    FUN_141bb9af0(&stream, &name);
}
}   // namespace f4m_141b964a0

// @f4 0x141b964e0
namespace f4m_141b964e0 {
// Equal when the base comparison holds and the names match.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    bool FUN_141b94a90(NiObject* object);   // NiObject::IsEqual, called directly

    unsigned char unknown008[0x8];
};

class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return _data == other._data; }
    bool operator!=(const BSFixedString& other) const { return _data != other._data; }

    const char* _data;
};

// src: RTTI (NiExtraData); name after CommonLibF4 NiExtraData.h.
class NiExtraData : public NiObject
{
public:
    bool FUN_141b964e0(NiObject* object);

    BSFixedString name;
};

bool NiExtraData::FUN_141b964e0(NiObject* object)
{
    if (!NiObject::FUN_141b94a90(object))
        return false;
    if (name != static_cast<NiExtraData*>(object)->name)
        return false;
    return true;
}
}   // namespace f4m_141b964e0

// @f4 0x141b965e0
namespace f4m_141b965e0 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
void FUN_141b94ee0(Object* apThis);
extern void* DAT_142e144e8[];
void FUN_141b41ca0(void* apThis);

Object* FUN_141b965e0(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e144e8;
	FUN_141b41ca0(&apThis->k10);
	return apThis;
}
}   // namespace f4m_141b965e0

// @f4 0x141b96610
namespace f4m_141b96610 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
};

extern void* DAT_142e144e8[];
void FUN_141b94ee0();
void FUN_141b41ca0(void*);
void FUN_141b41ed0(void*, unsigned __int64);

Object* FUN_141b96610(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141b94ee0();
	apThis->pVtable = DAT_142e144e8;
	FUN_141b41ca0(&apThis->k10);
	FUN_141b41ed0(&apThis->k10, auiArg1);
	return apThis;
}
}   // namespace f4m_141b96610

// @f4 0x141b96670
namespace f4m_141b96670 {
extern volatile long DAT_145c08e70;   // live NiRefObject count

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&DAT_145c08e70); }

    volatile long refCount;   // 0x08
};

class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

// src: RTTI (vtable ??_7NiExtraData@@6B@)
class NiExtraData : public NiRefObject
{
public:
    virtual ~NiExtraData() throw();

    BSFixedString_FUN_141b41e60 name;   // 0x10
};

NiExtraData::~NiExtraData() throw()
{
}
}   // namespace f4m_141b96670

// @f4 0x141b966b0
namespace f4m_141b966b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_141b966b0(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_141b966b0

// @f4 0x141b966c0
namespace f4m_141b966c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_141b41ed0(void*);

void FUN_141b966c0(Object* apArg1)
{
    FUN_141b41ed0(&apArg1->m10);
}
}   // namespace f4m_141b966c0

// @f4 0x141b966d0
namespace f4m_141b966d0 {
namespace BSConnectPoint {
class ChildOrigin;
}

bool FUN_141b966d0(const BSConnectPoint::ChildOrigin*)
{
    return true;
}
}   // namespace f4m_141b966d0

// @f4 0x141b966e0
namespace f4m_141b966e0 {
namespace BSConnectPoint {
class ChildOrigin;
}

bool FUN_141b966e0(const BSConnectPoint::ChildOrigin*)
{
    return true;
}
}   // namespace f4m_141b966e0

// @f4 0x141b966f0
namespace f4m_141b966f0 {
void FUN_141b966f0(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_141b966f0

// @f4 0x141b96910
namespace f4m_141b96910 {
class Argument;
class Element;

class ElementArray
{
public:
    void FUN_141b96910(Argument* source);

    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100(Argument* source);
};

void ElementArray::FUN_141b96910(Argument* source)
{
    Element** begin = count == 0 ? 0 : items;
    Element** end = count == 0 ? 0 : items + count;
    for (; begin != end; ++begin)
    {
        Element* element = *begin;
        if (element != 0)
            element->unknown100(source);
    }
}
}   // namespace f4m_141b96910

// @f4 0x141b96980
namespace f4m_141b96980 {
class BSReadWriteLock
{
public:
    void FUN_141b109b0() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_141b96980
{
    explicit BSAutoWriteLock_141b96980(BSReadWriteLock* lock) throw() : lock(lock) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_141b96980() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class Container_141b96980
{
public:
    bool FUN_141b96980(uint32_t count);
    void FUN_141b971e0(uint32_t count, uint32_t flag) throw();

    char pad00[0x10];
    uint32_t size;          // 0x10
    uint32_t pad14;
    BSReadWriteLock lock;   // 0x18
};

bool Container_141b96980::FUN_141b96980(uint32_t count)
{
    BSAutoWriteLock_141b96980 guard(&lock);
    bool result = count < size;
    if (result)
        FUN_141b971e0(count, 1);
    return result;
}
}   // namespace f4m_141b96980

// @f4 0x141b96aa0
namespace f4m_141b96aa0 {
// src: reasoned name. Removes an item from a write-locked collection: under the lock at +0x18, finds the item
// (FUN_141b969f0) and removes it at that index (FUN_141b971e0); returns whether it was there.

// src: symbol map (BSReadWriteLock::UnlockWrite is bound; LockWrite is 0x141b109b0)
class BSReadWriteLock
{
public:
    void UnlockWrite() throw();

    volatile uint32_t threadID;
    volatile uint32_t lockCount;
};

void FUN_141b109b0(BSReadWriteLock* lock) throw();   // BSReadWriteLock::LockWrite

// src: reasoned name (scoped write lock holding a pointer)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b109b0(lock); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct LockedItem;

class LockedCollection141b96aa0
{
public:
    bool Remove(LockedItem* item);
    int FUN_141b969f0(LockedItem* item) throw();                 // find, -1 when missing
    void FUN_141b971e0(int index, uint32_t count) throw();       // remove count items at index

    char unk00[0x18];
    BSReadWriteLock lock;   // 18
};

bool LockedCollection141b96aa0::Remove(LockedItem* item)
{
    BSAutoWriteLock guard(&lock);
    int index = FUN_141b969f0(item);
    bool found = index >= 0;
    if (found)
        FUN_141b971e0(index, 1);
    return found;
}
}   // namespace f4m_141b96aa0

// @f4 0x141b96bd0
namespace f4m_141b96bd0 {
class MessageListener {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void Apply(void* message);
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual bool IsActive();
};

struct BSReadWriteLock {
    void FUN_141b10930();
    void FUN_141b10bf0();

    uint32_t writerThread;
    uint32_t lockCount;
};

struct WriteLockScope {
    BSReadWriteLock* lock;

    void Unlock() {
        if (lock)
            lock->FUN_141b10bf0();
    }
};

struct MessageListenerArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator {
        MessageListener** ptr;
        iterator(MessageListener** p) : ptr(p) {}
        MessageListener*& operator*() const { return *ptr; }
        iterator& operator++() {
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };
    iterator begin() {
        MessageListener** first = 0;
        if (size)
            first = static_cast<MessageListener**>(data);
        return iterator(first);
    }
    iterator end() {
        MessageListener** last = 0;
        if (size)
            last = static_cast<MessageListener**>(data) + size;
        return iterator(last);
    }
};

struct MessageListenerRegistry {
    MessageListenerArray listeners;
    BSReadWriteLock lock;

    void FUN_141b96bd0(void* message);
};

// Passes the message to every active listener under the write lock.
void MessageListenerRegistry::FUN_141b96bd0(void* message) {
    WriteLockScope scope = {&lock};
    scope.lock->FUN_141b10930();
    for (MessageListener*& listener : listeners) {
        if (listener && listener->IsActive())
            listener->Apply(message);
    }
    scope.Unlock();

}
}   // namespace f4m_141b96bd0

// @f4 0x141b96e80
namespace f4m_141b96e80 {
// Does nothing (an empty override or callback).
void FUN_141b96e80()
{
}
}   // namespace f4m_141b96e80

// @f4 0x141b96e90
namespace f4m_141b96e90 {
void FUN_141b96520();

void FUN_141b96e90(void)
{
    FUN_141b96520();
    return;
}
}   // namespace f4m_141b96e90
