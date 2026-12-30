#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSUntypedPointerHandle_21_5.h"

// src: PC_PDB_2019 0x140084700  ExtraDataList::InitItem (Shared/ExtraData/ExtraDataList.cpp)
// Turns the form IDs that the list's extra data read from the file into pointers and handles, and removes the
// extra data whose forms do not exist.

extern "C" __declspec(thread) unsigned DAT_146a8c9c0;
extern "C" unsigned DAT_1438cce04;   // the null handle
extern "C" void FUN_1401549f0(unsigned&, TESFile*);        // TESForm::AddCompileIndex
extern "C" TESForm* FUN_140152c90(unsigned);               // TESForm::GetFormByNumericID
extern "C" TESFile* FUN_140153690(TESForm*, int);          // TESForm::GetFile
extern "C" void FUN_1401547a0(TESForm*, unsigned short, bool);   // TESForm::SetInGameFormFlags

// src: PDB 1.10.155 (names)
class HandleManager;
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aHandle) { this->iBits = aHandle.iBits; }
    bool IsBitwiseNull() const { return this->iBits == 0; }
    void SetBitwiseNull() { this->iBits = 0; }
    unsigned QIndex() const { return this->iBits & ((1 << 21) - 1); }
    unsigned QAge() const { return this->iBits & (((1 << 5) - 1) << 21); }
};
typedef BSPointerHandle<TESObjectREFR> RefHandle;

// src: PDB 1.10.155 (member, constructor, destructor, operator=)
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    explicit NiPointer(T* pObject) : m_pObject(pObject) { if (m_pObject) m_pObject->BSHandleRefObject::IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->BSHandleRefObject::DecRefCount(); }
    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->BSHandleRefObject::IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->BSHandleRefObject::DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};
struct HandleEntry
{
    bool IsValid(unsigned auiAge) const { return IsInUse() && QAge() == auiAge; }
    unsigned IsInUse() const { return iHandleEntryBits & 0x4000000; }
    unsigned QAge() const { return iHandleEntryBits & 0x3E00000; }
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];   // the handle table

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static RefHandle CreateHandle(T* apObject);
    // The object a handle names, counted, or none when its entry is free or of another age or object.
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull()) {
            const unsigned uiIndex = aHandle.QIndex();
            const unsigned uiAge = aHandle.QAge();
            const HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->m_uiRefCount >> 11 != uiIndex) {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = nullptr;
            }
        } else {
            spSmartPointerOut = nullptr;
        }
        return spSmartPointerOut.m_pObject != nullptr;
    }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ReferenceHandles;

inline RefHandle MakeHandle(TESObjectREFR* reference)
{
    if (reference && !(reference->m_uiRefCount & 0x3ff)) {
        RefHandle handle;
        handle.iBits = DAT_1438cce04;
        return handle;
    }
    return ReferenceHandles::CreateHandle(reference);
}
inline NiPointer<TESObjectREFR> Resolve(RefHandle& handle)
{
    NiPointer<TESObjectREFR> reference;
    ReferenceHandles::GetSmartPointer(handle, reference);
    return reference;
}

// The reference functions this code calls.
class ReferenceFunctions
{
public:
    RefHandle FUN_140411410();   // TESObjectREFR::GetHandle
    bool FUN_140481c80();        // TESObjectREFR::CheckEnableParentLoop
    bool FUN_1403f3ae0() const;  // TESObjectREFR::GetEditorDead
};
inline ReferenceFunctions* Functions(TESObjectREFR* reference) { return reinterpret_cast<ReferenceFunctions*>(reference); }

class TESKey : public TESForm {};
class TESGlobal : public TESForm {};
class AlchemyItem : public TESForm {};
class BGSMessage : public TESForm {};
class TESImageSpace : public TESForm {};
class BGSAcousticSpace : public TESForm {};
class TESWaterForm : public TESForm {};
class BGSLocationRefType : public TESForm {};
class BGSMusicType : public TESForm {};
class BGSEncounterZone : public TESForm {};
class BGSMaterialSwap : public TESForm {};
class TESWorldSpace : public TESForm {};
class BGSGodRays : public TESForm {};

// Extra data that holds one form: the form's ID until this function has run.
template <class T> class ExtraForm : public BSExtraData
{
public:
    T* pForm;
};
class ExtraReference : public BSExtraData
{
public:
    unsigned long long storage;
    RefHandle& Handle() { return reinterpret_cast<RefHandle&>(storage); }
};
struct REFR_LOCK { unsigned char cBaseLevel; TESKey* pKey; };
class ExtraLock : public BSExtraData { public: REFR_LOCK* pLock; };
class DoorTeleportData { public: bool FUN_1400e03d0(TESForm*); };
class ExtraTeleport : public BSExtraData { public: DoorTeleportData* pData; };
class MapMarkerData
{
public:
    bool FUN_1400dea70() const;   // GetTravelLoc
    bool FUN_1400dea40() const;   // GetVisible
    void FUN_1400dea80(bool);     // SetTravelLoc
};
class ExtraMapMarker : public BSExtraData { public: MapMarkerData* pMapMarkerData; };
class WorkshopExtraData : public BSExtraData { public: void FUN_1401f84f0(TESForm*); };
class ExtraPoison : public BSExtraData
{
public:
    AlchemyItem* FUN_1400bc460() const;   // QPoison
    void FUN_1400bc470(AlchemyItem*);     // SetPoison
};

// A position in a FormArray.
class FormArrayIteratorBase { public: ~FormArrayIteratorBase() {} };
template <class T> class FormArrayIterator : public FormArrayIteratorBase
{
public:
    explicit FormArrayIterator(T* item) : m_item(item) {}
    T& operator*() const { return *m_item; }
    FormArrayIterator& operator++() { ++m_item; return *this; }
    bool operator!=(const FormArrayIterator& other) const { return m_item != other.m_item; }
private:
    T* m_item;
};
template <class T> inline void Exchange(T& left, T& right)
{
    T old = right;
    right = left;
    left = old;
}
// An array of forms on the heap.
template <class T> class FormArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    FormArray() {}
    ~FormArray() { Clear(); }
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    typedef FormArrayIterator<T> iterator;
    iterator begin() { T* first = nullptr; if (size) first = static_cast<T*>(data); return iterator(first); }
    iterator end() { return iterator(size == 0 ? nullptr : static_cast<T*>(data) + size); }
    void Add(const T& item)
    {
        const unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(data) + index) T(item);
    }
    void Swap(FormArray& other)
    {
        Exchange(size, other.size);
        Exchange(capacity, other.capacity);
        Exchange(data, other.data);
    }
};
class ExtraLocationRefType : public BSExtraData { public: FormArray<BGSLocationRefType*> LocRefTypes; };
class ExtraEnableStateParent : public BSExtraData { public: unsigned long long storage; RefHandle& Parent() { return reinterpret_cast<RefHandle*>(&storage)[1]; } };

struct ActivateParentList { void FUN_1400a3a40(unsigned, float); unsigned long long storage[3]; };
class ExtraMissingRefIDs : public BSExtraData
{
public:
    ActivateParentList ActivateParents;
    unsigned uiEnableStateParent;
    unsigned uiAttachRef;
};
class ExtraLinkedRef : public BSExtraData { public: void FUN_1400ba180(TESForm*); unsigned long long storage[3]; unsigned uiCount; };
class ExtraReflectorRefs : public BSExtraData { public: void FUN_1400bb300(TESForm*); unsigned long long storage[2]; unsigned uiCount; };
class ExtraLitWaterRefs : public BSExtraData { public: void FUN_1400bbcf0(TESForm*); void* pItem; void* pNextItem; };
class PatrolRefData { public: void FUN_140723ba0(TESForm*); };
class ExtraPatrolRefData : public BSExtraData { public: PatrolRefData* pData; };

// The shape of a multi-bound reference; an occlusion plane also knows its neighbours.
class MultiBoundShape
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17();
    virtual void Unk18(); virtual void Unk19(); virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E(); virtual void Unk1F();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27();
    virtual bool IsOcclusionPlane() const;
    unsigned char storage[0x108];
    MultiBoundShape* pLinkedPlanes[4];
};
class ExtraPrimitive : public BSExtraData { public: MultiBoundShape* pShape; };
struct OcclusionPlaneRefData { RefHandle hLinkedRefs[4]; };
class ExtraOcclusionPlaneRefData : public BSExtraData { public: OcclusionPlaneRefData* pData; };
struct PortalRefData { RefHandle hLinkedRooms[2]; };
class ExtraPortalRefData : public BSExtraData { public: PortalRefData* pData; };
struct RoomRefData
{
    unsigned uiUnused;
    void* pUnused;
    BSSimpleList<RefHandle> LinkedRooms;
    unsigned char cFlags;
    TESForm* pLightingTemplate;
    TESForm* pImageSpace;
};
class ExtraRoomRefData : public BSExtraData { public: RoomRefData* pData; };

struct REF_ACTIVATE_DATA
{
    RefHandle hReference;
    float fDelay;
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
};
class ActivateRefList
{
public:
    void FUN_1400b41a0(REF_ACTIVATE_DATA* const&, void (*)(REF_ACTIVATE_DATA*, void*), void*);   // Remove
    void FUN_1400aa700();                                                                        // destructor
    bool IsEmpty() const { return !m_pkNext && !m_item; }
    __forceinline void RemoveHead()
    {
        if (ActivateRefList* following = m_pkNext) {
            m_pkNext = following->m_pkNext;
            m_item = following->m_item;
            following->m_pkNext = nullptr;
            following->FUN_1400aa700();
            MemoryManager::Instance().Deallocate(following, false);
        } else {
            m_item = nullptr;
        }
    }
    REF_ACTIVATE_DATA* m_item;
    ActivateRefList* m_pkNext;
};
class ExtraActivateRef : public BSExtraData { public: unsigned long long bParentActivateOnly; ActivateRefList Parents; bool OnlyParents() const { return reinterpret_cast<const bool&>(bParentActivateOnly); } };

class BaseExtraList
{
public:
    BSExtraData* FUN_140080530(unsigned char);   // UnlinkExtra
    bool FUN_1400804c0(unsigned char);           // RemoveExtra
    void Delete(const BSExtraData* extra)
    {
        delete FUN_140080530(extra->cEtype);
    }
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};
class ListLock
{
public:
    void FUN_141b109b0();   // BSReadWriteLock::LockForWrite
    void FUN_141b10c00();   // BSReadWriteLock::UnlockWrite
    unsigned uiWriterThread;
    unsigned uiLock;
};
class WriteLocker
{
public:
    explicit WriteLocker(ListLock& lock) : m_lock(&lock) { m_lock->FUN_141b109b0(); }
    ~WriteLocker() { if (m_lock) m_lock->FUN_141b10c00(); }
private:
    ListLock* m_lock;
};
// Tags the allocations of one scope with a memory context.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
private:
    unsigned previous;
};

class ExtraDataList
{
public:
    void InitItem(TESForm* apOwner);
    BSExtraData* FUN_1400436a0(unsigned char);          // GetExtraData
    bool FUN_140046150(BSExtraData*, bool);             // RemoveExtra
    ExtraMissingRefIDs* FUN_14008da30();                // GetOrCreateMissingIDExtra
    void FUN_14008c230(RefHandle);                      // AddEnableStateChild
    void FUN_14008c8d0(RefHandle);                      // AddAttachRefChild
    void FUN_14008f080(TESObjectREFR*);                 // AddActivateRefChild
    void FUN_1400916b0(RefHandle);                      // AddRoomLinkedPortalRef
    void FUN_1400a1f20(TESObjectREFR*);                 // AddLinkedRefChildren
    MultiBoundShape* GetShape()
    {
        ExtraPrimitive* primitive = static_cast<ExtraPrimitive*>(FUN_1400436a0(0x6d));
        return primitive ? primitive->pShape : nullptr;
    }

    unsigned uiRefCount;
    BaseExtraList ExtraData;
    ListLock ExtraRWLock;
};

inline unsigned GetID(const void* form) { return static_cast<unsigned>(reinterpret_cast<uintptr_t>(form)); }
inline TESForm* FindForm(unsigned& id, TESFile* file)
{
    FUN_1401549f0(id, file);
    return FUN_140152c90(id);
}
template <class T> inline T* CastForm(TESForm* form) { return dynamic_cast<T*>(form); }
template <> inline TESForm* CastForm<TESForm>(TESForm* form) { return form; }

// Replaces an ID that a pointer holds by the form; false when there is no such form.
template <class T> __forceinline bool InitFormPointer(T*& form, unsigned& id, TESForm* owner)
{
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        form = CastForm<T>(FUN_140152c90(id));
        if (!form)
            return false;
    }
    return true;
}
template <class T> __forceinline bool InitFormPointer(T*& form, TESForm* owner)
{
    unsigned id = GetID(form);
    return InitFormPointer(form, id, owner);
}
template <class T> __forceinline bool InitForm(T*& form, TESFile* file)
{
    unsigned itempID = GetID(form);
    FUN_1401549f0(itempID, file);
    form = CastForm<T>(FUN_140152c90(itempID));
    if (!form)
        return false;
    return true;
}
// The virtual that the game calls here is the const overload.
inline TESObjectREFR* GetReference(const TESForm* form) { return const_cast<TESForm*>(form)->IsReference(); }
inline TESObjectREFR* AsActor(TESObjectREFR* reference) { return reference->cFormType == 0x41 ? reference : nullptr; }

void ExtraDataList::InitItem(TESForm* apOwner)
{
    WriteLocker locker(ExtraRWLock);
    MemoryContextScope context(94);
    BSExtraData* extra = ExtraData.pHead;
    TESFile* file = FUN_140153690(apOwner, -1);
    while (extra) {
        BSExtraData* next = extra->pNext;
        switch (extra->cEtype) {
        case 191:
            static_cast<WorkshopExtraData*>(extra)->FUN_1401f84f0(apOwner);
            break;
        case 42:
        {
            REFR_LOCK* lock = static_cast<ExtraLock*>(extra)->pLock;
            if (lock->pKey) {
                if (!InitForm(lock->pKey, file))
                    ExtraData.Delete(extra);
            }
            break;
        }
        case 43:
            if (!static_cast<ExtraTeleport*>(extra)->pData->FUN_1400e03d0(apOwner))
                ExtraData.Delete(extra);
            break;
        case 168:
            if (!InitFormPointer(static_cast<ExtraForm<BGSMessage>*>(extra)->pForm, apOwner))
                ExtraData.Delete(extra);
            break;
        case 44:
        {
            MapMarkerData* marker = static_cast<ExtraMapMarker*>(extra)->pMapMarkerData;
            if (marker->FUN_1400dea70() && !marker->FUN_1400dea40())
                marker->FUN_1400dea80(false);
            break;
        }
        case 33:
        {
            ExtraForm<TESForm>* owner = static_cast<ExtraForm<TESForm>*>(extra);
            if (!InitForm(owner->pForm, file))
                ExtraData.Delete(extra);
            break;
        }
        case 34:
        {
            ExtraForm<TESGlobal>* global = static_cast<ExtraForm<TESGlobal>*>(extra);
            if (!InitForm(global->pForm, file))
                ExtraData.Delete(extra);
            break;
        }
        case 62:
        {
            ExtraPoison* poison = static_cast<ExtraPoison*>(extra);
            unsigned itempID = GetID(poison->FUN_1400bc460());
            FUN_1401549f0(itempID, file);
            poison->FUN_1400bc470(dynamic_cast<AlchemyItem*>(FUN_140152c90(itempID)));
            if (!poison->FUN_1400bc460())
                ExtraData.Delete(extra);
            break;
        }
        case 8:
        {
            ExtraForm<TESForm>* cell = static_cast<ExtraForm<TESForm>*>(extra);
            unsigned itempID = GetID(cell->pForm);
            TESForm* form = FindForm(itempID, file);
            if (form && form->cFormType == 0x3d)
                cell->pForm = form;
            else
                cell->pForm = nullptr;
            if (!cell->pForm)
                ExtraData.Delete(extra);
            break;
        }
        case 86:
        {
            ExtraForm<TESImageSpace>* imageSpace = static_cast<ExtraForm<TESImageSpace>*>(extra);
            if (!InitForm(imageSpace->pForm, file))
                ExtraData.Delete(extra);
            break;
        }
        case 125:
        {
            ExtraForm<BGSAcousticSpace>* space = static_cast<ExtraForm<BGSAcousticSpace>*>(extra);
            if (!InitForm(space->pForm, file))
                ExtraData.Delete(extra);
            break;
        }
        case 3:
        {
            ExtraForm<TESWaterForm>* water = static_cast<ExtraForm<TESWaterForm>*>(extra);
            if (!InitForm(water->pForm, file))
                ExtraData.Delete(extra);
            break;
        }
        case 139:
        {
            ExtraLocationRefType* types = static_cast<ExtraLocationRefType*>(extra);
            unsigned uid = 0;
            FormArray<BGSLocationRefType*> tempA;
            FormArray<BGSLocationRefType*>& refTypes = types->LocRefTypes;
            for (FormArray<BGSLocationRefType*>::iterator type = refTypes.begin(), last = refTypes.end(); type != last; ++type) {
                BGSLocationRefType* refType = *type;
                uid = GetID(refType);
                if (InitFormPointer(refType, uid, apOwner))
                    tempA.Add(refType);
            }
            types->LocRefTypes.Swap(tempA);
            if (!types->LocRefTypes.size)
                ExtraData.Delete(extra);
            break;
        }
        case 144:
        {
            ExtraForm<TESForm>* region = static_cast<ExtraForm<TESForm>*>(extra);
            unsigned itempID = GetID(region->pForm);
            TESForm* form = FindForm(itempID, file);
            if (form && form->cFormType == 0x38)
                region->pForm = form;
            else
                ExtraData.Delete(extra);
            break;
        }
        case 7:
        {
            ExtraForm<BGSMusicType>* music = static_cast<ExtraForm<BGSMusicType>*>(extra);
            if (!InitForm(music->pForm, file))
                ExtraData.Delete(extra);
            break;
        }
        case 24:
        {
            ExtraForm<TESForm>* item = static_cast<ExtraForm<TESForm>*>(extra);
            if (!InitForm(item->pForm, file))
                ExtraData.Delete(extra);
            break;
        }
        case 54:
        {
            ExtraEnableStateParent* state = static_cast<ExtraEnableStateParent*>(extra);
            unsigned uitempID = state->Parent().iBits;
            FUN_1401549f0(uitempID, file);
            TESObjectREFR* const reference = dynamic_cast<TESObjectREFR*>(FUN_140152c90(uitempID));
            NiPointer<TESObjectREFR> parent(reference);
            state->Parent().iBits = MakeHandle(reference).iBits;
            if (!parent.m_pObject) {
                FUN_14008da30()->uiEnableStateParent = uitempID;
                state->Parent().iBits = DAT_1438cce04;
            } else {
                TESObjectREFR* child = dynamic_cast<TESObjectREFR*>(apOwner);
                if (child && Functions(child)->FUN_140481c80()) {
                    const RefHandle hchild = MakeHandle(child);
                    ExtraDataList* const parentList = parent->spExtraList.pPtr;
                    parentList->FUN_14008c230(hchild);
                } else {
                    ExtraData.Delete(extra);
                }
            }
            break;
        }
        case 172:
        {
            ExtraReference* attach = static_cast<ExtraReference*>(extra);
            TESObjectREFR* parent = reinterpret_cast<TESObjectREFR*>(static_cast<uintptr_t>(attach->Handle().iBits));
            unsigned id = GetID(parent);
            if (!InitFormPointer(parent, id, apOwner) || !parent) {
                FUN_14008da30()->uiAttachRef = id;
                attach->Handle().iBits = DAT_1438cce04;
            } else {
                attach->Handle().iBits = Functions(parent)->FUN_140411410().iBits;
                if (apOwner) {
                    if (TESObjectREFR* child = GetReference(apOwner)) {
                        ExtraDataList* const parentList = parent->spExtraList.pPtr;
                        parentList->FUN_14008c8d0(Functions(child)->FUN_140411410());
                        FUN_1401547a0(child, 4, true);
                        FUN_1401547a0(parent, 4, true);
                    }
                }
            }
            break;
        }
        case 58:
        {
            ExtraForm<TESObjectREFR>* bound = static_cast<ExtraForm<TESObjectREFR>*>(extra);
            if (!InitForm(bound->pForm, file))
                ExtraData.Delete(extra);
            break;
        }
        case 20:
            if (apOwner) {
                if (TESObjectREFR* reference = GetReference(apOwner)) {
                    if (AsActor(reference) && !Functions(reference)->FUN_1403f3ae0())
                        ExtraData.Delete(extra);
                }
            }
            break;
        case 80:
        {
            ExtraLinkedRef* linked = static_cast<ExtraLinkedRef*>(extra);
            linked->FUN_1400ba180(apOwner);
            if (!linked->uiCount)
                ExtraData.FUN_1400804c0(0x50);
            else
                FUN_1400a1f20(static_cast<TESObjectREFR*>(apOwner));
            break;
        }
        case 114:
        {
            ExtraOcclusionPlaneRefData* plane = static_cast<ExtraOcclusionPlaneRefData*>(extra);
            for (int index = 0; index < 4; ++index) {
                unsigned uitempid = plane->pData->hLinkedRefs[index].iBits;
                FUN_1401549f0(uitempid, file);
                plane->pData->hLinkedRefs[index].iBits = MakeHandle(dynamic_cast<TESObjectREFR*>(FUN_140152c90(uitempid))).iBits;
                if (uitempid && !plane->pData->hLinkedRefs[index].iBits) {
                    ExtraData.Delete(extra);
                    break;
                }
                MultiBoundShape* shape = GetShape();
                if (!shape || !shape->IsOcclusionPlane())
                    continue;
                OcclusionPlaneRefData* data = plane->pData;
                if (!data->hLinkedRefs[index].iBits)
                    continue;
                NiPointer<TESObjectREFR> linked;
                ReferenceHandles::GetSmartPointer(data->hLinkedRefs[index], linked);
                shape->pLinkedPlanes[index] = linked->spExtraList.pPtr->GetShape();
            }
            break;
        }
        case 115:
        {
            ExtraPortalRefData* portal = static_cast<ExtraPortalRefData*>(extra);
            bool valid = true;
            for (int index = 0; index < 2; ++index) {
                unsigned uitempid = portal->pData->hLinkedRooms[index].iBits;
                FUN_1401549f0(uitempid, file);
                portal->pData->hLinkedRooms[index].iBits = MakeHandle(dynamic_cast<TESObjectREFR*>(FUN_140152c90(uitempid))).iBits;
                if (uitempid && !portal->pData->hLinkedRooms[index].iBits) {
                    ExtraData.Delete(extra);
                    valid = false;
                    break;
                }
            }
            if (valid) {
                if (portal->pData) {
                    PortalRefData* data = portal->pData;
                    if (data->hLinkedRooms[0].iBits == data->hLinkedRooms[1].iBits && data->hLinkedRooms[0].iBits)
                        data->hLinkedRooms[1].iBits = 0;
                    const RefHandle href = MakeHandle(static_cast<TESObjectREFR*>(apOwner));
                    if (portal->pData->hLinkedRooms[0].iBits)
                        Resolve(portal->pData->hLinkedRooms[0])->spExtraList.pPtr->FUN_1400916b0(href);
                    if (portal->pData->hLinkedRooms[1].iBits)
                        Resolve(portal->pData->hLinkedRooms[1])->spExtraList.pPtr->FUN_1400916b0(href);
                } else {
                    ExtraData.Delete(extra);
                }
            }
            break;
        }
        case 119:
        {
            ExtraRoomRefData* room = static_cast<ExtraRoomRefData*>(extra);
            unsigned uid = 0;
            bool valid = true;
            for (BSSimpleList<RefHandle>* node = &room->pData->LinkedRooms; node && node->m_item.iBits; node = node->m_pkNext) {
                uid = node->m_item.iBits;
                TESForm* form = FindForm(uid, file);
                TESObjectREFR* reference = form ? GetReference(form) : nullptr;
                if (!reference) {
                    valid = false;
                    break;
                }
                const RefHandle handle = MakeHandle(reference);
                if (handle.iBits)
                    node->m_item.iBits = handle.iBits;
            }
            if (!valid) {
                ExtraData.Delete(extra);
            } else {
                uid = GetID(room->pData->pLightingTemplate);
                if (uid) {
                    TESForm* form = FindForm(uid, file);
                    if (form && form->cFormType == 0x70)
                        room->pData->pLightingTemplate = form;
                    else
                        room->pData->pLightingTemplate = nullptr;
                }
                uid = GetID(room->pData->pImageSpace);
                if (uid) {
                    TESForm* form = FindForm(uid, file);
                    if (form && form->cFormType == 0x5c)
                        room->pData->pImageSpace = form;
                    else
                        room->pData->pImageSpace = nullptr;
                }
            }
            break;
        }
        case 82:
        {
            ExtraActivateRef* activate = static_cast<ExtraActivateRef*>(extra);
            ActivateRefList* previous = nullptr;
            ActivateRefList* const list = &activate->Parents;
            ActivateRefList* node = list;
            while (node && !node->IsEmpty()) {
                REF_ACTIVATE_DATA* const pdata = node->m_item;
                unsigned tempID = pdata->hReference.iBits;
                REF_ACTIVATE_DATA* const removed = pdata;
                TESForm* form = FindForm(tempID, file);
                TESObjectREFR* reference = form ? GetReference(form) : nullptr;
                if (reference) {
                    pdata->hReference.iBits = Functions(reference)->FUN_140411410().iBits;
                    reference->spExtraList.pPtr->FUN_14008f080(static_cast<TESObjectREFR*>(apOwner));
                    previous = node;
                    node = node->m_pkNext;
                } else {
                    FUN_14008da30()->ActivateParents.FUN_1400a3a40(tempID, pdata->fDelay);
                    if (previous) {
                        previous->FUN_1400b41a0(removed, nullptr, nullptr);
                        node = previous->m_pkNext;
                    } else {
                        node->RemoveHead();
                    }
                    delete pdata;
                }
            }
            if (list->IsEmpty() && !activate->OnlyParents())
                ExtraData.Delete(extra);
            break;
        }
        case 67:
        {
            ExtraReference* spawn = static_cast<ExtraReference*>(extra);
            unsigned uiid = spawn->Handle().iBits;
            TESForm* form = FindForm(uiid, file);
            if (form && GetReference(form))
                spawn->Handle().iBits = Functions(static_cast<TESObjectREFR*>(form))->FUN_140411410().iBits;
            else
                ExtraData.Delete(extra);
            break;
        }
        case 188:
        {
            ExtraReference* acoustic = static_cast<ExtraReference*>(extra);
            unsigned uiid = acoustic->Handle().iBits;
            TESForm* form = FindForm(uiid, file);
            if (form && GetReference(form))
                acoustic->Handle().iBits = Functions(static_cast<TESObjectREFR*>(form))->FUN_140411410().iBits;
            else
                ExtraData.Delete(extra);
            break;
        }
        case 112:
        {
            ExtraForm<BGSEncounterZone>* zone = static_cast<ExtraForm<BGSEncounterZone>*>(extra);
            unsigned itempID = GetID(zone->pForm);
            FUN_1401549f0(itempID, file);
            zone->pForm = dynamic_cast<BGSEncounterZone*>(FUN_140152c90(itempID));
            if (!zone->pForm)
                ExtraData.Delete(extra);
            break;
        }
        case 137:
        {
            ExtraForm<TESForm>* location = static_cast<ExtraForm<TESForm>*>(extra);
            unsigned uitempint = GetID(location->pForm);
            TESForm* form = FindForm(uitempint, file);
            if (form && form->cFormType == 0x6b)
                location->pForm = form;
            else
                FUN_140046150(extra, true);
            break;
        }
        case 99:
        {
            ExtraForm<TESForm>* source = static_cast<ExtraForm<TESForm>*>(extra);
            unsigned itempID = GetID(source->pForm);
            TESForm* form = FindForm(itempID, file);
            source->pForm = form;
            if (form) {
                const int type = form->cFormType;
                if (type != 0x22 && type != 0x3d)
                    source->pForm = nullptr;
            }
            if (!source->pForm)
                ExtraData.Delete(extra);
            break;
        }
        case 96:
        {
            ExtraForm<TESObjectREFR>* bound = static_cast<ExtraForm<TESObjectREFR>*>(extra);
            InitForm(bound->pForm, file);
            if (bound->pForm == apOwner)
                bound->pForm = nullptr;
            if (!bound->pForm)
                ExtraData.Delete(extra);
            break;
        }
        case 98:
        {
            ExtraReflectorRefs* reflectors = static_cast<ExtraReflectorRefs*>(extra);
            reflectors->FUN_1400bb300(apOwner);
            if (!reflectors->uiCount)
                ExtraData.Delete(extra);
            break;
        }
        case 129:
        {
            ExtraLitWaterRefs* waters = static_cast<ExtraLitWaterRefs*>(extra);
            waters->FUN_1400bbcf0(apOwner);
            if (!waters->pNextItem && !waters->pItem)
                ExtraData.Delete(extra);
            break;
        }
        case 107:
        {
            ExtraPatrolRefData* patrol = static_cast<ExtraPatrolRefData*>(FUN_1400436a0(0x6b));
            PatrolRefData* data = patrol ? patrol->pData : nullptr;
            if (data)
                data->FUN_140723ba0(apOwner);
            break;
        }
        case 123:
        {
            ExtraReference* water = static_cast<ExtraReference*>(extra);
            TESObjectREFR* reference = reinterpret_cast<TESObjectREFR*>(static_cast<uintptr_t>(water->Handle().iBits));
            if (InitFormPointer(reference, apOwner))
                water->Handle().iBits = MakeHandle(reference).iBits;
            else
                ExtraData.Delete(extra);
            break;
        }
        case 163:
            if (!InitFormPointer(static_cast<ExtraForm<TESForm>*>(extra)->pForm, apOwner))
                ExtraData.Delete(extra);
            break;
        case 185:
        {
            ExtraForm<BGSMaterialSwap>* swap = static_cast<ExtraForm<BGSMaterialSwap>*>(extra);
            BGSMaterialSwap* form = swap->pForm;
            if (InitFormPointer(form, apOwner))
                swap->pForm = form;
            else
                ExtraData.Delete(extra);
            break;
        }
        case 202:
            if (!InitFormPointer(static_cast<ExtraForm<TESWorldSpace>*>(extra)->pForm, apOwner))
                ExtraData.Delete(extra);
            break;
        case 118:
            if (!InitFormPointer(static_cast<ExtraForm<BGSGodRays>*>(extra)->pForm, apOwner))
                ExtraData.Delete(extra);
            break;
        }
        extra = next;
    }
}
