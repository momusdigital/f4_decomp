// Functions of game/interface/menus/PipboyMapMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "Setting.h"
#include "shared/BSPathingLockData.h"
#include "shared/MemberValue.h"
#include "shared/FixedString.h"
#include "shared/PipboyValue.h"
#include "BSHandleRefObject.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/TESObjectCELL.h"
#include "enums/BSContainer.h"

// @f4 0x140b85d60  game/interface/menus/PipboyMapMenu.cpp:383
namespace ns_PipboyMapMenu_SetMapPageObj {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    // Scaleform::GFx::Value::operator=  // src: modding community (Buffout 4 PDB)
    Value& Scaleform_GFx_Value_operator_assign(const Value& src);

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The thread's memory context.  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Files the thread's allocations under one memory context while it exists.  src: reasoned
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = previous; }

    uint32_t previous;
};

// The Pipboy map page.  src: RTTI
class PipboyMapMenu {
public:
    // PipboyMapMenu::SetMapPageObj  // src: modding community (Buffout 4 PDB)
    void SetMapPageObj(Scaleform::GFx::Value& object);

    uint8_t pad000[0x30];  // src: reasoned (the page object starts at +0x30)
    Scaleform::GFx::Value mapPageObj;
    uint8_t pad050[0xc];
    bool texturesLoaded;  // src: reasoned (+0x5c)
};

// Keeps the movie's map page object; tells it at once when the map textures are already loaded.
void PipboyMapMenu::SetMapPageObj(Scaleform::GFx::Value& arObj)
{
    ScopedMemoryContext context(0x44);
    mapPageObj.Scaleform_GFx_Value_operator_assign(arObj);
    if (texturesLoaded) {
        mapPageObj.Invoke("onMapTexturesLoaded", 0, 0, 0);
    }
}
}   // namespace ns_PipboyMapMenu_SetMapPageObj

// @f4 0x140b86000  game/interface/menus/PipboyMapMenu.cpp:398
namespace ns_PipboyMapMenu_UpdateData {
struct MovieInterface {void* methods; void* movie;};
struct MovieValue;
void Scaleform_GFx_Value_ObjectInterface_SetMember(MovieInterface*, void*, const char*, const MovieValue*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieInterface*, MovieValue*, void*);
bool Scaleform_GFx_Value_ObjectInterface_GetMember(MovieInterface*, void*, const char*, MovieValue*, bool);
struct MovieValue {
    MovieInterface* objectInterface;
    enum Type { Undefined, Boolean = 2, String = 6, Array = 9, UInt = 4, Number = 5, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; double floating; void* object; bool boolean; const char* text; } data;
    void* movieState;
    MovieValue() : objectInterface(0), type(Undefined) {}
    explicit MovieValue(bool v) : objectInterface(0), type(Boolean) { data.boolean = v; }
    explicit MovieValue(const char* v) : objectInterface(0), type(String) { data.text = v; }
    explicit MovieValue(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    explicit MovieValue(float value) : objectInterface(0), type(Number) { data.floating = value; }
    ~MovieValue() { Clear(); }
    void Release() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0)
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
    }
    void Clear() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    Type GetType() const { return static_cast<Type>(type & Mask); }
    bool IsObject() const { return static_cast<uint32_t>(GetType() - 8) <= 3; }
    void Get(const char* name, MovieValue& value) {
        Scaleform_GFx_Value_ObjectInterface_GetMember(objectInterface, data.object, name, &value, GetType() == Display);
    }
    void Set(const char* name, MovieValue& value) {
        Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
};


struct PipboyMapMenu { void* methods; MovieValue* display; };
struct PipObject;
struct MapData { unsigned char mapObjects[0x228]; PipObject* world; PipObject* local; };
struct PipDataManager { unsigned char dataGroups[0x7f0]; MapData map; };
extern PipDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
struct PipNumber { unsigned char valueHeader[0x18]; float value; };
extern FixedString PipboyMapData_MapExtentsNorthWestXKeySC, PipboyMapData_MapExtentsNorthWestYKeySC, PipboyMapData_MapExtentsNorthEastXKeySC, PipboyMapData_MapExtentsNorthEastYKeySC, PipboyMapData_MapExtentsSouthWestXKeySC, PipboyMapData_MapExtentsSouthWestYKeySC;
PipNumber* PipboyObject_GetPrimitiveMember_float_ToggleRadioStationCommand(PipObject*, FixedString*);
const char* PipboyMapData_GetCurrCellName(MapData*);
const char* PipboyMapData_GetCurrWorldspaceName(MapData*);
const char* PipboyMapData_GetWorldMapTextureName(MapData*);
void PipboyMapMenu_UpdateMarkers(PipboyMapMenu*, MovieValue*, uint32_t);
inline void SetCoordinate(MovieValue& corner, const char* axis, PipNumber* number) {
    MovieValue coordinate(number->value);
    corner.Set(axis, coordinate);
}
void PipboyMapMenu_UpdateData(PipboyMapMenu* menu) {
    MovieValue currTab;
    bool local = false;
    menu->display->Get("CurrentTab", currTab);
    if (currTab.GetType() == MovieValue::UInt) local = currTab.data.integer == 1;
    MovieValue MarkersArrayObj;
    menu->display->Get(local ? "LocalMapMarkers" : "WorldMapMarkers", MarkersArrayObj);
    if (MarkersArrayObj.GetType() == MovieValue::Array)
        PipboyMapMenu_UpdateMarkers(menu, &MarkersArrayObj, local ? 1u : 0u);
    MapData* map = &BSTSingletonSDMBase_pinstanceS_PipboyDataManager->map;
    PipObject* coordinates = local ? map->local : map->world;
    MovieValue mapNWCorner;
    menu->display->Get(local ? "LocalMapNWCorner" : "WorldMapNWCorner", mapNWCorner);
    if (mapNWCorner.IsObject()) {
        SetCoordinate(mapNWCorner, "x", PipboyObject_GetPrimitiveMember_float_ToggleRadioStationCommand(coordinates, &PipboyMapData_MapExtentsNorthWestXKeySC));
        SetCoordinate(mapNWCorner, "y", PipboyObject_GetPrimitiveMember_float_ToggleRadioStationCommand(coordinates, &PipboyMapData_MapExtentsNorthWestYKeySC));
    }
    MovieValue mapNECorner;
    menu->display->Get(local ? "LocalMapNECorner" : "WorldMapNECorner", mapNECorner);
    if (mapNECorner.IsObject()) {
        SetCoordinate(mapNECorner, "x", PipboyObject_GetPrimitiveMember_float_ToggleRadioStationCommand(coordinates, &PipboyMapData_MapExtentsNorthEastXKeySC));
        SetCoordinate(mapNECorner, "y", PipboyObject_GetPrimitiveMember_float_ToggleRadioStationCommand(coordinates, &PipboyMapData_MapExtentsNorthEastYKeySC));
    }
    MovieValue mapSWCorner;
    menu->display->Get(local ? "LocalMapSWCorner" : "WorldMapSWCorner", mapSWCorner);
    if (mapSWCorner.IsObject()) {
        SetCoordinate(mapSWCorner, "x", PipboyObject_GetPrimitiveMember_float_ToggleRadioStationCommand(coordinates, &PipboyMapData_MapExtentsSouthWestXKeySC));
        SetCoordinate(mapSWCorner, "y", PipboyObject_GetPrimitiveMember_float_ToggleRadioStationCommand(coordinates, &PipboyMapData_MapExtentsSouthWestYKeySC));
    }
    if (local) {
        MovieValue location(PipboyMapData_GetCurrCellName(map));
        menu->display->Set("CurrLocationName", location);
    } else {
        MovieValue location(PipboyMapData_GetCurrWorldspaceName(map));
        menu->display->Set("CurrLocationName", location);
    }
    {
        MovieValue texture(PipboyMapData_GetWorldMapTextureName(map));
        menu->display->Set("WorldMapTextureName", texture);
    }
}
}   // namespace ns_PipboyMapMenu_UpdateData

// @f4 0x140b86720  game/interface/menus/PipboyMapMenu.cpp:483
namespace ns_PipboyMapMenu_UpdateTravelLocationMarkers {
// Private stand-ins for the engine and Scaleform types this function touches (layouts from the PDB facts and
// the function's own accesses).

namespace Scaleform
{
    namespace GFx
    {
        class Movie;

        // Scaleform::GFx::Value (PDB layout, 0x20); members are the SDK's inline forms
        class Value
        {
        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_UInt = 0x04,
                VT_DisplayObject = 0x0a,
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* val, void* pobj);
                unsigned int GetArraySize(void* pdata) const;
                bool GetElement(void* pdata, unsigned int idx, Value* pval) const;
                bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
                bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
                bool PushBack(void* pdata, const Value& value);
            };

            union ValueUnion
            {
                unsigned int UIValue;
                void* pData;
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
            void SetUndefined()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
            bool GetElement(unsigned int idx, Value* pval) const { return pObjectInterface->GetElement(mValue.pData, idx, pval); }
            bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject()); }
            bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }
            bool PushBack(const Value& val) { return pObjectInterface->PushBack(mValue.pData, val); }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

            ObjectInterface* pObjectInterface;   // 0x0
            ValueType Type;   // 0x8
            ValueUnion mValue;   // 0x10
            unsigned __int64 DataAux;   // 0x18
        };

        class Movie
        {
        public:
            void CreateArray(Value* pv);
        };
    }
}

using Scaleform::GFx::Value;
using Scaleform::GFx::Movie;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QRefCount() const { return m_uiRefCount & 0x3ff; }
    unsigned int QHandleIndex() const { return m_uiRefCount >> 11; }
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }

    unsigned int m_uiRefCount;
};

class TESForm
{
public:
    unsigned char GetFormType() const { return cFormType; }

    unsigned __int64 unk00;
    unsigned __int64 SourceFiles_pArray;
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
};

class TESWorldSpace : public TESForm
{
public:
    TESWorldSpace* GetParentWorldSimple() const;
};

class TESObjectREFR : public TESForm
{
public:
    TESWorldSpace* GetWorldspace();

    BSHandleRefObject handleRefObject;   // 0x20
};

class BGSKeyword : public TESForm
{
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array over the heap allocator (the game's out-of-line constructors and destructors).
template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
    T& operator[](unsigned int uiIndex) const { return static_cast<T*>(allocator.data)[uiIndex]; }
    unsigned int GetSize() const { return base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BGSLocation : public TESForm
{
public:
    static void GetLinkedLocations(const BGSKeyword& arKeyword, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>& arLocations);

    unsigned __int64 unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    unsigned __int64 unk060, unk068;
    unsigned int worldLocMarker;   // 0x70, the reference handle of the location's map marker
};

class TESObjectREFRHandle;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFRHandle* handle, TESObjectREFR* ref);

extern unsigned int BSUntypedPointerHandle_21_5_hNull;

// BSPointerHandle<TESObjectREFR>: a reference handle (the inline create from a reference).
class TESObjectREFRHandle
{
public:
    TESObjectREFRHandle(unsigned int auiHandle) : uiHandle(auiHandle) {}
    TESObjectREFRHandle(TESObjectREFR* apRef)
    {
        if (apRef && apRef->handleRefObject.QRefCount() == 0)
            uiHandle = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(this, apRef);
    }
    unsigned int uiHandle;
};

// NiPointer<TESObjectREFR>
class TESObjectREFRPtr
{
public:
    TESObjectREFRPtr() : m_pObject(0) {}
    ~TESObjectREFRPtr()
    {
        if (m_pObject)
            m_pObject->handleRefObject.DecRefCount();
    }
    TESObjectREFRPtr& operator=(TESObjectREFR* apObject)
    {
        TESObjectREFR* pPrevious = m_pObject;
        if (pPrevious != apObject)
        {
            if (apObject)
                apObject->handleRefObject.IncRefCount();
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->handleRefObject.DecRefCount();
        }
        return *this;
    }
    operator TESObjectREFR*() const { return m_pObject; }
    TESObjectREFR* operator->() const { return m_pObject; }

    TESObjectREFR* m_pObject;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const TESObjectREFRHandle& arHandle, TESObjectREFR*& arpRef);

struct HandleEntry
{
    unsigned int bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
inline bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const TESObjectREFRHandle& arHandle, TESObjectREFRPtr& arSmartPointer)
{
    unsigned int bits = arHandle.uiHandle;
    if (bits)
    {
        unsigned int index = bits & 0x1fffff;
        unsigned int age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        // Q14: the handle object sits at +0x20 of the reference
        BSHandleRefObject* pObject = entry.object;
        arSmartPointer = pObject ? reinterpret_cast<TESObjectREFR*>(reinterpret_cast<char*>(pObject) - 0x20) : 0;
        unsigned int entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || arSmartPointer->handleRefObject.QHandleIndex() != index)
            arSmartPointer = 0;
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

class BSPathingLocation
{
public:
    ~BSPathingLocation();
    float x;   // 0x0
    float y;
    float z;
    unsigned int unk0c;
    const BSNavmeshInfo* pNavMesh;   // 0x10
    const void* pNavMeshes;   // 0x18
    BSPathingCell* spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b
    unsigned int unk2c;
};

struct TeleportPathEntry
{
    bool bValid;
    unsigned char unk01;
    unsigned short unk02;
    unsigned int unk04;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
};

struct TeleportPathDoor
{
    TESObjectREFR* pDoor;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
};

class TeleportPath
{
public:
    TeleportPath();
    ~TeleportPath();

    BSTArray<TeleportPathEntry, BSTArrayHeapAllocator> PathA;   // 0x0
    BSTArray<TeleportPathDoor, BSTArrayHeapAllocator> DoorA;   // 0x18
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
};

class PathingLockData : public BSPathingLockData
{
public:
    PathingLockData(const unsigned int* apActorHandle, bool abLockDoors);
    virtual ~PathingLockData();
    unsigned __int64 unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040;
};

namespace BSPathing
{
    enum TELEPORT_DOOR_PATH_RESTRICTION
    {
        TDPR_NONE = 0
    };
    enum DOOR_LOCK_DISPOSITION
    {
        DLD_DEFAULT = 0
    };
}

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
    bool BuildTeleportDoorPath(const BSPathingLocation& arStart, const BSPathingLocation& arEnd, TeleportPath* apPath,
                               BSPathing::TELEPORT_DOOR_PATH_RESTRICTION aeRestriction, float afMaxDistance, BSPathingLockData* apLockData,
                               BSPathing::DOOR_LOCK_DISPOSITION aeDisposition);
};

class PipboyObject;

struct PipboyObjectEntry
{
    unsigned __int64 key;
    const PipboyObject* value;
    PipboyObjectEntry* next;
};

// The object table's scatter-table walk (the engine's inline iterator).
class PipboyObjectTable
{
public:
    class iterator
    {
    public:
        iterator(PipboyObjectEntry* apFirst, PipboyObjectEntry* apLast) : pCurrent(apFirst), pEnd(apLast) {}
        iterator& operator++()
        {
            do
                ++pCurrent;
            while (pCurrent < pEnd && !pCurrent->next);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        PipboyObjectEntry* operator->() const { return pCurrent; }

        PipboyObjectEntry* pCurrent;
        PipboyObjectEntry* pEnd;
    };

    static bool IsEmpty(const PipboyObjectEntry* apEntry, const PipboyObjectEntry* apLast) { return apEntry < apLast && !apEntry->next; }
    template <class F>
    void ForEach(F& arFunctor)
    {
        iterator it = begin();
        iterator last = end();
        for (int result = 1; it != last && result == 1; ++it)
            result = arFunctor(it->key, it->value);
    }
    template <class F>
    void ForEachV(F aFunctor)
    {
        iterator it = begin();
        iterator last = end();
        for (int result = 1; it != last && result == 1; ++it)
            result = aFunctor(it->key, it->value);
    }
    static iterator BeginR(PipboyObjectTable* __restrict apTable)
    {
        iterator it(0, 0);
        if (apTable->entries)
        {
            it.pCurrent = apTable->entries;
            it.pEnd = apTable->entries + apTable->capacity;
            while (IsEmpty(it.pCurrent, it.pEnd))
                ++it.pCurrent;
        }
        return it;
    }
    static iterator EndR(PipboyObjectTable* __restrict apTable)
    {
        if (apTable->entries)
            return iterator(apTable->entries + apTable->capacity, apTable->entries + apTable->capacity);
        return iterator(0, 0);
    }
    iterator begin()
    {
        iterator it(0, 0);
        if (entries)
        {
            it.pCurrent = entries;
            it.pEnd = entries + capacity;
            while (IsEmpty(it.pCurrent, it.pEnd))
                ++it.pCurrent;
        }
        return it;
    }
    iterator end()
    {
        if (entries)
            return iterator(entries + capacity, entries + capacity);
        return iterator(0, 0);
    }

    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int capacity;   // 0xc
    unsigned int free;   // 0x10
    unsigned int good;   // 0x14
    void* sentinel;   // 0x18
    void* allocator;   // 0x20
    PipboyObjectEntry* entries;   // 0x28
};

class PipboyDataManager
{
public:
    unsigned __int64 unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    unsigned __int64 unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    unsigned __int64 unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    unsigned __int64 unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    unsigned __int64 unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    unsigned __int64 unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    unsigned __int64 unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    unsigned __int64 unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    unsigned __int64 unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    unsigned __int64 unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    unsigned __int64 unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    unsigned __int64 unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    unsigned __int64 unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    unsigned __int64 unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    unsigned __int64 unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
    unsigned __int64 unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8;
    unsigned __int64 unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    unsigned __int64 unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    unsigned __int64 unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
    unsigned __int64 unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
    unsigned __int64 unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    unsigned __int64 unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    unsigned __int64 unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8;
    unsigned __int64 unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;
    unsigned __int64 unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    unsigned __int64 unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    unsigned __int64 unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
    unsigned __int64 unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8;
    unsigned __int64 unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    unsigned __int64 unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    unsigned __int64 unk780, unk788, unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8;
    unsigned __int64 unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8;
    unsigned __int64 unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    unsigned __int64 unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    unsigned __int64 unk880, unk888, unk890, unk898, unk8a0, unk8a8, unk8b0, unk8b8;
    unsigned __int64 unk8c0, unk8c8, unk8d0, unk8d8;
    PipboyObjectTable ObjectTable;   // 0x8e0
};

// Q14: stand-ins for the two lambdas (their captures by reference; the call bodies are the game's own).
struct AddTravelLocationMarker
{
    int operator()(unsigned __int64 key, const PipboyObject* value) { return PipboyMapMenu_lambda_ccbe45fa_operator_call(key, value); }
    int PipboyMapMenu_lambda_ccbe45fa_operator_call(unsigned __int64 key, const PipboyObject* value);

    Movie** papMovie;
    Value* psfTravelLocationMarker;
    BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>* punmolestedLinkedWorkshopLocs;
    Value* parMarkerArray;
};

struct UnlinkWorkshopLocation
{
    int operator()(unsigned __int64 key, const PipboyObject* value) { return PipboyMapMenu_lambda_f1f1bb7a_operator_call(key, value); }
    int PipboyMapMenu_lambda_f1f1bb7a_operator_call(unsigned __int64 key, const PipboyObject* value);

    TeleportPath* pretPath;
    int* pmarkerArrayIndex;
    BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>* punmolestedLinkedWorkshopLocs;
    unsigned int* pindex;
    Value* parMarkerArray;
    unsigned int* puiRemoved;
};

class PipboySubMenu
{
public:
    unsigned __int64 unk00, unk08, unk10;
};

class PipboyMapMenu : public PipboySubMenu
{
public:
    void UpdateTravelLocationMarkers(Value& arMarkerArray, Movie* apMovie);
};

extern TESForm* Workshop_WorkshopLocationShareResourcesKeyword_pForm;
extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern unsigned int hPlayer_2;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern "C" const char str_workshopLinkedLocs[];

// Q14: the checked keyword cast of the default-object form (form type 4)
static inline BGSKeyword* AsKeyword(TESForm* apForm)
{
    return apForm && apForm->GetFormType() == 4 ? static_cast<BGSKeyword*>(apForm) : 0;
}

// Q14: the two world-space walks keep their top-tested form through these tests
static inline bool NotSame(const TESWorldSpace* apWorld, const TESWorldSpace* apOther, bool& abSame)
{
    return apWorld && !(abSame = apWorld == apOther);
}

// src: PC_PDB_2019 0x140b86720
void PipboyMapMenu::UpdateTravelLocationMarkers(Value& arMarkerArray, Movie* apMovie)
{
    BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> linkedWorkshopLocs;
    BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> unmolestedLinkedWorkshopLocs;
    Value sfTravelLocationMarker;
    BGSLocation::GetLinkedLocations(*AsKeyword(Workshop_WorkshopLocationShareResourcesKeyword_pForm), linkedWorkshopLocs);
    BGSLocation::GetLinkedLocations(*AsKeyword(Workshop_WorkshopLocationShareResourcesKeyword_pForm), unmolestedLinkedWorkshopLocs);
    {
        // Q14: restrict lets the table read move ahead of the functor stores
        PipboyDataManager* __restrict pManager = BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
        AddTravelLocationMarker addMarker = { &apMovie, &sfTravelLocationMarker, &linkedWorkshopLocs, &arMarkerArray };
        PipboyObjectTable::iterator it = pManager->ObjectTable.begin();
        PipboyObjectTable::iterator last = pManager->ObjectTable.end();
        for (int result = 1; it != last && result == 1; ++it)
            result = addMarker(it->key, it->value);
    }

    for (unsigned int index = 0; index < linkedWorkshopLocs.GetSize(); ++index)
    {
        unsigned int locUnlinked;
        unsigned int locLinked;
        if (linkedWorkshopLocs[index].first >= arMarkerArray.GetArraySize() &&
            linkedWorkshopLocs[index].second < arMarkerArray.GetArraySize())
        {
            locUnlinked = linkedWorkshopLocs[index].first;
            locLinked = unmolestedLinkedWorkshopLocs[index].second;
        }
        else if (linkedWorkshopLocs[index].second >= arMarkerArray.GetArraySize() &&
                 linkedWorkshopLocs[index].first < arMarkerArray.GetArraySize())
        {
            locUnlinked = linkedWorkshopLocs[index].second;
            locLinked = unmolestedLinkedWorkshopLocs[index].first;
        }
        else
        {
            locUnlinked = 0;
            locLinked = 0;
        }

        if (locUnlinked && locLinked)
        {
            BGSLocation* pLinked = static_cast<BGSLocation*>(TESForm_GetFormByNumericID(locLinked));
            BGSLocation* pUnlinked = static_cast<BGSLocation*>(TESForm_GetFormByNumericID(locUnlinked));
            TESObjectREFRHandle linkedHandle(pLinked->worldLocMarker);
            TESObjectREFRPtr spLinkedMarker;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(linkedHandle, spLinkedMarker);
            TESObjectREFRHandle unlinkedHandle(pUnlinked->worldLocMarker);
            TESObjectREFRPtr spUnlinkedMarker;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(unlinkedHandle, spUnlinkedMarker);
            // Q14: the linked marker is tested through the smart pointer, the unlinked one through a local copy
            if (spLinkedMarker)
            {
                TESObjectREFR* pUnlinkedMarker = spUnlinkedMarker;
                if (pUnlinkedMarker)
                {
                unsigned int playerHandle = hPlayer_2;
                PathingLockData playerLockData(&playerHandle, true);
                TeleportPath retPath;
                Pathing* pPathing = BSTSingletonSDMBase_pinstanceS_Pathing;
                pPathing->BuildTeleportDoorPath(pPathing->MakePathingLocation(spLinkedMarker),
                                                pPathing->MakePathingLocation(pUnlinkedMarker), &retPath, BSPathing::TDPR_NONE, 0.0f,
                                                &playerLockData, BSPathing::DLD_DEFAULT);

                bool bFound = false;
                bool bSameWorld = false;
                int door = 0x7fffffff;
                for (int i = (int)retPath.PathA.GetSize() - 1; !bFound && i >= 0; --i)
                {
                    if (retPath.PathA[i].bValid && (unsigned int)i < retPath.DoorA.GetSize())
                    {
                        TESObjectREFRHandle doorHandle(retPath.DoorA[i].pDoor);
                        TESObjectREFRPtr sptrackingRef;
                        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(doorHandle, sptrackingRef);
                        TESWorldSpace* pWorld = spLinkedMarker->GetWorldspace();
                        while (sptrackingRef && !bSameWorld && pWorld)
                        {
                            for (TESWorldSpace* pDoorWorld = sptrackingRef->GetWorldspace(); NotSame(pDoorWorld, pWorld, bSameWorld); pDoorWorld = pDoorWorld->GetParentWorldSimple()) { }
                            pWorld = pWorld->GetParentWorldSimple();
                        }
                        if (bSameWorld)
                        {
                            door = i;
                            bFound = true;
                        }
                    }
                }

                if (bSameWorld)
                {
                    unsigned int markerArrayIndex = 0;
                    // Q14: restrict lets the table read move ahead of the functor stores
                    PipboyDataManager* __restrict pManager = BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
                    UnlinkWorkshopLocation unlink = { &retPath, &door, &linkedWorkshopLocs, &index, &arMarkerArray, &markerArrayIndex };
                    PipboyObjectTable::iterator it = pManager->ObjectTable.begin();
                    PipboyObjectTable::iterator last = pManager->ObjectTable.end();
                    for (int result = 1; it != last && result == 1; ++it)
                        result = unlink(it->key, it->value);
                }
                }
            }
        }

        if (linkedWorkshopLocs[index].first < arMarkerArray.GetArraySize() &&
            linkedWorkshopLocs[index].second < arMarkerArray.GetArraySize())
        {
            Value markerObj;
            Value linkedLocArray;
            arMarkerArray.GetElement(linkedWorkshopLocs[index].first, &markerObj);
            if (!markerObj.GetMember(str_workshopLinkedLocs, &linkedLocArray))
            {
                apMovie->CreateArray(&linkedLocArray);
                markerObj.SetMember(str_workshopLinkedLocs, linkedLocArray);
            }
            linkedLocArray.PushBack(Value(linkedWorkshopLocs[index].second));
        }
    }
}
}   // namespace ns_PipboyMapMenu_UpdateTravelLocationMarkers

// @f4 0x140b87140  game/interface/menus/PipboyMapMenu.cpp:730
namespace ns_PipboyMapMenu_UpdatePlayerMarker {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    explicit Value(double number) : pObjectInterface(nullptr), Type(VT_Number) { Data.Number = number; }
    ~Value() {
        if ((static_cast<unsigned char>(Type >> 6) & 1) != 0)
            pObjectInterface->ObjectRelease(this, Data.Object);
    }

    bool PushBack(const Value& value) { return pObjectInterface->PushBack(Data.Object, value); }
    bool SetMember(const char* name, const Value& value) {
        return pObjectInterface->SetMember(Data.Object, name, value, (Type & 0x8f) == VT_DisplayObject);
    }

private:
    class ObjectInterface {
    public:
        bool SetMember(void* object, const char* name, const Value& value, bool displayObject);
        bool PushBack(void* object, const Value& value);
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType : unsigned int { VT_Undefined, VT_Number = 5, VT_DisplayObject = 10 };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    union {
        void* Object;
        double Number;
    } Data;
    uint64_t DataAux;
};

class Movie {
public:
    void CreateObject(Value* value, const char* className = nullptr, const Value* args = nullptr, unsigned int count = 0);
};
}
}

extern "C" void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value,
                             const char* className, const Scaleform::GFx::Value* args, unsigned int count);

inline void Scaleform::GFx::Movie::CreateObject(Value* value, const char* className,
                                               const Value* args, unsigned int count) {
    Scaleform_GFx_Movie_CreateObject(this, value, className, args, count);
}

class BSFixedString {
public:
    const char* data() const { return pData; }
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    const char* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed);
}


template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T Value;
};

class PipboyMemberTable {
    struct Entry {
        BSFixedString Key;
        PipboyValue* Value;
        Entry* pNext;
    };

    const Entry* Find(const BSFixedString& key) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.data()), 0);
        const Entry* match = nullptr;
        if (pEntries) {
            const Entry* entry = &pEntries[crc & (Capacity - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pSentinel);
            }
        }
        return match;
    }

    unsigned char TableState[0xc];
    unsigned int Capacity;
    unsigned char AllocatorState[8];
    const Entry* pSentinel;
    unsigned char PoolState[8];
    Entry* pEntries;

public:
    template <class T>
    bool GetAt(const BSFixedString& key, const T*& value) const {
        if (const Entry* entry = Find(key)) {
            value = static_cast<const T*>(entry->Value);
            return true;
        }
        return false;
    }
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const {
        const PipboyPrimitiveValue<T>* value = nullptr;
        Members.GetAt(name, value);
        return value;
    }

private:
    PipboyMemberTable Members;
};

class MapMarker {
public:
    enum MARKER_SCOPE { kLocal, kWorld };
};

enum MARKER_TYPE { kPlayer = 0x56 };

class PipboyMapData {
public:
    const PipboyObject& GetPlayerMarker(MapMarker::MARKER_SCOPE scope) const;
};

extern "C" const PipboyObject& PipboyMapData_GetPlayerMarker(const PipboyMapData*, MapMarker::MARKER_SCOPE);

inline const PipboyObject& PipboyMapData::GetPlayerMarker(MapMarker::MARKER_SCOPE scope) const {
    return PipboyMapData_GetPlayerMarker(this, scope);
}

class PipboyDataManager {
    unsigned char DataGroups[0x7f0];

public:
    PipboyMapData MapData;
};

extern "C" const PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern "C" const BSFixedString PipboyMapData_MarkerRotationKeySC;
extern "C" const char str_empty[];

class PipboyMapMenu {
public:
    void UpdatePlayerMarker(Scaleform::GFx::Value& markers, Scaleform::GFx::Movie* movie,
                            MapMarker::MARKER_SCOPE scope);
    static void UpdateMarker(Scaleform::GFx::Value& marker, const PipboyObject& data,
                             const char* name, MARKER_TYPE type);
};

// src: PC_PDB_2019 0x140b87140
void PipboyMapMenu::UpdatePlayerMarker(Scaleform::GFx::Value& arMarkerArray, Scaleform::GFx::Movie* apMovie,
                                      MapMarker::MARKER_SCOPE aeScope) {
    const PipboyObject& marker = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->MapData.GetPlayerMarker(aeScope);
    Scaleform::GFx::Value sfPlayerMarker;
    apMovie->CreateObject(&sfPlayerMarker);
    UpdateMarker(sfPlayerMarker, marker, str_empty, kPlayer);
    sfPlayerMarker.SetMember("rotation", Scaleform::GFx::Value(marker.GetPrimitiveMember<float>(PipboyMapData_MarkerRotationKeySC)->Value));
    arMarkerArray.PushBack(sfPlayerMarker);
}
}   // namespace ns_PipboyMapMenu_UpdatePlayerMarker

// @f4 0x140b872d0  game/interface/menus/PipboyMapMenu.cpp:754
namespace ns_PipboyMapMenu_UpdateCustomMarker {
// Pip-Boy map: when the player has placed a custom map marker, adds it to the marker array shown by the map.

namespace Scaleform { namespace GFx {
class Movie;

// Scaleform GFx::Value as laid out in the game: object interface, type, payload, aux data.
class Value {
public:
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (symbol name)
        bool PushBack(void* data, const Value& value);
        // src: PC_PDB_2019 (symbol name)
        void ObjectRelease(Value* value, void* data);
    };

    enum {
        kType_Undefined = 0,
        kManagedBit = 0x40
    };

    Value() : objectInterface(0), type(kType_Undefined) {}
    ~Value()
    {
        if (IsManaged()) {
            objectInterface->ObjectRelease(this, value.data);
        }
    }

    bool IsManaged() const { return (type & kManagedBit) != 0; }
    bool PushBack(const Value& element) { return objectInterface->PushBack(value.data, element); }

    ObjectInterface* objectInterface;  // 00
    uint32_t type;                     // 08
    union ValueUnion {
        void* data;
        double number;
    } value;           // 10
    uint64_t dataAux;  // 18
};
} }

// Creates an ActionScript object in the movie.
void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* object, const char* className,
                   const Scaleform::GFx::Value* args, uint32_t argCount);

namespace BSCRC32 {
    // src: PC_PDB_2019 (symbol name)
    void GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed);
}

// src: modding community (class name)
class BSFixedString {
public:
    const char* data;
};

extern BSFixedString PipboyMapData_MarkerVisibleKeySC;


// src: RTTI (class name)
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T value;
};

// The member table of a Pip-Boy object, keyed by member name.
class PipboyMemberTable {  // src: reasoned name
public:
    // One slot of the table; next is null while the slot is free.
    struct Entry {
        BSFixedString key;
        PipboyValue* value;
        Entry* next;
    };

    Entry* GetEntry(uint32_t hash) const
    {
        return entries ? &entries[hash & (capacity - 1)] : 0;
    }

    Entry* Find(const BSFixedString& name) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(name.data), 0);
        Entry* found = 0;
        Entry* entry = GetEntry(hash);
        if (entry && entry->next) {
            do {
                if (entry->key.data == name.data) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return found;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

// src: RTTI (class name)
class PipboyObject : public PipboyValue {
public:
    PipboyValue* GetMember(const BSFixedString& name) const
    {
        PipboyValue* member = 0;
        PipboyMemberTable::Entry* entry = members.Find(name);
        if (entry) {
            member = entry->value;
        }
        return member;
    }

    PipboyMemberTable members;  // src: reasoned name
};

namespace MapMarker {
    enum MARKER_SCOPE {
        kScope_World,  // src: reasoned name
        kScope_Local   // src: reasoned name
    };
}

enum MARKER_TYPE {
    kMarkerType_PlayerSet = 0x55  // src: reasoned name
};

// Holds the Pip-Boy map's local and world marker objects.
struct PipboyMapData {  // src: reasoned name
    uint64_t unk00;
};

PipboyObject* PipboyMapData_GetCustomMarker(PipboyMapData* markers, MapMarker::MARKER_SCOPE scope);

struct Unknown {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    PipboyMapData mapMarkers;  // src: reasoned name
};

extern Unknown* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

// src: RTTI (class name)
class PipboyMapMenu {
public:
    void UpdateCustomMarker(Scaleform::GFx::Value& markers, Scaleform::GFx::Movie* movie,
                            MapMarker::MARKER_SCOPE scope);
    // src: PC_PDB_2019 (symbol name)
    static void UpdateMarker(Scaleform::GFx::Value& marker, const PipboyObject& object, const char* name,
                             MARKER_TYPE type);
};

// src: PC_PDB_2019 0x140b872d0
void PipboyMapMenu::UpdateCustomMarker(Scaleform::GFx::Value& arMarkerArray, Scaleform::GFx::Movie* apMovie,
                                       MapMarker::MARKER_SCOPE aeScope)
{
    PipboyObject* markerObject = PipboyMapData_GetCustomMarker(&BSTSingletonSDMBase_pinstanceS_PipboyDataManager->mapMarkers, aeScope);
    PipboyValue* isSet = markerObject->GetMember(PipboyMapData_MarkerVisibleKeySC);
    if (static_cast<PipboyPrimitiveValue<bool>*>(isSet)->value) {
        Scaleform::GFx::Value sfCustomMarker;
        Scaleform_GFx_Movie_CreateObject(apMovie, &sfCustomMarker, 0, 0, 0);
        UpdateMarker(sfCustomMarker, *markerObject, "$PlayerSetMarkerName", kMarkerType_PlayerSet);
        arMarkerArray.PushBack(sfCustomMarker);
    }
}
}   // namespace ns_PipboyMapMenu_UpdateCustomMarker

// @f4 0x140b87410  game/interface/menus/PipboyMapMenu.cpp:780
namespace ns_PipboyMapMenu_UpdatePowerArmorMarker {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    ~Value() {
        if ((static_cast<unsigned char>(Type >> 6) & 1) != 0)
            pObjectInterface->ObjectRelease(this, Data);
    }

    bool PushBack(const Value& value) { return pObjectInterface->PushBack(Data, value); }

private:
    class ObjectInterface {
    public:
        bool PushBack(void* object, const Value& value);
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType : unsigned int { VT_Undefined };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* Data;
    uint64_t DataAux;
};

class Movie {
public:
    void CreateObject(Value* value, const char* className = nullptr, const Value* args = nullptr, unsigned int count = 0);
};
}
}

extern "C" void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value,
                             const char* className, const Scaleform::GFx::Value* args, unsigned int count);

inline void Scaleform::GFx::Movie::CreateObject(Value* value, const char* className,
                                               const Value* args, unsigned int count) {
    Scaleform_GFx_Movie_CreateObject(this, value, className, args, count);
}

class BSFixedString {
public:
    const char* data() const { return pData; }
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    const char* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed);
}


template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T Value;
};

class PipboyMemberTable {
    struct Entry {
        BSFixedString Key;
        PipboyValue* Value;
        Entry* pNext;
    };

    const Entry* Find(const BSFixedString& key) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.data()), 0);
        const Entry* match = nullptr;
        if (pEntries) {
            const Entry* entry = &pEntries[crc & (Capacity - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pSentinel);
            }
        }
        return match;
    }

    unsigned char TableState[0xc];
    unsigned int Capacity;
    unsigned char AllocatorState[8];
    const Entry* pSentinel;
    unsigned char PoolState[8];
    Entry* pEntries;

public:
    template <class T>
    bool GetAt(const BSFixedString& key, const T*& value) const {
        if (const Entry* entry = Find(key)) {
            value = static_cast<const T*>(entry->Value);
            return true;
        }
        return false;
    }
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const {
        const PipboyPrimitiveValue<T>* value = nullptr;
        Members.GetAt(name, value);
        return value;
    }

private:
    PipboyMemberTable Members;
};

class MapMarker {
public:
    enum MARKER_SCOPE { kLocal, kWorld };
};

enum MARKER_TYPE { kPowerArmor = 0x57 };

class PipboyMapData {
public:
    const PipboyObject& GetPowerArmorMarker(MapMarker::MARKER_SCOPE scope) const;
};

class PipboyDataManager {
    unsigned char DataGroups[0x7f0];

public:
    PipboyMapData MapData;
};

extern "C" const PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern "C" const BSFixedString PipboyMapData_MarkerVisibleKeySC;

class PipboyMapMenu {
public:
    void UpdatePowerArmorMarker(Scaleform::GFx::Value& markers, Scaleform::GFx::Movie* movie,
                                MapMarker::MARKER_SCOPE scope);
    static void UpdateMarker(Scaleform::GFx::Value& marker, const PipboyObject& data,
                             const char* name, MARKER_TYPE type);
};

// src: PC_PDB_2019 0x140b87410
void PipboyMapMenu::UpdatePowerArmorMarker(Scaleform::GFx::Value& arMarkerArray, Scaleform::GFx::Movie* apMovie,
                                         MapMarker::MARKER_SCOPE aeScope) {
    const PipboyObject& marker = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->MapData.GetPowerArmorMarker(aeScope);
    if (marker.GetPrimitiveMember<bool>(PipboyMapData_MarkerVisibleKeySC)->Value) {
        Scaleform::GFx::Value sfPowerArmorMarker;
        apMovie->CreateObject(&sfPowerArmorMarker);
        UpdateMarker(sfPowerArmorMarker, marker, "$PowerArmorMarkerName", kPowerArmor);
        arMarkerArray.PushBack(sfPowerArmorMarker);
    }
}
}   // namespace ns_PipboyMapMenu_UpdatePowerArmorMarker

// @f4 0x140b87550  game/interface/menus/PipboyMapMenu.cpp:807
namespace ns_PipboyMapMenu_UpdateMarker {
// Writes one Pipboy map marker (index, name, type, position and, when
// present, height state) into a Scaleform object.

struct Value;
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

struct BSFixedStringCS
{
    const char* pData;
};

template <class T>
struct PrimitiveValue : MemberValue
{
    T value;                     // 18

    T GetValue() const { return value; }
};

struct MemberEntry
{
    const char*  key;
    MemberValue* value;
    MemberEntry* next;
};

struct PipboyObject
{
    uint8_t      pad00[0x24];
    uint32_t     capacity;       // 24
    uint64_t     unk28;
    MemberEntry* sentinel;       // 30
    uint64_t     unk38;
    MemberEntry* entries;        // 40

    MemberEntry* FindEntry(const char* key, uint32_t hash)
    {
        MemberEntry* result = 0;
        MemberEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return result;
    }

    MemberValue* Find(const BSFixedStringCS& name)
    {
        MemberValue* result = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, name.pData, 0);
        if (entries) {
            MemberEntry* entry = FindEntry(name.pData, hash);
            if (entry)
                result = entry->value;
        }
        return result;
    }
};

struct ObjectWithValue28
{
    uint8_t        pad00[0x18];
    PipboyObject** items;        // 18
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
const char* BSFixedStringCS_QString(const BSFixedStringCS* text);
extern BSFixedStringCS PipboyMapData_MarkerPositionXKeySC;
extern BSFixedStringCS PipboyMapData_MarkerPositionYKeySC;
extern BSFixedStringCS PipboyMapData_MarkerHeightStateKeySC;
extern "C" const char str_x[];
extern "C" const char str_y[];
uint32_t PipboyValue_GetId(PipboyObject* object);

struct TextBase_BSFixedStringCS_dtor : BSFixedStringCS
{
    ~TextBase_BSFixedStringCS_dtor();
};

struct TextCopy_BSFixedStringCS_ctor_2 : TextBase_BSFixedStringCS_dtor
{
    TextCopy_BSFixedStringCS_ctor_2(const TextCopy_BSFixedStringCS_ctor_2& source);
};

struct TextRef_BSFixedStringCS_ctor_3 : TextBase_BSFixedStringCS_dtor
{
    TextRef_BSFixedStringCS_ctor_3(const BSFixedStringCS& source);
    const char* c_str() const { return BSFixedStringCS_QString(this); }
};
void Scaleform_GFx_Movie_CreateObject(void* movie, Value* out, const char* className, const Value* args, uint32_t argCount);
void Scaleform_GFx_Movie_CreateArray(void* movie, Value* out);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const Value* val, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, Value* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(void* objInterface, void* data, const Value* val);
ObjectWithValue28* PipboyObject_GetMember_PipboyArray_PipboyLogMenu(PipboyObject* object, BSFixedStringCS* name);
uint32_t ReadValue28(const ObjectWithValue28* object);

struct Value
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t dataAux;            // 18

    Value() : pObjectInterface(0), type(0) {}
    Value(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    Value(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    Value(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }
    Value(double v) : pObjectInterface(0), type(5) { value.nValue = v; }
    Value(const char* s) : pObjectInterface(0), type(6) { value.pString = s; }

    ~Value()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, value.pData, &val);
    }
};

struct EntryContext
{
    void**    movie;             // 00
    Value* list;              // 08
};

inline MemberEntry* FindEntry(PipboyObject* object, const char* key, uint32_t hash)
{
    MemberEntry* entry = &object->entries[hash & (object->capacity - 1)];
    if (entry && entry->next) {
        while (entry->key != key) {
            entry = entry->next;
            if (!entry || entry == object->sentinel) {
                entry = 0;
                break;
            }
        }
    } else {
        entry = 0;
    }
    return entry;
}

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const BSFixedStringCS& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

void PipboyMapMenu_UpdateMarker(Value* arSfMarker, PipboyObject* arMarkerData, const char* strName, uint32_t aeType)
{
    arSfMarker->SetMember("arrayIndex", PipboyValue_GetId(arMarkerData));
    arSfMarker->SetMember("name", strName);
    arSfMarker->SetMember("type", aeType);
    arSfMarker->SetMember(str_x, (double)FindMember<float>(arMarkerData, PipboyMapData_MarkerPositionXKeySC)->value);
    arSfMarker->SetMember(str_y, (double)FindMember<float>(arMarkerData, PipboyMapData_MarkerPositionYKeySC)->value);
    PrimitiveValue<uint8_t>* height = FindMember<uint8_t>(arMarkerData, PipboyMapData_MarkerHeightStateKeySC);
    if (height)
        arSfMarker->SetMember("heightState", (uint32_t)height->value);
}
}   // namespace ns_PipboyMapMenu_UpdateMarker

// @f4 0x140b88120  game/interface/menus/PipboyMapMenu.cpp:937
namespace ns_PipboyMapMenu_SetPlayerMarker {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* object, const char* name, Value* result, bool displayObject) const;
        void ObjectRelease(Value* value, void* object);
    };

    Value() : objectInterface(0), type(kUndefined) {}
    ~Value() {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, value.object);
        }
    }

    bool GetMember(const char* name, Value* result) const {
        return objectInterface->GetMember(value.object, name, result, (type & kTypeMask) == kDisplayObject);
    }

    bool IsInt() const { return (type & kTypeMask) == kInt; }
    int GetInt() const { return value.integer; }

    bool IsManagedValue() const { return ((type >> kManagedBit) & 1) != 0; }

private:
    enum Type {
        kUndefined = 0,
        kInt = 4,
        kDisplayObject = 10,
        kManagedBit = 6,
        kTypeMask = 0x8f
    };

    ObjectInterface* objectInterface;
    uint32_t type;
    union {
        void* object;
        int integer;
    } value;
    uintptr_t auxiliaryData;
};
}
}



class TESWorldSpace : public TESForm {
public:
    void AdjustMapMarkerCoord(NiPoint3& position, bool toWorld);

    unsigned char worldData[0x68];
    uint8_t worldFlags;
};

class TESObjectREFR : public TESForm {
public:
    TESWorldSpace* GetWorldspace();

    unsigned char referenceData[0x98];
    TESObjectCELL* parentCell;
};

class PlayerCharacter : public TESObjectREFR {
public:
    void SetPlayerMapMarker(const NiPoint3& position, TESForm* area);
};

class WorldCameraMode {
public:
    static TESWorldSpace* DetermineMapWorld();
};

class PipboySubMenu {
public:
    virtual ~PipboySubMenu();

protected:
    Scaleform::GFx::Value* root;
    Scaleform::GFx::Value* menuPage;
};

class PipboyMapMenu : public PipboySubMenu {
public:
    void SetPlayerMarker(float x, float y);
};

extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x140b88120
void PipboyMapMenu::SetPlayerMarker(float afMapX, float afMapY) {
    bool localMap = false;
    Scaleform::GFx::Value currTab;
    root->GetMember("CurrentTab", &currTab);
    if (currTab.IsInt()) {
        localMap = currTab.GetInt() == 1;
    }
    TESForm* area;
    if (localMap) {
        if (pPlayer_2->GetWorldspace()) {
            area = pPlayer_2->GetWorldspace();
        } else {
            area = pPlayer_2->parentCell;
        }
    } else {
        area = WorldCameraMode::DetermineMapWorld();
    }
    if (area) {
        NiPoint3 markerMapCoord(afMapX, afMapY, 0.0f);
        if (!localMap && (static_cast<TESWorldSpace*>(area)->worldFlags & 0x40) == 0) {
            static_cast<TESWorldSpace*>(area)->AdjustMapMarkerCoord(markerMapCoord, true);
        }
        pPlayer_2->SetPlayerMapMarker(markerMapCoord, area);
    }
}
}   // namespace ns_PipboyMapMenu_SetPlayerMarker

// @f4 0x140b88260  game/interface/menus/PipboyMapMenu.cpp:978
namespace ns_PipboyMapMenu_OnLeftStickInput {
extern __declspec(thread) unsigned etMemContextS;
extern float appTimer_fRealTimeDelta;
extern const float fMapMoveSpeedMult_G_uValue_str;

class MemoryContextScope {
public:
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

private:
    unsigned previous;
};

namespace Scaleform {
namespace GFx {
class Value {
public:
    Value(double number) : objectInterface(nullptr), type(VT_Number) { data.number = number; }
    ~Value() {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = VT_Undefined;
    }

    bool IsDisplayObject() const { return (type & VTF_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* method, Value* result, const Value* args, uint64_t count) const {
        return objectInterface->Invoke(data.object, result, method, args, count, IsDisplayObject());
    }

private:
    class ObjectInterface {
    public:
        bool Invoke(void*, Value*, const char*, const Value*, uint64_t, bool);
        void ObjectRelease(Value*, void*);
    };
    enum ValueType { VT_Undefined = 0, VT_Number = 5, VT_DisplayObject = 10, VTF_Managed = 0x40, VTF_TypeMask = 0x8f };
    bool IsManagedValue() const { return (type & VTF_Managed) != 0; }

    ObjectInterface* objectInterface;
    ValueType type;
    union {
        double number;
        void* object;
    } data;
    uint64_t auxiliary;
};
}
}

class PipboyMapMenu {
public:
    void OnLeftStickInput(float x, float y);

private:
    char menuData[0x30];
    Scaleform::GFx::Value mapPage;
};

// src: PC_PDB_2019 0x140b88260
void PipboyMapMenu::OnLeftStickInput(float afXDelta, float afYDelta) {
    MemoryContextScope context(0x44);
    if (mapPage.IsDisplayObject()) {
        const float stickSpeed = fMapMoveSpeedMult_G_uValue_str;
        const float panX = stickSpeed * afXDelta * appTimer_fRealTimeDelta;
        const float panY = stickSpeed * afYDelta * appTimer_fRealTimeDelta;
        Scaleform::GFx::Value params[2] = { panX, panY };
        mapPage.Invoke("OnLeftStickInput", nullptr, params, 2);
    }
}
}   // namespace ns_PipboyMapMenu_OnLeftStickInput

// @f4 0x140b883b0  game/interface/menus/PipboyMapMenu.cpp:989
namespace ns_PipboyMapMenu_OnRightStickInput {
extern const char str_OnRightStickInput[];
extern __declspec(thread) uint32_t etMemContextS;

class ScrapHeapContextScope
{
public:
    ScrapHeapContextScope(uint32_t context) : uiPrevious(etMemContextS) { etMemContextS = context; }
    ~ScrapHeapContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace Scaleform {
namespace GFx {

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Boolean = 0x02,
        VT_Number = 0x05,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* pthis, const char* name, const Value* args, size_t nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    union ValueUnion
    {
        double NValue;
        void* pData;
    };

    ObjectInterface* pObjectInterface;  // +0x00
    ValueType Type;                     // +0x08
    ValueUnion mValue;                  // +0x10
    size_t DataAux;                     // +0x18
};

}  // namespace GFx
}  // namespace Scaleform

class PipboyMapMenu
{
public:
    void OnRightStickInput(float a2, float a3);

    char pad00[0x30 - 0x00];
    Scaleform::GFx::Value::ObjectInterface* pInterface;  // 30
    volatile uint32_t uiState;                           // 38
    Scaleform::GFx::Value* pValue;                       // 40
};

// src: PC_PDB_2019 0x140b883b0
void PipboyMapMenu::OnRightStickInput(float afXDelta, float afYDelta)
{
    ScrapHeapContextScope scope(0x44);
    if ((uiState & 0x8f) == 0x0a)
    {
        Scaleform::GFx::Value params[2] = { Scaleform::GFx::Value(afXDelta), Scaleform::GFx::Value(afYDelta) };
        pInterface->Invoke(pValue, 0, str_OnRightStickInput, params, 2, (uiState & 0x8f) == 0x0a);
    }
}
}   // namespace ns_PipboyMapMenu_OnRightStickInput

// @f4 0x140b88e30  game/interface/menus/PipboyMapMenu.cpp:265
namespace ns_nsPipboy_LocalMap_CreateRenderer {
class LocalMapRenderer;
namespace nsPipboy_LocalMap {
    LocalMapRenderer* InitRenderer(bool a_arg);
    void CreateRenderer();
}
namespace LocalMapCameraUpdate { struct Event {}; }

template <class T>
class BSTEventSource {
public:
    void Notify(const T& a_event);
};

class LocalBSTEventSource : public BSTEventSource<LocalMapCameraUpdate::Event> {};
LocalBSTEventSource* GetEventSource();

extern BSSpinLock nsPipboy_LocalMap_RendererLock;
extern LocalMapRenderer* nsPipboy_LocalMap_pMapRenderer;

// Creates the local map renderer once, under its lock, and tells the camera-update listeners.
// src: PC_PDB_2019 0x140b88e30
void nsPipboy_LocalMap::CreateRenderer()
{
    BSAutoLock<BSSpinLock> guard(nsPipboy_LocalMap_RendererLock);
    if (!nsPipboy_LocalMap_pMapRenderer) {
        nsPipboy_LocalMap_pMapRenderer = nsPipboy_LocalMap::InitRenderer(false);
        GetEventSource()->Notify(LocalMapCameraUpdate::Event());
    }
}
}   // namespace ns_nsPipboy_LocalMap_CreateRenderer

// @f4 0x140b89530  game/interface/menus/PipboyMapMenu.cpp:492
namespace ns_PipboyMapMenu_lambda_ccbe45fa_operator_call {
// Fills a Scaleform object for one shown Pipboy map marker (name, type, state
// flags, workshop numbers), fixes up marker indices and appends it to an array.

struct Value;
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

struct BSFixedStringCS
{
    const char* pData;
};

template <class T>
struct PrimitiveValue : MemberValue
{
    T value;                     // 18

    T GetValue() const { return value; }
};

struct MemberEntry
{
    const char*  key;
    MemberValue* value;
    MemberEntry* next;
};

struct PipboyObject
{
    uint8_t      pad00[0x24];
    uint32_t     capacity;       // 24
    uint64_t     unk28;
    MemberEntry* sentinel;       // 30
    uint64_t     unk38;
    MemberEntry* entries;        // 40

    MemberEntry* FindEntry(const char* key, uint32_t hash)
    {
        MemberEntry* result = 0;
        MemberEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return result;
    }

    MemberValue* Find(const BSFixedStringCS& name)
    {
        MemberValue* result = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, name.pData, 0);
        if (entries) {
            MemberEntry* entry = FindEntry(name.pData, hash);
            if (entry)
                result = entry->value;
        }
        return result;
    }
};

struct ObjectWithValue28
{
    uint8_t        pad00[0x18];
    PipboyObject** items;        // 18
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
const char* BSFixedStringCS_QString(const BSFixedStringCS* text);
uint32_t BSFixedStringCS_QLength(const BSFixedStringCS* text);

struct TextBase_BSFixedStringCS_dtor : BSFixedStringCS
{
    ~TextBase_BSFixedStringCS_dtor();
};

struct TextCopy_BSFixedStringCS_ctor_2 : TextBase_BSFixedStringCS_dtor
{
    TextCopy_BSFixedStringCS_ctor_2(const TextCopy_BSFixedStringCS_ctor_2& source);
};

struct TextRef_BSFixedStringCS_ctor_3 : TextBase_BSFixedStringCS_dtor
{
    TextRef_BSFixedStringCS_ctor_3(const BSFixedStringCS& source);
    const char* c_str() const { return BSFixedStringCS_QString(this); }
};
void Scaleform_GFx_Movie_CreateObject(void* movie, Value* out, const char* className, const Value* args, uint32_t argCount);
void Scaleform_GFx_Movie_CreateArray(void* movie, Value* out);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const Value* val, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, Value* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(void* objInterface, void* data, const Value* val);
ObjectWithValue28* PipboyObject_GetMember_PipboyArray_PipboyLogMenu(PipboyObject* object, BSFixedStringCS* name);
uint32_t ReadValue28(const ObjectWithValue28* object);

struct Value
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       mValue;
    } value;
    uint64_t dataAux;            // 18

    Value() : pObjectInterface(0), type(0) {}
    Value(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    Value(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    Value(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }
    Value(double v) : pObjectInterface(0), type(5) { value.nValue = v; }
    Value(const char* s) : pObjectInterface(0), type(6) { value.pString = s; }

    ~Value()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.mValue);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, value.mValue, name, &val, IsDisplayObject());
    }

    bool PushBack(const Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, value.mValue, &val);
    }
};

uint32_t Scaleform_GFx_Value_ObjectInterface_GetArraySize(void* objInterface, void* data);

inline uint32_t ArraySize(Value* list)
{
    return Scaleform_GFx_Value_ObjectInterface_GetArraySize(list->pObjectInterface, list->value.mValue);
}

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const BSFixedStringCS& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct IndexPair
{
    uint32_t first;
    uint32_t second;
};

struct IndexPairArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        IndexPair* ptr;
        iterator(IndexPair* p) : ptr(p) {}
        IndexPair* operator->() const { return ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<IndexPair*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<IndexPair*>(data) + size); }
};

struct MarkerContext
{
    void**          movie;       // 00
    Value*       entry;       // 08
    IndexPairArray* pairs;       // 10
    Value*       list;        // 18
};

PrimitiveValue<TextCopy_BSFixedStringCS_ctor_2>* PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyLogMenu(PipboyObject* object, BSFixedStringCS* name);
PrimitiveValue<uint32_t>* PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu_2(PipboyObject* object, BSFixedStringCS* name);
PrimitiveValue<bool>* PipboyObject_GetPrimitiveMember_bool_ToggleRadioStationCommand(PipboyObject* object, BSFixedStringCS* name);
PrimitiveValue<float>* PipboyObject_GetPrimitiveMember_float_ToggleRadioStationCommand(PipboyObject* object, BSFixedStringCS* name);
void PipboyMapMenu_UpdateMarker(Value* target, PipboyObject* object, const char* name, uint32_t type);

extern BSFixedStringCS PipboyMapData_MarkerVisibleKeySC;
extern BSFixedStringCS PipboyMapData_MarkerNameKeySC;
extern BSFixedStringCS PipboyMapData_MarkerIconTypeKeySC;
extern BSFixedStringCS PipboyMapData_LocationDiscoveredFlagKeySC;
extern BSFixedStringCS PipboyMapData_DungeonClearedStatusSC;
extern BSFixedStringCS PipboyMapData_WorkshopOwnedSC;
extern BSFixedStringCS PipboyMapData_WorkshopPopulationSC;
extern BSFixedStringCS PipboyMapData_WorkshopHappinessPctSC;
extern BSFixedStringCS PipboyMapData_LocationFormIdKeySC;

int PipboyMapMenu_lambda_ccbe45fa_operator_call(MarkerContext* ctx, void* key, PipboyObject* object)
{
    if (FindMember<bool>(object, PipboyMapData_MarkerVisibleKeySC)->value) {
        Scaleform_GFx_Movie_CreateObject(*ctx->movie, ctx->entry, 0, 0, 0);
        {
            TextCopy_BSFixedStringCS_ctor_2 name = PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyLogMenu(object, &PipboyMapData_MarkerNameKeySC)->GetValue();
            uint32_t type = PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu_2(object, &PipboyMapData_MarkerIconTypeKeySC)->value;
            PipboyMapMenu_UpdateMarker(ctx->entry, object, TextRef_BSFixedStringCS_ctor_3(name).c_str(), type);
        }
        ctx->entry->SetMember("undiscovered", !PipboyObject_GetPrimitiveMember_bool_ToggleRadioStationCommand(object, &PipboyMapData_LocationDiscoveredFlagKeySC)->GetValue());
        PrimitiveValue<bool>* cleared = PipboyObject_GetPrimitiveMember_bool_ToggleRadioStationCommand(object, &PipboyMapData_DungeonClearedStatusSC);
        if (cleared)
            ctx->entry->SetMember("dungeonCleared", cleared->value);
        PrimitiveValue<bool>* owned = PipboyObject_GetPrimitiveMember_bool_ToggleRadioStationCommand(object, &PipboyMapData_WorkshopOwnedSC);
        if (owned)
            ctx->entry->SetMember("workshopOwned", owned->value);
        PrimitiveValue<uint32_t>* population = PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu_2(object, &PipboyMapData_WorkshopPopulationSC);
        if (population)
            ctx->entry->SetMember("workshopPopulation", population->value);
        PrimitiveValue<float>* happy = PipboyObject_GetPrimitiveMember_float_ToggleRadioStationCommand(object, &PipboyMapData_WorkshopHappinessPctSC);
        if (happy)
            ctx->entry->SetMember("workshopHappyPct", (double)happy->value);
        if (PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu_2(object, &PipboyMapData_LocationFormIdKeySC)) {
            uint32_t id = PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu_2(object, &PipboyMapData_LocationFormIdKeySC)->value;
            if (id != 0xffffffff) {
                IndexPairArray& pairs = *ctx->pairs;
                for (IndexPairArray::iterator it = pairs.begin(), end = pairs.end(); it != end; ++it) {
                    if (it->first == id)
                        it->first = ArraySize(ctx->list);
                    if (it->second == id)
                        it->second = ArraySize(ctx->list);
                }
            }
        }
        ctx->list->PushBack(*ctx->entry);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyMapMenu_lambda_ccbe45fa_operator_call

// @f4 0x140b89950  game/interface/menus/PipboyMapMenu.cpp:613
namespace ns_PipboyMapMenu_lambda_f1f1bb7a_operator_call {

// src: RTTI and the reference's handle-counted base
class BGSLocation;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BGSLocation* GetCurrentLocation() const;  // src: PC_PDB_2019 0x14040eff0
};

// src: the handle resolver's output
struct SmartPtr {
    SmartPtr() : pointer(nullptr) {}

    TESObjectREFR* pointer;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& result);

// src: the location's map marker handle
struct ObjectRefHandle {
    uint32_t value;

    bool GetSmartPointer(SmartPtr& result) const
    {
        return ResolveHandle(&value, result);
    }
};

static inline TESObjectREFR* ResolveMarkerReference(ObjectRefHandle handle)
{
    SmartPtr resolved;
    handle.GetSmartPointer(resolved);
    return resolved.pointer;
}

class BGSLocation : public TESForm {
public:
    uint64_t unknown20;
    uint64_t strFullName_StringData_pData;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t pKeywordsA;
    uint64_t unknown48;
    uint64_t pParentLoc;
    uint64_t pUnreportedCrimeFaction;
    uint64_t pMusicType;
    uint64_t pZone;
    ObjectRefHandle worldLocationMarker;
};

// src: ownership of one resolved marker reference
class MarkerReference {
public:
    explicit MarkerReference(TESObjectREFR* reference) : pointer(reference) {}
    ~MarkerReference()
    {
        if (pointer)
            pointer->DecRefCount();
    }

    TESObjectREFR* const pointer;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

namespace BSCRC32 {
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed) throw();  // Q14: The hash call has no unwind path.
}

namespace Scaleform { namespace GFx {
    // src: the array-size call and its object data
    class Value {
    public:
        class ObjectInterface {
        public:
            unsigned int GetArraySize(void* data) const throw();  // Q14: The size query has no unwind path.
        };

        unsigned int GetArraySize() const throw() { return objectInterface->GetArraySize(objectData); }

        ObjectInterface* objectInterface;
        uint32_t type;
        void* objectData;
    };
}}


// src: PipboyObject::GetPrimitiveMember and its typed payload
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T value;
};

extern const BSFixedString PipboyMapData_LocationMarkerFormIdKeySC;
extern const BSFixedString PipboyMapData_MarkerVisibleKeySC;

// src: the marker's property table and chained buckets
class PipboyObject : public PipboyValue {
public:
    struct Entry {
        BSFixedString name;
        PipboyValue* property;
        const Entry* next;
    };

    const Entry* FindEntry(uint32_t crc, const BSFixedString& name) const throw()
    {
        if (!entries)
            return nullptr;
        const Entry* entry = &entries[crc & (capacity - 1)];
        const Entry* match = nullptr;
        if (entry && entry->next) {
            do {
                if (entry->name.pData == name.pData) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return match;
    }

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const throw()
    {
        const PipboyValue* property = nullptr;
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(name.pData), 0);
        if (const Entry* entry = FindEntry(crc, name))
            property = entry->property;
        return static_cast<const PipboyPrimitiveValue<T>*>(property);
    }

    uint64_t unknown18;
    uint32_t unknown20;
    uint32_t capacity;
    uint64_t unknown28;
    const Entry* sentinel;
    uint64_t unknown38;
    const Entry* entries;
};

// src: the captured map references and marker indices
struct MarkerReferences {
    struct Entry {
        TESObjectREFR* reference;
        uint64_t unknown08;
        uint64_t unknown10;
    };
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    Entry* entries;
};

struct MarkerIndices {
    uint32_t first;
    uint32_t second;
};

namespace BSContainer {
    // src: Pip-Boy array visitor symbols and the continuation convention
    enum ForEachResult { kStop, kContinue };
}

struct lambda_f1f1bb7acb73fefcb8df7877b23d295a {
    BSContainer::ForEachResult operator()(uint32_t, const PipboyObject* apTravelLocationMarker) const;

    const MarkerReferences& references;
    const uint32_t& referenceIndex;
    MarkerIndices*& markerIndices;
    const uint32_t& locationIndex;
    const Scaleform::GFx::Value& markerArray;
    uint32_t& markerIndex;
};

// src: PC_PDB_2019 0x140b89950
BSContainer::ForEachResult lambda_f1f1bb7acb73fefcb8df7877b23d295a::operator()(uint32_t, const PipboyObject* apTravelLocationMarker) const
{
    const auto* formProperty = apTravelLocationMarker->GetPrimitiveMember<uint32_t>(PipboyMapData_LocationMarkerFormIdKeySC);
    TESForm* markerForm = TESForm_GetFormByNumericID(formProperty->value);
    BGSLocation* location = references.entries[referenceIndex].reference->GetCurrentLocation();
    const MarkerReference spmarkerRef(ResolveMarkerReference(location->worldLocationMarker));
    if (spmarkerRef.pointer == markerForm) {
        const MarkerIndices& indices = markerIndices[locationIndex];
        uint32_t arraySize = markerArray.GetArraySize();
        if (indices.first >= arraySize)
            markerIndices[locationIndex].first = markerIndex;
        else
            markerIndices[locationIndex].second = markerIndex;
    }

    const auto* countProperty = apTravelLocationMarker->GetPrimitiveMember<bool>(PipboyMapData_MarkerVisibleKeySC);
    if (countProperty->value)
        ++markerIndex;

    const MarkerIndices& firstIndices = markerIndices[locationIndex];
    const uint32_t firstSize = markerArray.GetArraySize();
    if (firstIndices.first < firstSize) {
        const MarkerIndices& secondIndices = markerIndices[locationIndex];
        const uint32_t secondSize = markerArray.GetArraySize();
        if (secondIndices.second < secondSize)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_PipboyMapMenu_lambda_f1f1bb7a_operator_call

// @f4 0x140b89b70  game/interface/menus/PipboyMapMenu.cpp:662
namespace ns_PipboyMapMenu_lambda_8c8900bb_operator_call {
// src: PC_PDB_2019 0x140b89b70

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& arOther);
    ~BSFixedStringCS();
    void* pData;
};

class BGSLocalizedString : public BSFixedStringCS
{
public:
    BGSLocalizedString(const BSFixedStringCS& arString) : BSFixedStringCS(arString) {}
    const char* QString() const;
};

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                bool PushBack(void* apData, const Value& arValue);
            };

            bool PushBack(const Value& arValue)
            {
                return pObjectInterface->PushBack(pData, arValue);
            }

            ObjectInterface* pObjectInterface;
            unsigned int uiType;
            void* pData;
        };

        class Movie;
    }
}

void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* apValue, const char* apClassName,
    const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);

class PipboyValue
{
public:
    virtual ~PipboyValue();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    char pad08[0x10];
    T Value;   // +0x18
    T GetValue() const { return Value; }
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = 0;
        GetMember(arName, pValue);
        return static_cast<const PipboyPrimitiveValue<T>*>(pValue);
    }

    char pad08[0x18 - 0x08];
    PipboyMemberMap Members;   // +0x18
};

template <>
const PipboyPrimitiveValue<BGSLocalizedString>* PipboyObject::GetPrimitiveMember<BGSLocalizedString>(const BSFixedString& arName) const;

enum MARKER_TYPE { MT_DOOR = 0x51 };

class PipboyMapMenu
{
public:
    static void UpdateMarker(Scaleform::GFx::Value& arMarker, const PipboyObject& arObject, const char* apName, MARKER_TYPE aeType);
};

extern "C" BSFixedString PipboyMapData_MarkerVisibleKeySC;   // visibility member name
extern "C" BSFixedString PipboyMapData_MarkerNameKeySC;   // name member name

struct DoorMarkerClosure
{
    Scaleform::GFx::Movie*& rpMovie;
    Scaleform::GFx::Value& rMarker;
    Scaleform::GFx::Value& rMarkerArray;
};

int PipboyMapMenu_lambda_8c8900bb_operator_call(const DoorMarkerClosure& arClosure, const PipboyObject* apDoorMarker)
{
    if (apDoorMarker->GetPrimitiveMember<bool>(PipboyMapData_MarkerVisibleKeySC)->Value) {
        Scaleform_GFx_Movie_CreateObject(arClosure.rpMovie, &arClosure.rMarker, 0, 0, 0);
        {
            BSFixedStringCS kName(apDoorMarker->GetPrimitiveMember<BGSLocalizedString>(PipboyMapData_MarkerNameKeySC)->Value);
            PipboyMapMenu::UpdateMarker(arClosure.rMarker, *apDoorMarker, BGSLocalizedString(kName).QString(), MT_DOOR);
        }
        arClosure.rMarkerArray.PushBack(arClosure.rMarker);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyMapMenu_lambda_8c8900bb_operator_call

// @f4 0x142a87720  game/interface/menus/PipboyMapMenu.cpp:72
namespace ns_init_uiLocalMapRenderDelay {
// src: PC_PDB_2019 0x142a87720: uiLocalMapRenderDelay. One definition, two functions: its dynamic initializer 0x142a87720 and its atexit
// destructor 0x142bcecc0.
SettingT<INISettingCollection> uiLocalMapRenderDelay("uiLocalMapRenderDelay:MapMenu", 4u);
}   // namespace ns_init_uiLocalMapRenderDelay

// @f4 0x142bcea30
// src: PC_PDB_2019 0x142a87260: fLocalCompanionMapLoadedAreaRadius. One definition, two functions: its dynamic initializer 0x142a87260 and its atexit
// destructor 0x142bcea30.
SettingT<INISettingCollection> fLocalCompanionMapLoadedAreaRadius("fLocalCompanionMapLoadedAreaRadius:MapMenu", 4096.0f);

// @f4 0x142bcea70
// src: PC_PDB_2019 0x142a872d0: fLocalCompanionMapLoadedAreaRadius_Interior. One definition, two functions: its dynamic initializer 0x142a872d0 and its atexit
// destructor 0x142bcea70.
SettingT<INISettingCollection> fLocalCompanionMapLoadedAreaRadius_Interior("fLocalCompanionMapLoadedAreaRadius_Interior:MapMenu", 4096.0f);

// @f4 0x142bceab0
// src: PC_PDB_2019 0x142a87340: fLocalCompanionMapMinFrustumWidth_G. One definition, two functions: its dynamic initializer 0x142a87340 and its atexit
// destructor 0x142bceab0.
SettingT<INISettingCollection> fLocalCompanionMapMinFrustumWidth_G("fLocalCompanionMapMinFrustumWidth:MapMenu", 4096.0f);

// @f4 0x142bceaf0
// src: PC_PDB_2019 0x142a873b0: fLocalCompanionMapMinFrustumWidth_Interior_G. One definition, two functions: its dynamic initializer 0x142a873b0 and its atexit
// destructor 0x142bceaf0.
SettingT<INISettingCollection> fLocalCompanionMapMinFrustumWidth_Interior_G("fLocalCompanionMapMinFrustumWidth_Interior:MapMenu", 4096.0f);

// @f4 0x142bceb30
// src: PC_PDB_2019 0x142a87420: fLocalCompanionMapRatio. One definition, two functions: its dynamic initializer 0x142a87420 and its atexit
// destructor 0x142bceb30.
SettingT<INISettingCollection> fLocalCompanionMapRatio("fLocalCompanionMapRatio:MapMenu", 0.63f);

// @f4 0x142bceb70
// src: PC_PDB_2019 0x142a87490: fLocalMapLoadedAreaRadius. One definition, two functions: its dynamic initializer 0x142a87490 and its atexit
// destructor 0x142bceb70.
SettingT<INISettingCollection> fLocalMapLoadedAreaRadius("fLocalMapLoadedAreaRadius:MapMenu", 4096.0f);

// @f4 0x142bcebb0
// src: PC_PDB_2019 0x142a87500: fLocalMapLoadedAreaRadius_Interior. One definition, two functions: its dynamic initializer 0x142a87500 and its atexit
// destructor 0x142bcebb0.
SettingT<INISettingCollection> fLocalMapLoadedAreaRadius_Interior("fLocalMapLoadedAreaRadius_Interior:MapMenu", 4096.0f);

// @f4 0x142bcebf0
namespace ns_atexit_fLocalMapMinFrustumWidth_G {
// src: PC_PDB_2019 0x142a87570: fLocalMapMinFrustumWidth_G. One definition, two functions: its dynamic initializer 0x142a87570 and its atexit
// destructor 0x142bcebf0.
SettingT<INISettingCollection> fLocalMapMinFrustumWidth_G("fLocalMapMinFrustumWidth:MapMenu", 4096.0f);
}   // namespace ns_atexit_fLocalMapMinFrustumWidth_G

// @f4 0x142bcec30
// src: PC_PDB_2019 0x142a875e0: fLocalMapMinFrustumWidth_Interior_G. One definition, two functions: its dynamic initializer 0x142a875e0 and its atexit
// destructor 0x142bcec30.
SettingT<INISettingCollection> fLocalMapMinFrustumWidth_Interior_G("fLocalMapMinFrustumWidth_Interior:MapMenu", 4096.0f);

// @f4 0x142bcec70
// src: PC_PDB_2019 0x142a87650: fMapMoveSpeedMult_G. One definition, two functions: its dynamic initializer 0x142a87650 and its atexit
// destructor 0x142bcec70.
SettingT<INISettingCollection> fMapMoveSpeedMult_G("fMapMoveSpeedMult_G:MapMenu", 65.0f);

// @f4 0x142bcecc0
// src: PC_PDB_2019 0x142a87720: uiLocalMapRenderDelay. One definition, two functions: its dynamic initializer 0x142a87720 and its atexit
// destructor 0x142bcecc0.
SettingT<INISettingCollection> uiLocalMapRenderDelay("uiLocalMapRenderDelay:MapMenu", 4u);
