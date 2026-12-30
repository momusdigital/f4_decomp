#include "f4_common.h"
#include "AIProcess.h"
#include "Actor.h"
#include "NiRefObject.h"
#include <type_traits>

class BSFaceGenAnimationData : public NiRefObject {}; // src: PC_PDB_2019, inheritance through NiExtraData

// src: Gamebryo intrusive smart pointer conventions
template <class T>
class NiPointer
{
public:
    NiPointer() throw() : m_pObject(nullptr) {}

    // src: reasoned name for retaining an object in an empty pointer
    const NiPointer& AttachToEmpty(T* object) throw()
    {
        if (object)
            object->IncRefCount();
        m_pObject = object;
        return *this;
    }

    // Q14: The release path uses the no-throw declaration.
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const throw() { return m_pObject; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);

    T* m_pObject;
};

// src: RTTI and the animation data member used by the face node
class BSFaceGenNiNode
{
public:
    std::aligned_storage<0x170, 8>::type sceneNodeState;
    const NiPointer<BSFaceGenAnimationData>& GetAnimationData() const
    {
        return spAnimationData;
    }

private:
    NiPointer<BSFaceGenAnimationData> spAnimationData;
};

// src: PC_PDB_2019 process type, with a reasoned name for the cached field
struct MiddleHighProcessData
{
    std::aligned_storage<0x3c8, 8>::type processState;
    BSFaceGenAnimationData* pFaceAnimationData;
};

// src: PC_PDB_2019 GetFaceNodeSkinned and its virtual slot
typedef BSFaceGenNiNode* (*GetFaceNodeSkinnedFn)(Actor*);
enum { GetFaceNodeSkinnedSlot = 129 };

// src: PC_PDB_2019 0x140da21d0
inline BSFaceGenNiNode* GetFaceNodeSkinned(Actor& actor)
{
    GetFaceNodeSkinnedFn const* methods =
        *reinterpret_cast<GetFaceNodeSkinnedFn const* const*>(&actor);
    return methods[GetFaceNodeSkinnedSlot](&actor);
}

// AIProcess::GetFaceAnimationData
// src: PC_PDB_2019 0x140e703c0
BSFaceGenAnimationData*AIProcess::GetFaceAnimationData(Actor& arActor)
{
    BSFaceGenAnimationData* animationData;
    if (pMiddleHigh)
    {
        if (BSFaceGenAnimationData* cachedData = pMiddleHigh->pFaceAnimationData)
            animationData = cachedData;
        else
        {
            BSFaceGenNiNode* faceNode = GetFaceNodeSkinned(arActor);
            // Q14: Keep attachment within the lifetime of each branch temporary.
            BSFaceGenAnimationData* nodeData = faceNode
                ? NiPointer<BSFaceGenAnimationData>().AttachToEmpty(faceNode->GetAnimationData())
                : NiPointer<BSFaceGenAnimationData>().AttachToEmpty(nullptr);
            animationData = pMiddleHigh->pFaceAnimationData = nodeData;
        }
    }
    else
    {
        BSFaceGenNiNode* faceNode = GetFaceNodeSkinned(arActor);
        animationData = faceNode
            ? NiPointer<BSFaceGenAnimationData>().AttachToEmpty(faceNode->GetAnimationData())
            : NiPointer<BSFaceGenAnimationData>().AttachToEmpty(nullptr);
    }
    return animationData;
}
