// BSModelDB::DBTraits::Create: loads a model for the model database. Inside the model memory context it streams the
// file (or, when the file gives no objects, the error object), then takes the single node it holds, wrapped in a fade
// node when asked, or gathers every node and geometry it holds under a new node or fade node. The node goes to the
// caller, through the model processor when asked; face-generation models get dynamic triangle shapes and textured
// models their materials.
// src: PC_PDB_2019 0x141c8d700 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts)
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>

// Private stand-ins until include/ has the types.

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PDB 1.10.155 (Instance, Allocate, Deallocate, UpdateInitState and their parameters); the main heap's instance
// buffer and init fence are the placeholders of Instance's statics
class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
    void Deallocate(void* apMem, bool abAlignmentRequired);

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

// src: PDB 1.10.155 (the game's global delete over the memory manager, its parameter)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_FILE_MODELDB = 0x10
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

class BSStringPool
{
public:
    struct Entry;
};

// src: PDB 1.10.155 (member, QLength, QString)
class BSFixedString
{
public:
    unsigned int QLength() const;
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};


class NiNode;
class BSFadeNode;
class BSGeometry;
class NiGeometry;

// src: PDB 1.10.155 (IsNode in slot 4, IsFadeNode in slot 6, IsGeometry in slot 8, IsNiGeometry in slot 14); the other
// slots NiObject adds by their offset
class NiObject : public NiRefObject
{
public:
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual NiNode* IsNode();
    virtual void unknownVirtual028();
    virtual BSFadeNode* IsFadeNode();
    virtual void unknownVirtual038();
    virtual BSGeometry* IsGeometry();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual NiGeometry* IsNiGeometry();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0A0();
    virtual void unknownVirtual0A8();
    virtual void unknownVirtual0B0();
    virtual void unknownVirtual0B8();
    virtual void unknownVirtual0C0();
    virtual void unknownVirtual0C8();
    virtual void unknownVirtual0D0();
    virtual void unknownVirtual0D8();
    virtual void unknownVirtual0E0();
    virtual void unknownVirtual0E8();
    virtual void unknownVirtual0F0();
    virtual void unknownVirtual0F8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
};

// src: PDB 1.10.155 (base)
class NiObjectNET : public NiObject
{
public:
    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (member, SetBit)
template <class T, class Owner>
class NiTFlags
{
public:
    void SetBit(bool value, T mask)
    {
        if (value)
            Flags |= mask;
        else
            Flags &= ~mask;
    }

    T Flags;
};

// src: PDB 1.10.155 (member, operator new and its parameter, SetMaterialsApplied and its parameter); the slots
// NiAVObject adds by their offset
class NiAVObject : public NiObjectNET
{
public:
    static void* operator new(size_t blocksize) { return MemoryManager::Instance().Allocate(blocksize, 16, true); }

    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1A0();
    virtual void unknownVirtual1A8();
    virtual void unknownVirtual1B0();
    virtual void unknownVirtual1B8();
    virtual void unknownVirtual1C0();
    virtual void unknownVirtual1C8();

    // the materials-applied bit of the flags (bit 23), as the game's own copy of SetMaterialsApplied shows
    void SetMaterialsApplied(bool abVal) { m_uFlags.SetBit(abVal, 0x800000); }

    uint8_t CreateSubIndexTriShape[0xE0];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;  // 108
    uint8_t unknown110[0x10];
};

// src: PDB 1.10.155 (the constructor, SetAt in slot 65); the other slots NiNode adds by their offset
class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int);

    virtual void unknownVirtual1D0();
    virtual void unknownVirtual1D8();
    virtual void unknownVirtual1E0();
    virtual void unknownVirtual1E8();
    virtual void unknownVirtual1F0();
    virtual void unknownVirtual1F8();
    virtual void unknownVirtual200();
    virtual void SetAt(unsigned int, NiAVObject*);

    uint8_t unknown120[0x20];
};

// src: PDB 1.10.155 (the two constructors)
class BSFadeNode : public NiNode
{
public:
    BSFadeNode();
    BSFadeNode(NiNode*);

    uint8_t unknown140[0x80];
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator=, the conversion, operator->, Acquire, Release
// and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(apObject);
            Release(previous);
        }
        return *this;
    }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (base)
class NiAVObjectPalette : public NiObject
{
};

// src: PDB 1.10.155 (base)
class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
};

// src: PDB 1.10.155 (member, GetObjectPalette, GetNiControllerManager)
class NiControllerManager : public NiObject
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET*);

    NiAVObjectPalette* GetObjectPalette() const { return m_spObjectPalette; }

    uint8_t unknown010[0xB0];
    NiPointer<NiAVObjectPalette> m_spObjectPalette;  // C0
};

// src: PDB 1.10.155 (QLoadLevel, SetLoadLevel)
class NiTexture
{
public:
    static unsigned int QLoadLevel();
    static void SetLoadLevel(unsigned int);
};

// src: PDB 1.10.155 (ConvertBSTriShapeToBSDynamicTriShape, ApplyMaterials and SetTriShapeStreamDynamicFlags in slots
// 12 to 14); the slots before them by their offset
class IRendererResourceManager
{
public:
    virtual ~IRendererResourceManager();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void CreateTriShapeRendererData();
    virtual void CreateSubIndexTriShape();
    virtual void IncRefTriShape();
    virtual void DecRefTriShape();
    virtual void unknown040();
    virtual void unknown048();
    virtual void IncRefDynamicTriShape();
    virtual void DecRefDynamicTriShape();
    virtual void ConvertBSTriShapeToBSDynamicTriShape(NiNode*, NiDefaultAVObjectPalette*) = 0;
    virtual void ApplyMaterials(NiAVObject*) = 0;
    virtual void SetTriShapeStreamDynamicFlags(unsigned int) = 0;
};

// IRendererResourceManager::pInstance (src: PDB 1.10.155), a static member the shared map does not name
extern IRendererResourceManager* IRendererResourceManager_pInstance;

namespace BSResource
{
    // src: PDB 1.10.155 (the enumerator this function compares with)
    enum ErrorCode
    {
        EC_NONE = 0
    };

    // src: PDB 1.10.155 (member, DecRef; the destructor in slot 0): the reference count sits in the upper bits of the
    // flags (steps of 0x1000), lowered with a compare-exchange loop
    class StreamBase
    {
    public:
        virtual ~StreamBase();

        unsigned int DecRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags - 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            return uiNewFlags & 0xFFFFF000;
        }

    protected:
        uint8_t unknown008[0x4];
        unsigned int uiFlags;
    };

    // src: PDB 1.10.155 (base)
    class Stream : public StreamBase
    {
    };

    class Location;
}

// src: PDB 1.10.155 (Release and its parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* pPtr;
};

namespace BSResource
{
    // src: PDB 1.10.155
    ErrorCode GetOrCreateStream(const char*, BSTSmartPointer<Stream>&, bool, Location*);
}

// src: PDB 1.10.155 (the destructor in slot 0)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (the constructor, the destructor)
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream>&, bool, bool);
    virtual ~BSResourceNiBinaryStream();

    uint8_t unknown010[0x20];
};

// src: PDB 1.10.155 (members, GetSize, GetAt)
template <class T, class AllocInterface>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    unsigned int GetSize() const { return m_uiSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

protected:
    T* m_pBase;
    uint8_t unknown010[0x4];
    unsigned int m_uiSize;
    uint8_t unknown018[0x8];
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (base)
template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (members, the constructor, the destructor, GetObjectCount, GetObjectAt, SetFlag and their
// parameters, the stream flag)
class NiStream
{
public:
    enum STREAM_FLAGS
    {
        LOAD_TEXTURES = 1
    };

    NiStream();
    virtual ~NiStream();

    unsigned int GetObjectCount() const { return m_kTopObjects.GetSize(); }
    NiObject* GetObjectAt(unsigned int i) const { return m_kTopObjects.GetAt(i); }

    void SetFlag(unsigned int aFlags, bool abTF)
    {
        if (abTF)
            StreamFlags |= aFlags;
        else
            StreamFlags &= ~aFlags;
    }

    uint8_t unknown008[0x350];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;  // 358
    uint8_t unknown378[0x5E];
    unsigned short StreamFlags;  // 3D6
    uint8_t unknown3d8[0x320];
};

class NiObjectNET;

// src: PDB 1.10.155 (the hash map's layering: the map traits, the map base with the map policy as its second base,
// the scatter table, its base and kernel, the kernel's first base being the table traits)
template <class KeyType, class T, class KVSPolicy, class HashPolicy, class EntryAllocator, unsigned int Count>
struct BSTScatterTableTraits
{
};

template <class KeyType>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class KeyType, class T, class KVSPolicy>
struct BSTScatterTableEntry
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Traits>
class BSTScatterTableKernel : public Traits
{
protected:
    uint64_t unknown000[0x3];
};

template <class Traits>
class BSTScatterTableBase : protected BSTScatterTableKernel<Traits>
{
protected:
    ~BSTScatterTableBase();

    uint64_t unknown018[0x2];
};

template <class KeyType, class T, class KVSPolicy, template <class> class HashPolicy, template <class> class EntryAllocator, unsigned int Count>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<KeyType, T, KVSPolicy, HashPolicy<KeyType>, EntryAllocator<BSTScatterTableEntry<KeyType, T, KVSPolicy> >, Count> >
{
};

template <class KeyType, class T, class Policy>
struct BSTHashMapTraits
{
};

template <class Traits>
class BSTHashMapBase;

template <class KeyType, class T, class Policy>
class BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy> > : public BSTHashMapTraits<KeyType, T, Policy>, private Policy
{
};

template <class KeyType, class T, template <class, class> class Policy>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy<KeyType, T> > >
{
};

// src: PDB 1.10.155 (the policies of the stream's object reference map)
struct BSStreamObjectRefMap
{
    struct KVSPol;

    template <class KeyType, class T>
    struct MPol : public BSTScatterTable<KeyType, T, KVSPol, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
    {
    };
};

// src: PDB 1.10.155 (base)
class BSNodeReferences : public NiObject
{
};

// src: PDB 1.10.155 (members, the constructor, the destructor, KillObjectRefMap, FreeAllObjects, Load)
class BSStream : public NiStream
{
public:
    BSStream() { pObjectRefMap = 0; }
    virtual ~BSStream() { KillObjectRefMap(); }

    void KillObjectRefMap()
    {
        delete pObjectRefMap;
        pObjectRefMap = 0;
    }

    void FreeAllObjects();
    bool Load(const char*, NiBinaryStream*);

    BSTHashMap<const char*, NiObjectNET*, BSStreamObjectRefMap::MPol>* pObjectRefMap;  // 6F8
    NiPointer<BSNodeReferences> spNodeReferences;                                     // 700
};

// src: PDB 1.10.155 (enumerators)
enum ENUM_LOD_MULT
{
    LOD_MULT_NONE = 0,
    LOD_MULT_OBJECTS = 1,
    LOD_MULT_ITEMS = 2,
    LOD_MULT_ACTORS = 3,
    LOD_MULT_TREES = 4,
    LOD_MULT_LANDSCAPE = 5,
    LOD_MULT_DISTANTLOD = 6,
    LOD_MULT_ACTOR_BODY_PART = 7,
    LOD_MULT_RENDEREDMENU = 8,
    LOD_MULT_INVISIBLE = 9,
    LOD_MULT_SKY_CELL = 10,
    LOD_MULT_TOTAL = 11
};

class BSModelDB
{
public:
    class BSModelProcessor;

    // src: PDB 1.10.155 (Create and its parameters, ArgsType's members)
    struct DBTraits
    {
        struct ArgsType
        {
            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };

        static void Create(BSTSmartPointer<BSResource::Stream>& arpStream, const char* apNameText, const ArgsType& aArgs, NiPointer<NiNode>& arpNode, unsigned int& aruiFlags);
    };

    static BSFixedString ErrorObjectName;
};

// pInstanceS (src: PDB 1.10.155), QinstancePtr's function-local static: the model processor singleton; the shared map
// does not name it
extern BSModelDB::BSModelProcessor* BSTSingletonExplicit_BSModelDB_BSModelProcessor_QinstancePtr_pInstanceS;

// src: PDB 1.10.155 (QInstance, QInitialized, QinstancePtr); the template has one instance here, so QinstancePtr's
// zero-initialized local is read through its placeholder
template <class T>
class BSTSingletonExplicit
{
public:
    static T& QInstance() { return *QinstancePtr(); }
    static bool QInitialized() { return QinstancePtr() != 0; }

private:
    // The function-local static of QinstancePtr, which the game inlines here, read through its placeholder because the
    // checker binds only placeholders; it is zero-initialized, so there is no guard or registration to write.
    static T*& QinstancePtr() { return BSTSingletonExplicit_BSModelDB_BSModelProcessor_QinstancePtr_pInstanceS; }
};

// src: PDB 1.10.155 (PostCreate in slot 1 and its parameters, the destructor in slot 0)
class BSModelDB::BSModelProcessor : public BSTSingletonExplicit<BSModelDB::BSModelProcessor>
{
public:
    virtual ~BSModelProcessor();
    virtual void PostCreate(const DBTraits::ArgsType& arArgs, const char* apNameText, NiPointer<NiNode>& arNode, unsigned int& aruiFlags);
};

// BSModelDB::ErrorObjectName (src: PDB 1.10.155), a static member the shared map does not name
extern BSFixedString BSModelDB_ErrorObjectName;

// src: PC_PDB_2019 0x141c8d700
void BSModelDB::DBTraits::Create(BSTSmartPointer<BSResource::Stream>& arpStream, const char* apNameText, const ArgsType& aArgs, NiPointer<NiNode>& arpNode, unsigned int& aruiFlags)
{
    AutoMemContext memContext(MC_FILE_MODELDB, false, __FILE__, __LINE__);

    BSResourceNiBinaryStream nibinaryStream(arpStream, true, false);
    BSStream kstream;
    kstream.SetFlag(NiStream::LOAD_TEXTURES, aArgs.bLoadTextures);

    unsigned int uiOldLoadLevel = NiTexture::QLoadLevel();
    NiTexture::SetLoadLevel(aArgs.uiLoadLevel);
    if (aArgs.bFaceGenModel)
        IRendererResourceManager_pInstance->SetTriShapeStreamDynamicFlags(0x101);

    bool bLoaded = kstream.Load(apNameText, &nibinaryStream);
    if (kstream.GetObjectCount() == 0)
    {
        // nothing came out of the file: load the error object in its place
        BSTSmartPointer<BSResource::Stream> sperrorStream;
        if (BSModelDB_ErrorObjectName.QLength() && BSResource::GetOrCreateStream(BSModelDB_ErrorObjectName.QString(), sperrorStream, false, 0) == BSResource::EC_NONE)
        {
            BSResourceNiBinaryStream errorNiBinaryStream(sperrorStream, true, false);
            kstream.FreeAllObjects();
            bLoaded = kstream.Load(BSModelDB_ErrorObjectName.QString(), &errorNiBinaryStream);
        }
    }

    if (bLoaded)
    {
        // a stream holding one node gives that node
        NiObject* pTopObject = kstream.GetObjectCount() == 1 ? kstream.GetObjectAt(0) : 0;
        NiNode* pNode = pTopObject ? pTopObject->IsNode() : 0;
        if (pNode)
        {
            if (aArgs.bCreateFadeNode && !pNode->IsFadeNode())
                pNode = new BSFadeNode(pNode);
        }
        else
        {
            // gather every node and geometry under one new node
            unsigned int uiChild = 0;
            for (unsigned int i = 0; i < kstream.GetObjectCount(); ++i)
            {
                NiObject* pObject = kstream.GetObjectAt(i);
                if (pObject && (pObject->IsNode() || pObject->IsGeometry() || pObject->IsNiGeometry()))
                {
                    if (!pNode)
                    {
                        if (aArgs.bCreateFadeNode)
                            pNode = new BSFadeNode;
                        else
                            pNode = new NiNode(0);
                    }
                    pNode->SetAt(uiChild++, static_cast<NiAVObject*>(pObject));
                }
            }
        }

        if (pNode)
        {
            arpNode = pNode;
            if (aArgs.bPerformProcess && BSTSingletonExplicit<BSModelProcessor>::QInitialized())
                BSTSingletonExplicit<BSModelProcessor>::QInstance().PostCreate(aArgs, apNameText, arpNode, aruiFlags);
            if (aArgs.bFaceGenModel)
            {
                NiControllerManager* pControllerManager = NiControllerManager::GetNiControllerManager(arpNode);
                IRendererResourceManager_pInstance->ConvertBSTriShapeToBSDynamicTriShape(arpNode, pControllerManager ? static_cast<NiDefaultAVObjectPalette*>(pControllerManager->GetObjectPalette()) : 0);
            }
            if (aArgs.bLoadTextures)
                IRendererResourceManager_pInstance->ApplyMaterials(arpNode);
            arpNode->SetMaterialsApplied(aArgs.bLoadTextures);
        }
    }

    NiTexture::SetLoadLevel(uiOldLoadLevel);
    IRendererResourceManager_pInstance->SetTriShapeStreamDynamicFlags(0);
}
