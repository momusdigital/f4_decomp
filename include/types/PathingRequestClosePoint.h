// PathingRequestClosePoint: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "types/PathingRequest.h"

class BSPathingLocation;

class PathingRequestClosePoint : public PathingRequest
{
public:
    virtual ~PathingRequestClosePoint();
    bool ValidateGoal(const BSPathingLocation &, const BSPathingLocation &);

    __declspec(align(8)) uint8_t spValidGoalFunc[0x8];   // BSTSmartPointer<IValidateGoalFunctor,BSTSmartPointerIntrusiveRefCount>, 0x140
    BSPathingLocation MinDistLoc;   // 0x148
    float fMinDistance;   // 0x178
    float fMaxDistance;   // 0x17c
    bool bPreferredTrisOnly;   // 0x180
    bool NonPreferredTrisOnly;   // 0x181
    bool bStochastic;   // 0x182
    bool bSucceeded;   // 0x183

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetMinDistance(float);
    void SetMaxDistance(float);
    void SetPreferredTrisOnly(bool);
    void SetNonPreferredTrisOnly(bool);
    void SetMinDistanceLocation(const BSPathingLocation &);
    void SetStochasticGoalSearch(bool);
    bool QSucceeded() const;
    static unsigned int GetClassType();
};   // 0x188
