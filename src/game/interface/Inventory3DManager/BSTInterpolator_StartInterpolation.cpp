#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/NiQuaternion.h"
#include "types/EaseInEaseOutInterpolator.h"
#include "types/RotationPositionInfo.h"

// src: PC_PDB_2019 0x141296290 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, bases and layouts of the stand-in types)

// appTimer.uiLastTime (src: PDB 1.10.155: the member uiLastTime, at +0x18, of the global BSTimer appTimer); the shared map names neither
extern unsigned __int64 appTimer_uiLastTime;


// src: PDB 1.10.155 (class template, the constructor, the size, 0x1)
template <class T>
class GetCurrentRotationPositionFunctor
{
public:
    GetCurrentRotationPositionFunctor();
};



// src: PDB 1.10.155 (class template and its instantiation, members, the size, 0x48)
template <class TValue, class TInterpolator, template <class> class TFunctor>
class BSTInterpolator
{
public:
    void StartInterpolation(TValue aStart, TValue aFinish, float afMilliseconds, float afStartPercent);
    void StartInterpolation(TInterpolator& aInterpFunc, TFunctor<TValue>& aCurrFunc, TValue aStart, TValue aFinish,
                            float afMilliseconds, float afStartPercent)
    {
        Interpolate = aInterpFunc;
        GetCurr = aCurrFunc;
        Start = aStart;
        Finish = aFinish;
        fStartTime = static_cast<float>(appTimer_uiLastTime) - afMilliseconds * afStartPercent;
        fDuration = afMilliseconds;
        bFinished = false;
    }

    TInterpolator Interpolate;  // 00
    TFunctor<TValue> GetCurr;   // 01
    TValue Start;               // 04
    TValue Finish;              // 20
    float fDuration;            // 3c
    float fStartTime;           // 40
    bool bFinished;             // 44
};

// src: PC_PDB_2019 0x141296290
template <>
void BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, GetCurrentRotationPositionFunctor>::StartInterpolation(
    RotationPositionInfo aStart, RotationPositionInfo aFinish, float afMilliseconds, float afStartPercent)
{
    StartInterpolation(Interpolate, GetCurr, aStart, aFinish, afMilliseconds, afStartPercent);
}
