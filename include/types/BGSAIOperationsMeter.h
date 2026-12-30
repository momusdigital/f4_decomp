// BGSAIOperationsMeter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"

class BGSAIOperationsMeter : public BSTSingletonSDM<BGSAIOperationsMeter,BSTSingletonSDMOpStaticBuffer>
{
public:
    bool CheckPermissionForPathing();
    void LogPathing();
    bool CheckAndLogPermissionForPathing();
    bool CheckPermissionForEnumRefs();
    void LogUpdateDetection();

    unsigned int uiPathRequestsAllowedThisFrame;   // 0x4
    unsigned int uiPathRequestsAllowedPerFrame;   // 0x8
    unsigned int uiPathRequestsDeniedThisFrame;   // 0xc
    unsigned int uiPathRequestsUnskippableThisFrame;   // 0x10
    unsigned int uiPathRequestsDeniedTotal;   // 0x14
    unsigned int uiMaxPathRequestsAllowed;   // 0x18
    unsigned int uiEnumRefsAllowedThisFrame;   // 0x1c
    unsigned int uiEnumRefsAllowedPerFrame;   // 0x20
    unsigned int uiEnumRefsDeniedThisFrame;   // 0x24
    unsigned int uiEnumRefsDeniedTotal;   // 0x28
    unsigned int uiUpdateDetectionsAllowedThisFrame;   // 0x2c
    unsigned int uiUpdateDetectionsAllowedPerFrame;   // 0x30
    unsigned int uiWanderRequestsMade;   // 0x34
    unsigned int uiWanderExpensiveRequestsMade;   // 0x38
    unsigned int uiWanderPointsTried;   // 0x3c
    unsigned int uiWanderWorstNumberOfPointsTried;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void NewFrame();
    void LogEnumRefs();
    bool CheckAndLogPermissionForEnumRefs();
    bool CheckPermissionForUpdateDetection();
    void LogWanderPointsTried(unsigned int);
};   // 0x44
