// src/f4staging/f4blk_1406e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1406e7040
namespace f4m_1406e7040 {
class BGSProcedureKeepAnEyeOn; // src: RTTI
class IProcedure;              // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>  ProcedureKeepAnEyeOnCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03188;
extern "C" uint64_t      DAT_145a055d0;
extern "C" uint32_t      DAT_145a055d8;
extern "C" void          DAT_142bbae30();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureKeepAnEyeOnFactory() // src: RTTI
{
    DAT_145a03188.Assign( "KeepAnEyeOn" );

    if ( ( DAT_145a055d8 & 1 ) == 0 )
    {
        DAT_145a055d8 |= 1;
        void* self = new ( &DAT_145a055d0 )
            AutoRegisterFactory<ProcedureKeepAnEyeOnCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03188.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03188, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a055d0 )
            AutoRegisterCreator<BGSProcedureKeepAnEyeOn, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbae30 );
    }
}
}   // namespace f4m_1406e7040

// @f4 0x1406e7170
namespace f4m_1406e7170 {
struct PadTo8 { char pad[8]; };
struct BaseAt8 { char b; };
struct DerivedWithBaseAt8 : PadTo8, BaseAt8 { };
inline __int64 nullcast_down8(__int64 p) { return (__int64)static_cast<DerivedWithBaseAt8*>((BaseAt8*)p); }
inline __int64 nullcast_up8(__int64 p) { return (__int64)static_cast<BaseAt8*>((DerivedWithBaseAt8*)p); }
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
};
typedef __int64 (*Callback)(__int64);
typedef __int64 (*Callback2)(__int64, __int64, __int64);

void FUN_14000ac90(__int64, __int64);
__int64 FUN_1406aed70(__int64, __int64);
__int64 FUN_1406aeda0(__int64, __int64);
__int64 FUN_1406c09e0(__int64, int, __int64);
unsigned char FUN_1406e7360(__int64, __int64, __int64);

void FUN_1406e7170(__int64 value, __int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
    } locals;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 ptr4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 cursor;
    __int64 ptr5;
    int value8;
    __int64 value9;
    __int64 value10;
    __int64 ptr6;
    __int64 value11;
    __int64 ptr7;
    int value12;
    __int64 value13;
    __int64 value14;
    __int64 ptr8;
    __int64 value15;
    __int64 ptr9;
    ptr = *(__int64*)obj;
    ptr2 = *(__int64*)ptr;
    if (((unsigned char)((unsigned int)*(int*)((char*)ptr2 + 0x10) >> 11) & 1) == 0) {
        if (*(int*)((char*)ptr + 0x2c) == 0) {
            ptr3 = nullcast_down8(FUN_1406c09e0(value + 8, 0, *(__int64*)((char*)ptr + 0x10)));
            value2 = *(__int64*)((char*)*(__int64*)obj + 8);
            locals.fourth = ptr2;
            locals.fifth = value2;
            if (ptr3 != 0) {
                value3 = ((Callback)*(__int64*)((char*)*(__int64*)ptr3 + 0x58))(ptr3);
                value4 = value3;
                if (value3 != 0) {
                    ptr4 = FUN_1406aed70(value3, (__int64)&locals.third);
                    value5 = (__int64)&value6;
                    value7 = value4;
                    cursor = *(__int64*)ptr4;
                    FUN_1406aeda0(value7, value5);
                    if (cursor == value6) goto done;
                    do {
                        ptr5 = *(__int64*)((char*)cursor + 0x30);
                        cursor += 48;
                        value9 = ((Callback2)*(__int64*)((char*)ptr5 + 0x20))(cursor, (__int64)&value8, (__int64)&locals.fourth);
                        value10 = (__int64)&locals;
                        locals.first = 0;
                        FUN_14000ac90(value9, value10);
                        ptr6 = locals.first;
                        if (ptr6 != 0) {
                            value11 = *(unsigned char*)((char*)ptr6 + 0x1a) == 65 ? ptr6 : 0;
                            if (value11 != 0) {
                                cursor = FUN_1406e7360(value, value11, obj) != 0 ? value6 : cursor;
                            }
                            ptr7 = ptr6 + 32;
                            if (((unsigned int)(int)_InterlockedDecrement((long*)((char*)ptr7 + 8)) & 1023) == 0) {
                                *(__int64*)ptr7;
                                ((VObject*)ptr7)->Unk_01();
                            }
                        }
                    } while (cursor != value6);
                    goto done;
                }
                value13 = ((Callback2)*(__int64*)((char*)*(__int64*)ptr3 + 0x20))(ptr3, (__int64)&value12, (__int64)&locals.fourth);
                value14 = (__int64)&locals.second;
                locals.second = 0;
                FUN_14000ac90(value13, value14);
                ptr8 = locals.second;
                if (ptr8 != 0) {
                    value15 = *(unsigned char*)((char*)ptr8 + 0x1a) == 65 ? ptr8 : 0;
                    if (value15 != 0) {
                        FUN_1406e7360(value, value15, obj);
                    }
                    ptr9 = ptr8 + 32;
                    if (((unsigned int)(int)_InterlockedDecrement((long*)((char*)ptr9 + 8)) & 1023) == 0) {
                        *(__int64*)ptr9;
                        ((VObject2*)ptr9)->Unk_01();
                    }
                }
                done:;
            }
        }
    }
}
}   // namespace f4m_1406e7170

// @f4 0x1406e7360
namespace f4m_1406e7360 {
// src: PC_PDB_2019 0x1406e7360

// Private stand-in layouts for the game types; the real name is
// BGSProcedureKeepAnEyeOn::ConsiderPursuingActor, so the placeholder name is kept.

class IPackageDataAIWorldLocationHandle;

class Actor;
enum DETECTION_PRIORITY { DETECTION_PRIORITY_NORMAL = 3 };

struct Targeter {
    virtual void vfn0(); virtual void vfn1(); virtual void vfn2(); virtual void vfn3(); virtual void vfn4();
    virtual bool Accepts(Actor* target);
};

class DetectionState {
public:
    char pad[0x44];
    unsigned int uiLevelBits;
    char pad2[8];
    unsigned int uiFlags;
};

class Actor {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void vfn68();
    virtual void vfn69();
    virtual void vfn70();
    virtual void vfn71();
    virtual void vfn72();
    virtual void vfn73();
    virtual void vfn74();
    virtual void vfn75();
    virtual void vfn76();
    virtual void vfn77();
    virtual void vfn78();
    virtual void vfn79();
    virtual void vfn80();
    virtual void vfn81();
    virtual void vfn82();
    virtual void vfn83();
    virtual void vfn84();
    virtual void vfn85();
    virtual void vfn86();
    virtual void vfn87();
    virtual void vfn88();
    virtual void vfn89();
    virtual void vfn90();
    virtual void vfn91();
    virtual void vfn92();
    virtual void vfn93();
    virtual void vfn94();
    virtual void vfn95();
    virtual void vfn96();
    virtual void vfn97();
    virtual void vfn98();
    virtual void vfn99();
    virtual void vfn100();
    virtual void vfn101();
    virtual void vfn102();
    virtual void vfn103();
    virtual void vfn104();
    virtual void vfn105();
    virtual void vfn106();
    virtual void vfn107();
    virtual void vfn108();
    virtual void vfn109();
    virtual void vfn110();
    virtual void vfn111();
    virtual void vfn112();
    virtual void vfn113();
    virtual void vfn114();
    virtual void vfn115();
    virtual void vfn116();
    virtual void vfn117();
    virtual void vfn118();
    virtual void vfn119();
    virtual void vfn120();
    virtual void vfn121();
    virtual void vfn122();
    virtual void vfn123();
    virtual void vfn124();
    virtual void vfn125();
    virtual void vfn126();
    virtual void vfn127();
    virtual void vfn128();
    virtual void vfn129();
    virtual void vfn130();
    virtual void vfn131();
    virtual void vfn132();
    virtual void vfn133();
    virtual void vfn134();
    virtual void vfn135();
    virtual void vfn136();
    virtual void vfn137();
    virtual void vfn138();
    virtual void vfn139();
    virtual void vfn140();
    virtual void vfn141();
    virtual void vfn142();
    virtual void vfn143();
    virtual void vfn144();
    virtual void vfn145();
    virtual void vfn146();
    virtual void vfn147();
    virtual void vfn148();
    virtual void vfn149();
    virtual void vfn150();
    virtual void vfn151();
    virtual void vfn152();
    virtual void vfn153();
    virtual void vfn154();
    virtual void vfn155();
    virtual void vfn156();
    virtual void vfn157();
    virtual void vfn158();
    virtual void vfn159();
    virtual void vfn160();
    virtual void vfn161();
    virtual void vfn162();
    virtual void vfn163();
    virtual void vfn164();
    virtual void vfn165();
    virtual void vfn166();
    virtual void vfn167();
    virtual void vfn168();
    virtual void vfn169();
    virtual void vfn170();
    virtual void vfn171();
    virtual void vfn172();
    virtual void vfn173();
    virtual void vfn174();
    virtual void vfn175();
    virtual void vfn176();
    virtual void vfn177();
    virtual void vfn178();
    virtual void vfn179();
    virtual void vfn180();
    virtual void vfn181();
    virtual void vfn182();
    virtual void vfn183();
    virtual void vfn184();
    virtual void vfn185();
    virtual void vfn186();
    virtual void vfn187();
    virtual void vfn188();
    virtual void vfn189();
    virtual void vfn190();
    virtual void vfn191();
    virtual bool IsDisabledVirtual(int flag);
    char pad[0x130 - 8];
    unsigned int uiFormFlags;
    char pad1[0x2d0 - 0x134];
    unsigned int uiActorFlags;
    bool IsKnockedOut() const;
    DetectionState* RequestDetectionState(Actor* target, DETECTION_PRIORITY priority);
    void InitiateKeepAnEyeOnPackage(Actor* target, const IPackageDataAIWorldLocationHandle* a, const IPackageDataAIWorldLocationHandle* b);
};

struct ProcParams {
    Actor* pActor;
    char pad[8];
    void* pData;
};

struct ExecState {
    char pad[8];
    Targeter* pFirst;
    Targeter* pSecond;
};

struct ProcessContext {
    ProcParams* rParams;
    ExecState* rExecState;
};

void* FUN_1406c09e0(void* params, unsigned int index, void* data);
__forceinline static void* AllocFrom(void* pParams, unsigned int index, void* pData)
{
    return FUN_1406c09e0(pParams, index, pData);
}

struct KeepAnEyeOn {
    char pad[8];
    char Params[8];
    bool ConsiderPursuingActor(Actor* apTarget, ProcessContext& arContext) const;
};

bool KeepAnEyeOn::ConsiderPursuingActor(Actor* apTarget, ProcessContext& arContext) const
{
    ProcParams* params = arContext.rParams;
    ExecState* state = arContext.rExecState;
    Actor* actor = params->pActor;
    bool result = false;
    if (apTarget && actor != apTarget && !apTarget->IsDisabledVirtual(0)
        && (apTarget->uiFormFlags & 0x1e0000) != 0x20000
        && !apTarget->IsKnockedOut()
        && !((unsigned char)(apTarget->uiActorFlags >> 31) & 1)
        && (apTarget->uiFormFlags & 0x1e0000) != 0x60000
        && state->pFirst->Accepts(apTarget)
        && !(state->pSecond && state->pSecond->Accepts(apTarget))) {
        DetectionState* ds = actor->RequestDetectionState(apTarget, DETECTION_PRIORITY_NORMAL);
        unsigned int levelBits = 0;
        if (ds) levelBits = ds->uiLevelBits;
        float level = *(float*)&levelBits;
        if (ds && level > 0.0f && !((unsigned char)(ds->uiFlags >> 3) & 1)) {
            void* p1 = AllocFrom((void*)&Params, 1, arContext.rParams->pData);
            IPackageDataAIWorldLocationHandle* loc1 = p1 ? (IPackageDataAIWorldLocationHandle*)((char*)p1 - 8) : 0;
            void* p2 = AllocFrom((void*)&Params, 2, arContext.rParams->pData);
            IPackageDataAIWorldLocationHandle* loc2 = p2 ? (IPackageDataAIWorldLocationHandle*)((char*)p2 - 8) : 0;
            actor->InitiateKeepAnEyeOnPackage(apTarget, loc1, loc2);
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1406e7360

// @f4 0x1406e74e0
namespace f4m_1406e74e0 {
extern void* DAT_142cf03d8[];
extern void* DAT_142c49808[];
void FUN_1406e7510(void* apThis);

void FUN_1406e74e0(void** apThis)
{
	*apThis = DAT_142cf03d8;
	FUN_1406e7510(apThis);
	*apThis = DAT_142c49808;
}
}   // namespace f4m_1406e74e0

// @f4 0x1406e7510
namespace f4m_1406e7510 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);
uint64_t FUN_140005480();
uint64_t FUN_140004370(uint64_t, uint64_t);

void FUN_1406e7510(int64_t argument1)



{

  int64_t *value1;

  uint64_t value2;

  uint64_t value3;

  int64_t *value4;

  

  value1 = *(int64_t **)(argument1 + 8);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = FUN_140005480();

    value4 = (int64_t *)FUN_140004370((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t **)(argument1 + 0x10);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = FUN_140005480();

    value4 = (int64_t *)FUN_140004370((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback4*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  *(uint64_t *)(argument1 + 8) = 0;

  *(uint64_t *)(argument1 + 0x10) = 0;

  return;

}
}   // namespace f4m_1406e7510

// @f4 0x1406e75c0
namespace f4m_1406e75c0 {
// src: PC_PDB_2019 0x1406e75c0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here and
// SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size to
// SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// bool 0x140006c00; SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadFormBuffer;
class CustomActorPackageData;

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 22, QType and SaveGame in slots 23 and 24)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void unknownVirtual008();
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
    virtual const BSFixedString& QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 5, SaveGame and LoadGame in slots 6 and 7)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apPackageData);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apPackageData);
};

// src: PDB 1.10.155 (base: BGSTypedItem<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>, members, SaveGame;
// the size, 0x18)
class BGSProcedureKeepAnEyeOnExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

private:
    const IAIWorldLocation* pObservationLoc;
    const IAIWorldLocation* pEndPursuitLoc;
};

// Saves, for the observation location and then the end-of-pursuit location, whether it is set and, when it is, its
// type's name and the location itself. The package data parameter is unnamed in the PDB and unused. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void BGSProcedureKeepAnEyeOnExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bobservationLoc = pObservationLoc != 0;
    apSaveGameBuffer->SaveData(&bobservationLoc, sizeof(bobservationLoc), 0);
    if (bobservationLoc)
    {
        apSaveGameBuffer->SaveString(pObservationLoc->QType().QString(), 0);
        pObservationLoc->SaveGame(apSaveGameBuffer);
    }
    bool bendPursuitLoc = pEndPursuitLoc != 0;
    apSaveGameBuffer->SaveData(&bendPursuitLoc, sizeof(bendPursuitLoc), 0);
    if (bendPursuitLoc)
    {
        apSaveGameBuffer->SaveString(pEndPursuitLoc->QType().QString(), 0);
        pEndPursuitLoc->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace f4m_1406e75c0

// @f4 0x1406e76c0
namespace f4m_1406e76c0 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void FUN_141b41ca0();       // constructor (empty string)
    void FUN_141b41e60();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void FUN_140d06d40(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class CustomActorPackageData;

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    void reset()
    {
        T* pointer = m_pointer;
        if (pointer) {
            m_pointer = 0;
            if (_InterlockedDecrement(&pointer->m_refCount) == 0)
                delete pointer;
        }
    }

    T* m_pointer;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

// src: PC_PDB_2019 (BGSProcedureKeepAnEyeOnExecState)
class BGSProcedureKeepAnEyeOnExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pObservationLoc;    // 08
    const IAIWorldLocation* pEndPursuitLoc;     // 10
};

// src: PC_PDB_2019 0x1406e76c0
void BGSProcedureKeepAnEyeOnExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bobservationLoc;
    apLoadGameBuffer->LoadDataEndian(&bobservationLoc, sizeof(bobservationLoc), sizeof(bobservationLoc));
    if (bobservationLoc) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pObservationLoc = location;
        string.FUN_141b41e60();
    }
    bool bendPursuitLoc;
    apLoadGameBuffer->LoadDataEndian(&bendPursuitLoc, sizeof(bendPursuitLoc), sizeof(bendPursuitLoc));
    if (bendPursuitLoc) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pEndPursuitLoc = location;
        string.FUN_141b41e60();
    }
}
}   // namespace f4m_1406e76c0

// @f4 0x1406e78a0
namespace f4m_1406e78a0 {
struct FUN_1406ca410_Sub {
    void* vtable;
};

struct FUN_1406ca410_Obj {
    uint64_t unk00;
    FUN_1406ca410_Sub* unk08;
    FUN_1406ca410_Sub* unk10;
};

extern "C" void FUN_1406e78a0(FUN_1406ca410_Obj* self, void* arg)
{
    FUN_1406ca410_Sub* a = self->unk08;
    if (a != nullptr) {
        void** vt = *reinterpret_cast<void***>(a);
        reinterpret_cast<void(*)(FUN_1406ca410_Sub*)>(vt[0x1A])(a);
    }
    FUN_1406ca410_Sub* b = self->unk10;
    if (b != nullptr) {
        void** vt = *reinterpret_cast<void***>(b);
        reinterpret_cast<void(*)(FUN_1406ca410_Sub*, void*)>(vt[0x1A])(b, arg);
    }
}
}   // namespace f4m_1406e78a0

// @f4 0x1406e7900
namespace f4m_1406e7900 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406e7900(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406e7900

// @f4 0x1406e7930
namespace f4m_1406e7930 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406e7930(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406e7930

// @f4 0x1406e7950
namespace f4m_1406e7950 {
struct BSFixedString_1406e7950 {
    const char* data;
};

struct _Obj_1406e7950 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406e7950 {
    void** vtbl;
    _Obj_1406e7950* GetObj() {
        typedef _Obj_1406e7950* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406e7950 {
    const char* key;
    _Val_1406e7950* val;
    _Entry_1406e7950* next;
};

extern "C" {
    extern BSFixedString_1406e7950 DAT_145a03188;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406e7950 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406e7950* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406e7950* entries;

    _Entry_1406e7950* Find(uint32_t h, const BSFixedString_1406e7950& key) {
        _Entry_1406e7950* res = 0;
        if (entries) {
            _Entry_1406e7950* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_1406e7950* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406e7950() {
    _Table_1406e7950* tbl = FUN_140012080();
    const BSFixedString_1406e7950& k = DAT_145a03188;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406e7950* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406e7950* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406e7950

// @f4 0x1406e7a10
namespace f4m_1406e7a10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e7a10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e7a10

// @f4 0x1406e7a90
namespace f4m_1406e7a90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e7a90(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e7a90

// @f4 0x1406e7b40
namespace f4m_1406e7b40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406e7b40(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406e7b40

// @f4 0x1406e7b60
namespace f4m_1406e7b60 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406e7b60(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406e7b60

// @f4 0x1406e7bb0
namespace f4m_1406e7bb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406e7bb0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406e7bb0

// @f4 0x1406e7c00
namespace f4m_1406e7c00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406e7c00(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406e7c00

// @f4 0x1406e7c80
namespace f4m_1406e7c80 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1406e7c80(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e7c80

// @f4 0x1406e7cc0
namespace f4m_1406e7cc0 {
void FUN_1400115b0(void* apArg1);

int FUN_1406e7cc0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406e7cc0

// @f4 0x1406e7d00
namespace f4m_1406e7d00 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1406e7d00(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e7d00

// @f4 0x1406e7d30
namespace f4m_1406e7d30 {
// Looks the element up in the owner.  src: reasoned name
extern "C" void* FUN_1406c09e0(void* aOwner, int aIndex, void* aKey);

// Looks the element up and returns its container.
// src: reasoned name
void* FUN_1406e7d30(void* a1, void** a2, int a3)
{
    void* key = *(void**)((char*)*a2 + 0x10);
    void* result = FUN_1406c09e0((char*)a1 + 8, a3, key);
    if (result != NULL)
        return (char*)result - 8;
    return NULL;
}
}   // namespace f4m_1406e7d30

// @f4 0x1406e7d60
namespace f4m_1406e7d60 {
class BSFixedString;
class IProcedure;
class BGSProcedureKeepAnEyeOn;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void FUN_140012820(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* FUN_140012080();

    void* vtable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::FUN_140012080()->factories.FUN_140012820(key, factory);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>(key)
    {
    }

    AutoRegisterCreator* FUN_1406e7d60(const BSFixedString& key);
};

typedef AutoRegisterCreator<BGSProcedureKeepAnEyeOn,
    BSTCreateFactoryManager<BSFixedString, IProcedure, 256> > KeepAnEyeOnCreator;

template <>
KeepAnEyeOnCreator* KeepAnEyeOnCreator::FUN_1406e7d60(const BSFixedString& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_1406e7d60

// @f4 0x1406e7db0
namespace f4m_1406e7db0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf6940;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406e7db0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf6940;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406e7db0

// @f4 0x1406e7e00
namespace f4m_1406e7e00 {
struct ProcedureCondition;
struct ConditionArrayStorage
{
    ProcedureCondition* entries;
    uint32_t capacity;
    uint32_t count;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureKeepAnEyeOnParamTypes[];

ConditionArrayStorage* FUN_141b10fd0(ConditionArrayStorage* storage);
uint32_t* FUN_141b10d00(uint32_t* count);

struct ConditionArray
{
    ConditionArrayStorage storage;
    uint32_t count;
};

struct ProcedureConditions
{
    ConditionArray array;
    bool active;

    ProcedureConditions()
    {
        FUN_141b10fd0(&array.storage);
        FUN_141b10d00(&array.count);
        active = false;
    }
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : procedureFlags(0), parent(0) {}

    virtual void Execute();

    ProcedureConditions conditions;
    uint32_t procedureFlags;
    BGSProcedureBase* parent;
};

template<class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped : public Base
{
public:
    BGSProcedureTyped() {}
    BGSProcedureTyped* FUN_1406e7e00();
};

template<>
BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>*
BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::FUN_1406e7e00()
{
    this->BGSProcedureTyped::BGSProcedureTyped();
    return this;
}
}   // namespace f4m_1406e7e00

// @f4 0x1406e7e60
namespace f4m_1406e7e60 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureKeepAnEyeOn)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureKeepAnEyeOn : public BGSProcedureBase
{
public:
    BGSProcedureKeepAnEyeOn();
};

BGSProcedureKeepAnEyeOn::BGSProcedureKeepAnEyeOn()
{
}
}   // namespace f4m_1406e7e60

// @f4 0x1406e7f20
namespace f4m_1406e7f20 {
// MemoryManager::Instance's inline storage for its allocation bookkeeping.
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
// IBSTCreator<IProcedure>::`vftable'.
extern const unsigned char DAT_142c49d38[];

void FUN_141b0f2e0(unsigned char* buffer, void* ptr, bool freeBlock); // MemoryManager::Deallocate
void FUN_141b0f450(unsigned char* buffer, unsigned* initFence);      // MemoryManager::UpdateInitState

struct AutoRegisterCreator
{
    const unsigned char* vftable;
};

// AutoRegisterCreator<BGSProcedureKeepAnEyeOn,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor' // src: PDB 1.10.155
AutoRegisterCreator* FUN_1406e7f20(AutoRegisterCreator* creator, unsigned char flags)
{
    creator->vftable = DAT_142c49d38;
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1406e7f20

// @f4 0x1406e7f70
namespace f4m_1406e7f70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406e7f70(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406e7f70

// @f4 0x1406e7fc0
namespace f4m_1406e7fc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406e7fc0(void* apArg1, int apArg2)
{
    FUN_140010cf0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406e7fc0
