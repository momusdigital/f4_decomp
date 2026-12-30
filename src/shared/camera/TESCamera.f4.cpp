// Functions of shared/camera/TESCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPointer.h"
#include "types/NiNode.h"

// @f4 0x14082e820  shared/camera/TESCamera.cpp:78

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    static void Release(T* apObject)
    {
        if (!_InterlockedDecrement(&apObject->iRefCount))
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pTemp = pPtr;
        if (pTemp)
            RefManager<T>::Release(pTemp);
    }
    BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOld = pPtr;
        if (apPtr != pOld) {
            if (apPtr)
                RefManager<T>::Acquire(apPtr);
            pPtr = apPtr;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;   // 0x0
};


class TESCameraState
{
public:
    virtual ~TESCameraState();                                               // slot 0
    virtual void ShouldHandleEvent();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Begin();                                                    // slot 9 (+0x48)
    virtual void End();                                                      // slot 10 (+0x50)
    virtual void GetNextState(BSTSmartPointer<TESCameraState>& arNextState); // slot 11 (+0x58)

    uint64_t uiUnk08;   // 0x8
    long iRefCount;     // 0x10
};

template <class T>
class BSTPoint2
{
public:
    BSTPoint2& operator=(const BSTPoint2& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        return *this;
    }

    T x;   // 0x0
    T y;   // 0x4
};

template <class T>
class BSTPoint3
{
public:
    BSTPoint3& operator=(const BSTPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    T x;   // 0x0
    T y;   // 0x4
    T z;   // 0x8
};

extern BSTPoint2<float> BSTPoint2_float_BSTPointDefaultOps_float_ZERO;   // BSTPoint2<float> zero
extern BSTPoint3<float> BSTPoint3_float_BSTPointDefaultOps_float_ZERO;   // BSTPoint3<float> zero

class TESCamera
{
public:
    virtual ~TESCamera();
    virtual void SetCameraRoot(NiNode* apCameraRoot);
    virtual void SetEnabled(bool abEnabled);
    virtual void Update();

protected:
    void SetState(TESCameraState* apState)
    {
        if (spCurrentState)
            spCurrentState->End();
        spCurrentState = apState;
        if (spCurrentState)
            spCurrentState->Begin();
    }

public:
    BSTPoint2<float> RotationInput;                    // 0x8
    BSTPoint3<float> TranslationInput;                 // 0x10
    float fZoomInput;                                  // 0x1c
    NiPointer<NiNode> spCameraRoot;                    // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;    // 0x28
    bool bEnabled;                                     // 0x30
};

// src: PC_PDB_2019 0x14082e820
void TESCamera::Update()
{
    if (spCurrentState && bEnabled) {
        BSTSmartPointer<TESCameraState> spnextState;
        spCurrentState->GetNextState(spnextState);
        if (spnextState)
            SetState(spnextState);
    }
    RotationInput = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    TranslationInput = BSTPoint3_float_BSTPointDefaultOps_float_ZERO;
    fZoomInput = 0.0f;
}
