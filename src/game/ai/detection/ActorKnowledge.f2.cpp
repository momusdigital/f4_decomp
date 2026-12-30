// Functions of game/ai/detection/ActorKnowledge in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140f5d620  game/ai/detection/ActorKnowledge.cpp:180
namespace ns_ActorKnowledge_RequestDetectionState {
// Returns the request's cached result (+0x28), asking the manager in pDetectionManager (DetectionManager_QueueDetectionRequest) to refresh it
// when there is none, or when the request has no fixed time (+0x4c == -FLT_MAX) and the result is older than the
// minimum age for this kind (fPriorityThresholds[kind].minAge). A result older than the kind's maximum age is not
// returned. Real names unknown.

struct Time
{
    Time() {}
    Time(float value) : seconds(value) {}

    float seconds;
};

struct AgeLimits
{
    float minAge;   // 00
    float maxAge;   // 04
};

struct Result
{
    char unk00[0x48];
    Time time;   // 48
};

struct Request;
struct Manager
{
    void DetectionManager_QueueDetectionRequest(Request* request, Time now);
};

extern float AITimer_fTimer;                    // current time
extern const float real_ff7fffff;              // -FLT_MAX: no fixed time
extern AgeLimits fPriorityThresholds[];     // per-kind age limits
extern Manager* pDetectionManager;

struct Request
{
    Result* GetResult(int kind);

    char unk00[0x28];
    Result* result;   // 28
    char unk30[0x4c - 0x30];
    float fixedTime;           // 4c
};

Result* Request::GetResult(int aePriority)
{
    Result* current = result;
    float now = AITimer_fTimer;
    if (current) {
        if (fixedTime != real_ff7fffff)
            return current;
        Time stamp = current->time;
        float age = now - stamp.seconds;
        if (age > fPriorityThresholds[aePriority].maxAge)
            current = 0;
        else if (!(age > fPriorityThresholds[aePriority].minAge))
            return current;
    }
    pDetectionManager->DetectionManager_QueueDetectionRequest(this, Time(now));
    return current;
}
}   // namespace ns_ActorKnowledge_RequestDetectionState

// @f4 0x140f5dad0  game/ai/detection/ActorKnowledge.cpp:354
extern float real_ff7fffff;
extern void* pDetectionManager;

void DetectionManager_QueueDetectionRequest(void* arg0, void* arg1, int arg2);

void ActorKnowledge_InitLoadGame(float* object)
{
    if (real_ff7fffff != object[19])
    {
        int previous = *(int*)&object[19];
        void* self = object;
        *(int*)&object[19] = 0xff7fffff;
        DetectionManager_QueueDetectionRequest(pDetectionManager, self, previous);
    }
}
