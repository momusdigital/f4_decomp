# Windows Clang runtime tests

Tested with Steam 1.10.163.0, LLVM 21.1.8, the VS 2012 headers, and
the companion executable builder on its clang branch. These builds still require
the original game image and data. Keep the executables and logs local.

## Comparing Windows builds before launching

With Python Capstone installed, run these from the source root.

```powershell
python clang/test_audit_windows.py
python clang/audit_windows.py $original $linked --fields --helpers
python clang/test_windows_image.py $linked
```

Use the 1.10.163 Steam image for `$original` and a full Windows Clang
link for `$linked`. This comparison needs no PDB. It uses the unit
manifests and the linked image's entry jumps and unwind records.

The VS 2012 x86_amd64 c2 backend (17.00.61030) sets a minimum frame
alignment of 16 in StkSetStackAlignment (`src/stack/stackalign.cpp`).
The stack packer (`src/stackpack/packing.cpp`) can reuse slots. Compare
alignment at the call instead of expecting identical frame layouts.
The audit reports a caller, source file, linked call site, original
callee, register, linked RSP displacement and original SIMD instruction
when the original passes an aligned address and Clang loses alignment.
Check the linked callee too, since instruction selection can differ.

Optional `shift` rows give a candidate displacement increase in bytes
and the old field offsets. Review against the source and both instruction
streams. Unrolling, changes in access width and adjusted pointers can
produce similar patterns. The audit tracks simple aliases within basic
blocks, assumes stable RSP at calls, and omits indirect calls, many leaf
functions and paths that require control flow analysis.

Build 88 is a negative control. Build 89 aligns nine locals across seven
callers (12 argument uses) and corrects three layouts in player sight,
projectile prediction and Workshop hit collection. Build 90 also corrects
the proxy controller prediction cache and occlusion plane layout.
Build 91 corrects IsStep, occlusion box planes, loading model zoom and
the extra-data scene object. Two of these actually use their reference
counts, so their 8-aligned bases preserve the count at offset 8.
For these nine local polymorphic declarations Clang's aligned vfptr
prefix already occupies 16 bytes. Check the field assertions before
changing the padding. The backend reconstruction does not include the
MSVC front end, so use the game's actual accesses to verify class layout.

Build 91 hit a second-chance access violation in ObjectReference.SetValue
at 0x14140fdb0 + 0x1c when reading ActorValueInfo flags through R9.
The handle policy's slot at +0x60 returned a full pointer. The local
declaration at 0x14143b490 returned int, leading to a MOV EAX,EAX that
cleared the high half. Check the same pattern in TESIdleForm (0x14139fd10)
and TESObjectCELL (0x1413fa200). Build 92 changed the return type in
these three extractors and the naming-rules wrapper at 0x1412c8030,
but lost all four symbols at link time. Build 93 preserves the manifest
names with Clang asm labels for the definitions. Build 94 does the same
for the wrapper's reference to 0x1412c7ef0 and fixes the cloth buffer
pointer stores at 0x141db3e60. The audit flags a narrowing
move immediately after the call when MSVC tail-jumps through that slot.

Build 93 also faulted in ArrayArrayImplementation::setSize. A local
placeholder in Reader::readBinaryValue read each element as a new array
length. Check for a direct call to the shared typed reader (0x1417e47f0)
and both class checking and member copying in copyIntoNativeArray.
Use `--helpers` to review missing calls in units mentioning a stand-in
body. Legitimate inlining can produce the same result.

### Reproducing the I/O stall

Build 95 stalled twice loading the Commonwealth save using the isolated
profile's startup console command. WinDbg showed EndLoadGame waiting
inside IOManager::LoadQueuedPriority with 77 and 58 tasks respectively.
Both runs waited for the same DDS entry (09669164, e1ee9274, control
20000002). The second run had 57 pending texture requests with a valid
tree root at +0x22488 but a null first request at +0x22490.

At 0x1400f31f0 the Clang code inserted into the tree without maintaining
the first request. GetKey returned a reference to a temporary through a
local pointer. Build 96 adapts the helper to return its one-pointer key
by value. Recompile the nine translation units containing
`static const StreamRequestKey& GetKey(StreamRequest* apReq)` before
linking. The image test checks for stores to the first-request field
in all 13 schedulers. Keep the queue wait and busy checks in place.
Build 96 still used the original Scaleform and combined geometry
schedulers. For build 97 the local companion builder also removes
0x142119f60 and 0x140370030 from the different list in
`tools/clang_keep.json`. Both use +0x708 for the tree and +0x710 for
its first request.

Build 96 passed the blocked wait and reached ProcessQueuedPostDismemberments
in EndLoadGame. The callback at 0x1402b4b90 read its first captured pointer
with MOVAPS. In builds 96 and 97 both PostprocessCut center pointers were
8 modulo 16. Build 98 aligns both locals. The image check follows the
callback context through RCX and checks its first and third captures.

## Full Windows build without a PDB

Follow [the build instructions](WINDOWS_BUILD.md) and run
`python clang/test_windows_image.py <path-to-exe>` on the resulting image.
These checks use the instruction patterns emitted by Clang 21.1.8.
Use the full link for these checks. The selection below omits some
of the functions under test.

During Continue on the level 1 Commonwealth save, check these points.

* Build 78 hit an aligned ADDPS in bhkCharProxyController::SetPositionImpl.
  At 0x141d985e0 the caller must pass a 16-byte-aligned vector. Build 79
  moved it from RSP+0x28 to RSP+0x20 in a 0x38-byte frame.
* Build 79 hung with Main::OnIdle waiting for physics. The worker in
  AfterWholePhysicsUpdate (0x141dca1a0) passed controller+0x38 to Notify,
  making BSSpinLock::Lock wait on the sink array. Verify the event source
  at 0x30, velocity at 0x190, flags at 0x300 and body pointer at 0x470.
  Capture all thread stacks for this failure since no exception is raised.
* Build 80 crashed in both script dispatch and custom event registration
  on separate runs. The local save-loader map insertions lost ownership
  of target lists on hash collisions. Check that both loaders call their
  shared SetAt and object-set Rehash implementations. Exercise a saved
  player swimming event and custom event registration on repeated loads.
* Build 81 crashed in Actor::UpdatePickNodes. Both the camera lookup and
  the child iterator at 0x140dd5cc0 must use 0x128 for the child array and
  0x132 for its size. The camera world translation starts at 0xa0.
* Build 83 passed a 36-byte matrix at RSP+0x2c to FromEulerAnglesXYZ in
  MakeOcclusionBox. Check for 48 bytes aligned to 16 here and in both
  camera rotation routines. The local builder removes 0x141245560 from
  tools/clang_keep.json to exercise the corrected FreeCameraState.
* Build 84 faulted during animation graph teardown in copyVariablesToMembers.
  Build 86 reproduced it. A write breakpoint on the context's root
  behavior pointer caught BSStringPool::Entry::Release decrementing its
  low word from zero to 0xffffffff. PopSpeedContour passed an isolated
  eight-byte identifier to a function expecting a 24-byte queue entry.
  Check the contiguous name at +8 and flag at +16 on repeated unloads.
* Build 85 crashed on a compound ray hit. The collector at 0x141571d30
  needs the transform at 0x40 and child at 0x48. Check that the returned
  hit fraction is copied at 0x10 on both objects.
* Build 87 gave findMemberByPath a byte at RSP+0x3f for the member type.
  Its four-byte enum store overwrote the array pointer at RSP+0x40.
  Check the full output range before the conversion to Binding's byte.

* Linear rotation key factories at 0x141c4f8b0 and 0x141c4fa50 must
  return the allocation plus four bytes. DeleteArray subtracts four.
  The old eight-byte count passed an interior pointer to AbstractHeap.
  Euler keys use a separate layout.
* Actor::UpdateActor3DPosition loads the parent cell at 0xb8, position
  at 0xd0, extra list at 0x100 and state flags at 0x130. A shifted
  extra list sent LockForRead into read-only memory.
* DisplayList::InsertIntoRenderTree should call the existing
  TreeContainer lookup at 0x1420a1f10 for both masked paths. The
  reduced local structures omitted page headers and child offsets.
* HUDRollover and HUDCompassDirectionMarker construct display state
  on the stack. Both scoped updates and display initialization need
  16-byte alignment. The latter needs space for the write at 0x108.
  HUDComponentBase also uses a raw buffer for the 0x1d0-byte update.
* In Havok, insertToLeaf at 0x141794460 must pass the body pointer
  in R9 and the ID array at [rsp+0x20] to buildInternal. The local
  stand-in let Clang discard both arguments before linking.
* The local castCollector in bhkCharacterProxy::Integrate needs a
  16-byte boundary for the store at 0x141e1ae9f. Its world pointer
  must stay at offset 0x400.
* Keep the Havok solver step aligned to 16 bytes. In ShadowSceneNode,
  reload the queue storage after allocation. GetFormFromFile must
  preserve the full pointer in RAX. The old integer declaration
  matched MSVC but truncated the pointer in Clang.
* Check the local NiAVObject definitions in PlayerCharacter and
  RagDollData. For the latter the local transform starts at 0x30,
  flags at 0x108 and children at 0x120.
* Verify both movement loaders against their matching save routines.
  At 0x1425527e0, state and flag belong at 0x70 and 0x74. Build 70
  wrote them into the controller pointer at 0x80, which faulted later
  during UpdateSmallDelta. At 0x1425397e0 the first delta starts at
  0x30 and the flag is at 0x9c. Both classes need an eight-byte-aligned
  interface base before their 16-byte-aligned members.
* At 0x142502ca0, the result passed to virtual slot 0xd0 must have
  16 bytes of aligned storage. Build 71 passed rsp+0x28, which faulted
  on a movaps in ComputeCurrentPathDirection at 0x142568aa0.
  Build 74 matches the original offsets of rsp+0x20 and rsp+0x30.
  In the MSVC-2012-Decomp checkout see src/stackpack/allocation.cpp
  lines 111–120. The allocator uses the symbol's alignment capped by
  the stack limit. A 16-byte stack boundary alone does not guarantee
  alignment for every point. Check the actual address at the call.
* NavMeshMovement::Move at 0x140dc85a0 reads the AI process at
  Actor+0x300. Build 74 read +0x310 and eventually called a combat
  behavior through slot 0x200 instead of getting the physics world.
  Check the receiver before debugging the function at the top of the
  stack. The individual GetCharController instructions matched.
* At 0x142550c80, slot 4 writes three floats. Build 75 reserved
  0x28 bytes and passed rsp+0x20. Writing the third float corrupted
  saved RDI. The actor pointer failed later in AIProcess at +0x128.
  The original reserves 0x30 bytes and passes rsp+0x20.

Build 69 also faulted while dispatching an event to a script object.
Recheck that path on repeated loads before attributing it to the
movement corruption. Reaching the player update loop alone does not
verify interactive gameplay.

## Reproduce the gameplay test

Run from the source checkout with the compiler environment active.
Set the three paths to the companion checkout, original executable and
private build directory. Start with an empty build directory for a clean build.

```powershell
$builder = 'C:\f4\exe'
$image = 'C:\Program Files (x86)\Steam\steamapps\common\Fallout 4\Fallout4.exe'
$work = Join-Path $builder '.local'
$selection = '--only src/bsshader/ --only src/gamebryo/ --only src/bssystemutilities/ --only src/bsaudio/ --only src/bsmusic/ --only 0x142063290 --only 0x14206e100 --only 0x142131670 --only 0x142295d90 --only 0x140b05a80 --only 0x141d6e1c0 --only 0x141d712c0 --only 0x140116020 --only 0x141d6e6a0 --skip src/gamebryo/corelibs/nianimation/ --only 0x14228f930 --only 0x141d0f4d0 --only 0x142364b50 --only 0x1424584c0 --skip src/bsshader/ShadowSceneNode' -split ' '
py "$builder\tools\clang_exe.py" --source . --link --jobs 12 --image $image --keep "$builder\tools\clang_keep.json" --out "$work\gameplay.exe" @selection
```

The selection includes shader, audio, music, system utility and Gamebryo
code, with exclusions for animation and shadow scene nodes. It also selects
individual functions by original address. Omit `@selection` to exercise the
default build. Keep the default keep list in both cases.

Use a separate game directory with matching archives. The local test copy
omits the version 8 TexturesPatch archive and uses the version 1 archives.
The local launcher replaces the profile directory string in the test copy
with an equal-length path under Documents\F4 Tests. Launch with Steam open.
Check the intro, main menu, Continue, copied save, live dialogue and exit
separately. A successful link or menu does not establish gameplay stability.

## PDB-assisted build

Use the same paths as above with the PDB beside the original executable.
The following command includes all eligible functions without selecting
subsystems. The builder still keeps the original code for unresolved functions.

```powershell
py "$builder\tools\clang_exe.py" --source . --link --jobs 12 --image $image --pdb (Join-Path (Split-Path $image) 'Fallout4.pdb') --keep "$builder\tools\clang_keep.json" --out "$work\full.exe"
py clang/test_calls.py
```

The PDB supplied 500,671 names. The builder discarded a conflicting
thread-local offset for BSModelDB_bForceRelease. The call repair test
checks that live integer and floating-point registers reported at the
same argument position cannot overwrite an explicit pointer or double.

The AS3 slot failure followed a nested constructor. A copied CallFrame
must set ACopy so its destructor restores the previous register file.
The slot number was correct in the original and Clang traces. Additional
fixes preserve the traits pointer during hash collisions, align tree
nodes, compare the full page-index sentinel, and account for the array
heap field in MovieImpl's focus groups. BSMultiBoundNode now installs
its own vtable so model loading consumes the two extra fields. Both
DrawTextManager constructors call the shared TreeRoot initializer.
The PDB-assisted build with 265,475 linked functions passed the earlier
startup faults and reached TESDataHandler::InitializeDefaultForms. The
component dispatcher there must preserve all 64 bits of the return value.

Later startup tests exposed additional compiler differences. The tint
texture needs its vtable installed and form constructors must call their
own InitializeData implementations. Both IOManager units need the same
128-byte queue layout. The JSON iterator result occupies eight bytes.
TESContainer's heap argument must retain its type so Clang does not treat
the allocator as standard placement new. The Windows build uses
`-fnew-alignment=8` to match the allocator's guarantee.

GetCurrentLocation read rotation bits as a cell pointer at 0xC0. Clang
inserted padding after the vfptr in the 16-byte aligned reference class.
An eight-byte primary base restores parentCell at 0xB8. After that fix
alone the debugger caught the same issue in SetStartingPosition during
AddToSky. The related reference layouts were checked with Clang's
`-fdump-record-layouts` and corrected together.

The animation subgraph helper at 0x140031240 returned only the low 32
bits of a pointer. Both symbol names must stay compatible with the
manifest or the linker quietly keeps the original helper. The idle
condition check at 0x1405ac7c0 requires four saved script pointers.
The fourth write previously overwrote saved RBX and left the caller
passing 0x50 to BSFixedString::QLength.

In menu rendering the Hairliner mesh count returned a bool in AL.
The caller read EAX as an unsigned count and tried to grow the fill
array until the page table failed. The StrokerAA override had the
same signature. Both return a full-width count on Clang.

ShaderInterfaceBase::SetMatrix uses aligned SIMD stores, so the local
matrix temporaries need 16-byte alignment. Bitmap::GetImageResource
must return the entire pointer from BitmapData. With these changes the
intro appeared, then generateRasterMesh used flags at +0x20 as a glyph
cache pointer. Its aligned clip box had moved the list node. The
corrected layout places the glyph cache at +0x18 as in the original.

The start prompt now accepts mouse input. GetTopMostEntity requires
TopmostLevelCharacters at 0x2900. When Clang inlines mask and filter
creation the copied HMatrix must retain the handle before the temporary
releases it. With these fixes the default selection (265,475 linked)
reached the main menu and showed the copied Commonwealth save preview.
Confirming Continue exposed a missing second argument in EscalateHandle.
The original increments the resource through RDX and passes it on to
operator= while Clang used RAX and left an unrelated value in RDX.

Subsequent tests reached script binding, where GameScript_GetAlias
truncated a quest alias pointer, then world loading. MoveExteriorWorld
passes a 16-byte aligned vector to Havok. The water generation path
needs BSMultiBoundOBB::Center at 0x20. Related visibility and lighting
layouts use flags at 0x108 and light position and radius at 0xA0 and
0x138 respectively.

## Earlier comparisons without PDB symbols

* The default build linked 264,974 functions. During startup the AS3
  interpreter requested slot 300 from a table with 50 entries.
* Keeping the original AS3 implementation linked 251,124 functions.
  After fixing tree layouts, the fault moved to StateBag::GetState from
  TreeCacheContainer::UpdateTransform in the menu renderer.
* The 11,589-function test crashed in PrethreadOpList while loading a save.
  Keeping ShadowSceneNode original allowed the 11,426-function test to
  reach dialogue. On exit, BSBatchRenderer read the unused high half of
  an MSVC array cookie. Its Clang path now reads the low 32 bits.
* The original control also faulted on shutdown under CDB at RVA 0x2be37ca.
  After the cookie fix, subset7 reached dialogue again and Alt+F4 reached
  this same control fault in atexit_hPipBoyLightGoboTexture. The earlier
  BSBatchRenderer fault did not recur.
* With AS3, Scaleform rendering, NiAnimation and ShadowSceneNode kept
  original, 241,140 functions linked. Startup faulted in BSFixedString
  assignment from NiStream_LoadFixedString at a reference-count update.
  Investigate the input string table and the destination object lifetime.

For source regression checks run `py tools/build_and_match.py --image $image --only /filename.cpp`
on each edited unit. The MSVC path matched all 11,673 functions in the 98
edited units. Exception data matched for 11,672. The exception entry count
at 0x140103b20 also differed in the unmodified TES.cpp. The companion test
`py "$builder\tools\test_clang_exe.py" --source .` passed both modes.

## Full selection save loading

The menu and keyboard prompts showed boxes while save details remained
readable. Paragraph::SetTextFormat was missing FormatFlags, moving
PresentMask from 0x4a to 0x48. Copying a format lost the font selection.
Restoring the field fixed the labels and prompts in the test profile.

Save loading also needs full-width water, physics, actor and database
lookup results. The Havok attribute helpers need the name argument.
The visibility table must call the shared rehash routine when it grows.
With these changes, 265,476 functions linked with Clang and 4,350
retained original code. Continue reached player positioning and actor
loading on separate runs with the copied Kobe Commonwealth save.

LoadGameMagicCasterVisitor must pass the casting source to the virtual
GetMagicCaster call at slot 0x3e0. Clang reused EDX for a vtable address,
which became an invalid array index. Both calls to GetMagicCasterAt in
the corresponding save visitor also need the slot argument.

Actor::Update3DPosition read pCurrentProcess at 0x310 and location at
0xe0, leading to a call into combat behavior during controller positioning.
An eight-byte primary base restores offsets 0x300 and 0xd0. SetHitDirection
needed the same correction, including its graph holder at 0x48.

The next failure was in power armor equipment. Inspect Clang callers of
pointer getters for a zero extension such as `mov eax,eax` after a call.
Verify the actual type against the implementation and callers, since this
instruction is also normal for integer results. The instance-data lookup
and the modifier form lookup both carried pointers as unsigned int.
The same pattern affected weapon bones, holotape scenes, effect targets,
fog, landscape textures and world cells. Preserve the original manifest
symbols when correcting these declarations so the linker uses the fixes.

Havok collision lookup, the character model and the text field stylesheet
also needed full-width virtual return types. BShkbAnimationGraph::ActivateImpl
reserved 0x58 bytes for hkbContext. The constructor at 0x141720530 wrote
the attachment manager at offset 0x58, clearing the saved RBX. CDB showed
the holder changing from a valid pointer to zero across Activate. The
corrected context occupies 0x60 bytes.

During the next load, GraphTraverser::Next received 0x0ecfdc00 children
from BSBehaviorGraphSwapGenerator. Its vtable address ended in 0x0ecfdc78.
The original cleared EAX before writing AL, while the Clang bool return
only replaced AL. All three affected generator overrides now return int
on Clang. Check that the full register is initialized at 0x1418a48f0,
0x14171c5e0 and 0x141f771b0 after following the jumps to the linked code.

Verified all three register clears in build 46. For background, see
[LoFinalXorRegReg in the MSVC 2012 backend](https://github.com/NoahBPeterson/MSVC-2012-Decomp/blob/bd20cbd5485a5cfded3e97383f496d79e1360fda/src/finlower/more.cpp#L111-L133).
MSVC can widen a register clear independently of the declared type.
Check both sides of the call before changing a Boolean result.

RagDollData::UpdateBip01NodeFromRagdollData needs a 16-byte aligned
48-byte matrix for FromEulerAnglesXYZ. The old 36-byte temporary
faulted on the first aligned store. ReceiveRequestImpl also constructs
an hkbContext, so its storage must include the node state map pointer.

Build 48 reached bhkCharacterControllerCinfo::Init. Its caller wrote
pObject at offset 8, but Init loaded offset 0x10 and passed collision
filter 0x04c7001e to the scene traversal. The controller now has an
eight-byte primary base and compile-time checks for offsets 8, 0x64
and 0x70. The original constructor and destructor remain in use.

Two intermittent problems still need separate checks. A damaged
ScrapHeap free-list pointer contained 0x58 in byte five on two loads.
Scaleform AS3 Collect also spun while releasing a menu. Check the
save worker and menu threads separately when a load appears frozen.

## Fights

A build can load, walk, save and pass every check above while nobody
fights. TESAIForm::GetAggression returns 0 to 3. The source of
TESActorBase::GetActorValue declares it bool and makes a float of the
result. Visual C++ converts the byte; Clang converted 0 or 1, so raiders
with an aggression of 2 left everybody alone who was not their enemy.
clang/bools.py now keeps the byte in a conversion to float and in what
?: gives, and test_build.py checks both.

Compare numbers with the original game. Load the same save, spawn the
same enemies, and count with breakpoints for the same time:

| Function | Address | Original, 9 runs | Bug | Fixed, 8 runs |
| --- | --- | --- | --- | --- |
| StartCombat | 0x140dfed60 | 28 to 38 | 15 to 17 | 29 to 36 |
| Actor::KillImpl | 0x140db27b0 | 6 to 8 | 2 | 6 to 7 |

Do not compare the hits (Actor::DoHitMe, 0x140e01630). One flamethrower
makes 20 to 100 of them, and the original gave 32 to 146.
