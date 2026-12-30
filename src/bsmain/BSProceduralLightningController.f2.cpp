// Functions of bsmain/BSProceduralLightningController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "shared/Color.h"

// @f4 0x141cf5950  bsmain/BSProceduralLightningController.cpp:237
struct BSProceduralLightningController;
struct Node;
struct Child;
struct Track;
struct NiObjectNET;

struct NodeVtable { void* base[58]; void (*Attach)(Node*,Child*,bool); };
struct Node { NodeVtable* methods; };
struct TargetVtable { void* base[4]; Node* (*GetNode)(NiObjectNET*); };
struct NiObjectNET { TargetVtable* methods; };
struct ControllerVtable { void* base[46]; float (*ScaledTime)(BSProceduralLightningController*,float); };
struct TrackVtable { void* base[45]; bool (*Sample)(Track*,float,void*,bool*); };
struct Track { TrackVtable* methods; };
struct ChildVtable {
    void* base[42]; void (*SetProperty)(Child*,void*); void* update[2]; void (*SetHidden)(Child*,bool);
};
struct Appearance { Color color; float alpha;
 void Assign(const Appearance& other) { float opacity=other.alpha; color=other.color; float* pAlpha=&alpha; *pAlpha=opacity; }
 void CopyFrom(const Appearance& other) { float opacity=other.alpha; color=other.color; alpha=opacity; } };
struct Child { ChildVtable* methods; void* properties[35]; Appearance tint; };
struct Instance { void* data; void* channel; void* settings[4]; Appearance tint; };
struct BSProceduralLightningTasklet { virtual ~BSProceduralLightningTasklet(); void Release() { if(!_InterlockedDecrement(&references)) delete this; } void* header[3]; Instance sequence; void* state[11]; unsigned kind; volatile long references; bool ready; };
struct Template { void* properties[38]; void* property; void* material; };
struct Flags { unsigned short bits; bool active() const { return (bits >> 3) & 1; } bool reset() const { return (bits >> 5) & 1; } bool scaled() const { return (bits >> 6) & 1; } bool dirty() const { return (bits >> 7) & 1; } };
struct BSProceduralLightningController {
    ControllerVtable* methods; void* owner; Flags flags; float frequency,phase,start,stop,previous; float lastTime, delta,time;
    NiObjectNET* m_pkTarget; void* next; void* children[11]; Child* child; void* parent;
    Instance sequence; void* tracks[7]; Track* visibleTrack; Track* alternateTrack;
    void* animation[8]; void* state[2]; float weight,ratio; unsigned short mode;
    bool animated,changed; BSProceduralLightningTasklet* pending; bool visible,alternate;
};
extern const float NiInterpController_INVALID_TIME;
extern __declspec(thread) int etMemContextS;
extern void BSProceduralLightningController_UpdateGenerationParams(BSProceduralLightningController*,float);
extern void BSProceduralLightningController_UpdateProcessParams(BSProceduralLightningController*,float);
extern void BSProceduralLightningController_AddTasklet(BSProceduralLightningController*);
extern void BSProceduralLightningTasklet_GetShape(BSProceduralLightningTasklet*,Child**);
extern void BSProceduralGeometry_Lightning_Instance_operator_assign(Instance*,Instance*);
extern Template* BSProceduralLightningController_GetPropertyHolder(BSProceduralLightningController*);
extern void BSShaderProperty_ClearRenderPasses(void*);
extern void BSGeometry_AttachProperty_NiShadeProperty(Child*,void*);
extern void (*QueueAddGeom)(Child*,Node*);
extern void BSTEventSource_BSProceduralGeomEvent_Notify(void*,Child**);
extern void BSProceduralGeometry_Lightning_Process(void*,Instance*);
extern void BSDynamicTriShape_UpdateDynamicPositions(Child*,void*,unsigned);

struct AllocationContext { int previous; void Enter(int context) { previous=etMemContextS; etMemContextS=context; } void Leave() { etMemContextS=previous; } };
void BSProceduralLightningController_Update(BSProceduralLightningController* controller,const float* clock) {
    AllocationContext context;
    context.Enter(92);
    {
    if(controller->flags.reset()) controller->time=NiInterpController_INVALID_TIME;
    NiObjectNET* target=controller->m_pkTarget;
    Node* node=0;
    if(target) node=target->methods->GetNode(target);
    float time=*clock;
    if(!controller->flags.active() || (time==controller->lastTime && !controller->flags.dirty())) goto done;
    if(controller->flags.scaled()) {
        float scaled=controller->methods->ScaledTime(controller,time);
        if(scaled==controller->time && !controller->flags.dirty()) goto done;
        controller->time=scaled;
    }
    controller->flags.bits &= 0xff7f;
    if(!node) goto done;
    bool visible=false,alternate=false,sample=false;
    Track* track=controller->visibleTrack;
    if(track && track->methods->Sample(track,controller->time,0,&sample)) visible=sample;
    track=controller->alternateTrack;
    if(track && track->methods->Sample(track,controller->time,0,&sample)) alternate=sample;
    Child*& child=controller->child;
    if(!child && !controller->pending) {
        BSProceduralLightningController_UpdateGenerationParams(controller,controller->time);
        BSProceduralLightningController_UpdateProcessParams(controller,controller->time);
        BSProceduralLightningController_AddTasklet(controller);
    }
    if(controller->pending && controller->pending->ready) {
        BSProceduralLightningTasklet_GetShape(controller->pending,&child);
        BSProceduralGeometry_Lightning_Instance_operator_assign(&controller->sequence,&controller->pending->sequence);
        if(controller->pending) {
            controller->pending->Release();
            controller->pending=0;
        }
        if(controller->child) {
            Template* model=BSProceduralLightningController_GetPropertyHolder(controller);
            if(model) {
                if(model->material) BSShaderProperty_ClearRenderPasses(model->material);
                BSGeometry_AttachProperty_NiShadeProperty(child,model->material);
                child->methods->SetProperty(child,model->property);
            }
            if(QueueAddGeom) QueueAddGeom(child,node);
            else node->methods->Attach(node,child,true);
            Child* current=child;
            BSTEventSource_BSProceduralGeomEvent_Notify(controller->children,&current);
        }
    }
    if(child) {
        child->methods->SetHidden(child,!visible);
        if(visible) {
            if(controller->visible!=visible || controller->alternate!=alternate) {
                BSProceduralLightningController_UpdateProcessParams(controller,controller->time);
                controller->changed=true;
                BSProceduralGeometry_Lightning_Process(controller->state,&controller->sequence);
                BSDynamicTriShape_UpdateDynamicPositions(child,controller->sequence.channel,0);
                child->tint.CopyFrom(controller->sequence.tint);
                Child* current=child;
                BSTEventSource_BSProceduralGeomEvent_Notify(controller->children,&current);
            } else if(controller->animated) {
                float last=controller->weight;
                BSProceduralLightningController_UpdateProcessParams(controller,controller->time);
                if(last!=0) {
                    Child* activeChild=child;
                    controller->ratio=controller->weight/last;
                    controller->changed=false;
                    controller->sequence.tint.Assign(activeChild->tint);
                    BSProceduralGeometry_Lightning_Process(controller->state,&controller->sequence);
                    child->tint.CopyFrom(controller->sequence.tint);
                    BSDynamicTriShape_UpdateDynamicPositions(child,controller->sequence.channel,0);
                }
            }
        }
    }
    controller->visible=visible;
    controller->alternate=alternate;
    }
done:
    context.Leave();
}
