// Functions of shared/facegen/BSFaceGenModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSNonReentrantSpinLock.h"
#include "types/TESModel.h"
#include "types/TESModelTri.h"

// @f4 0x14067ef30  shared/facegen/BSFaceGenModel.cpp:236
namespace ns_BSFaceGenModel_ApplyMorphToExistingMesh {
template<class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            T* old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && !_InterlockedDecrement(&p->iRefCount))
            delete p;
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* pPtr;
};

void BSFixedString_ctor_char(BSFixedString* apThis, const char* apString);
void BSFixedString_dtor(BSFixedString* apThis);

class BSTriShape
{
public:
    char pad[0x164];
    uint16_t uiNumVertices;
};

class BSFaceGenMorphDataHead : public NiRefObject
{
public:
    bool ApplyDynamicMorph(const BSFixedString& arMorphName, BSTriShape* apTriShape, float afAmount, bool abApplyToBase) const;
};

namespace BSResource { enum ErrorCode { kNone = 0 }; }

namespace BSFaceGenDB {
    namespace TRI {
        class TriData
        {
        public:
            ~TriData();
            static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

            long iRefCount;
            char pad04[0x54];
            NiPointer<BSFaceGenMorphDataHead> spMorphData;
        };
        struct DBTraits {
            struct ArgsType {
                ArgsType() {}
                ArgsType(uint32_t auiNumVertices) { BSFixedString_ctor_char(&strName, 0); uiNumVertices = auiNumVertices; ucFlag0 = 0; ucFlag1 = 0; bFlag = false; }
                BSFixedString strName;
                uint32_t uiNumVertices;
                uint8_t ucFlag0;
                uint8_t ucFlag1;
                bool bFlag;
            };
        };
        BSResource::ErrorCode Demand(const char* apName, BSTSmartPointer<TriData>& arspData, const DBTraits::ArgsType& arArgs);
    }
}

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual const char* GetModel();
};

class BSFaceGenModelMeshData
{
public:
    char pad[0x20];
    NiPointer<BSFaceGenMorphDataHead> spMorphData;
};


class BSFaceGenModel : public NiRefObject
{
public:
    bool ApplyMorphToExistingMesh(const BSFixedString& arMorphName, TESModelTri* apMorphs, NiPointer<BSTriShape>& aspReturnMesh, float afAmount, bool abApplyToBase);

    BSTSmartPointer<BSFaceGenModelMeshData> spMeshData;
    BSNonReentrantSpinLock MeshProtect;
};

bool BSFaceGenModel::ApplyMorphToExistingMesh(const BSFixedString& arMorphName, TESModelTri* apMorphs, NiPointer<BSTriShape>& aspReturnMesh, float afAmount, bool abApplyToBase)
{
    BSTSmartPointer<BSFaceGenDB::TRI::TriData> sptri; bool bResult = false;
    BSFaceGenDB::TRI::DBTraits::ArgsType args(aspReturnMesh.m_pObject->uiNumVertices);
    if (BSFaceGenDB::TRI::Demand(apMorphs->GetModel(), sptri, args) == BSResource::kNone) {
        spMeshData->spMorphData = sptri->spMorphData.m_pObject;
         bResult = sptri->spMorphData->ApplyDynamicMorph(arMorphName, aspReturnMesh.m_pObject, afAmount, abApplyToBase);
    }
    BSFixedString_dtor(&args.strName);
    return bResult;
}
}   // namespace ns_BSFaceGenModel_ApplyMorphToExistingMesh
