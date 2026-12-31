/* Readable-layer structs, constants, and symbol bridges for overlay ov017
 * (StoryEvent — Visual Novel story events, DSCSE portraits/effects, dialogue UI, and BASIC script VM).
 */
#ifndef PSZ_OV017_H
#define PSZ_OV017_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void *volatile Ov17VPtr;
typedef void (*StoryVramToggleFn)(void);
typedef void (*StoryVramLoadFn)(const void *, unsigned int, unsigned int);

/* ---- Established ARM9 symbol bridges (proven by exact address) ---- */
#define MI_SendGXCommand                    FUN_01ff8138
#define crt_memcpy                          FUN_020014d4
#define Mem_FillZeroBytes                   FUN_02001540
#define crt_snprintf                        FUN_020038ec
#define G10_StrLen                          FUN_02003c70
#define Upper5_StrNCpy                      FUN_02003d54
#define crt_strncat                         FUN_02003dd4
#define G10_StrCmp                          FUN_02003e24
#define MSL_StrNCmp                         FUN_02003f38
#define crt_register_atexit                 FUN_0200c594
#define FbMem_ZeroBytes                     FUN_0200c938
#define GameStateManager_GetInstance        FUN_0200d16c
#define GameStateManager_RequestTransition  FUN_0200d3a4
#define NNS_G3dGeFlushBuffer                FUN_0201c8a0
#define BattleItemEntry_Clear               FUN_0203955c
#define G3_LoadMtx44                        FUN_0205e534
#define MI_CpuCopyFast                      FUN_020655d8
#define OS_SetIrqMask                       FUN_02065dd4
#define DC_FlushAll                         FUN_020673a0
#define DC_StoreRange                       FUN_020673f0
#define OS_GetTick                          FUN_02067e0c
#define OS_WaitVBlankIntr                   FUN_02068450
#define QuestStory_GetActiveQuestId         FUN_02078348
#define G8MissionBits_CanSet                FUN_02078620
#define QuestTransition_MarkReady           FUN_02079370
#define QuestTransition_SetDestSlotA        FUN_02079388
#define QuestTransition_SetNextQuest        FUN_020793bc
#define QuestTransition_SetDestSlotB        FUN_020793c8
#define G10_ItemSetStackCount               FUN_02084a1c
#define G8NetMode_IsMultiplayer             FUN_02084bf8
#define EquipBag_GetInstance                FUN_02086e3c
#define SaveMgr_GetActiveRecord             FUN_020870c4
#define SaveSlot_CopySummaryRecord          FUN_020870e8
#define SaveMgr_StartSlotRead               FUN_02087254
#define ResourceTable_LookupEntry           FUN_0208efa8
#define Gp2_MsgMgrGetInstance               FUN_0208f068
#define G10_ItemSetWeaponAttr               FUN_020944ac
#define G10_ItemSetArmorAttr                FUN_02094520
#define G10_AiMgrGetInstance                FUN_02096488
#define NpcPartyMgr_CollectPendingIds       FUN_02096958
#define BagInventory_CalcAddRoom            FUN_020b00e8
#define G8Inventory_AddItem                 FUN_020b028c
#define ItemBag_CountOccupied               FUN_020b0494
#define File_LoadSync                       FUN_020ba374
#define Rel_ResolveTable                    FUN_020ba440
#define psz_new                             FUN_020ba894
#define psz_delete                          FUN_020ba8ac
#define psz_alloc_array_aligned             FUN_020ba8bc
#define psz_delete_array                    FUN_020ba8c4
#define Pad_GetRepeatMask                   FUN_020bbf54
#define SoundMgr_PopMainHeapLevel           FUN_020c183c
#define SoundMgr_PopSubHeapLevel            FUN_020c189c
#define SoundMgr_PlayBgm                    FUN_020c18d8
#define StageAudio_PlayCue                  FUN_020c193c
#define SoundMgr_StopBgm                    FUN_020c1988
#define AudioMgr_SetTrackParam              FUN_020c1a78
#define SoundMgr_LoadSeq                    FUN_020c1aac
#define AudioMgr_PlayStreamSlot             FUN_020c1d7c
#define ScreenFade_Start                    FUN_020c2d94
#define TextLayer_DrawControlStr            FUN_020c3788
#define TextBoxCanvas_ClearSurface          FUN_020c38f0
#define PSZ_StrCatControl1                  FUN_020c3ec4
#define PSZ_StrCopyPadControl1              FUN_020c3f00
#define PSZ_StrNCmp                         FUN_020c3f34
#define PSZ_StrNLen                         FUN_020c3f6c
#define PSZ_Str16_Init                      FUN_020c4434
#define TextTag_CopyNarrow                  FUN_020c4450

/* ---- Established ARM9 global data bridges ---- */
#define g_StoryEvent_CpuCopyFastSym         DAT_020655d8
#define g_StoryEvent_FxSinCosTable          data_020ed83c
#define g_StoryEvent_GxDefaultDmaNo         DAT_020f96e4
#define g_StoryEvent_NetModeState           DAT_0211a51c
#define g_StoryEvent_RngState               DAT_0211c844

/* ---- ov017 DSCSE sprite & animation engine bridges ---- */
#define StorySpritePool_ClearAll            FUN_overlay_17__0211e640
#define StorySpritePool_GetRenderLayer      FUN_overlay_17__0211e69c
#define StorySpritePool_LoadEntry           FUN_overlay_17__0211e6a8
#define StorySpritePool_DestroyEntry        FUN_overlay_17__0211e784
#define StorySpritePool_GetEntry            FUN_overlay_17__0211e7a8
#define StorySprite_ReloadTexPltt           FUN_overlay_17__0211e7bc
#define StorySprite_Ctor                    FUN_overlay_17__0211e828
#define StorySprite_Dtor                    FUN_overlay_17__0211e848
#define StorySprite_DeletingDtor            FUN_overlay_17__0211e874
#define StorySprite_LoadAssetFile           FUN_overlay_17__0211e8a8
#define StorySprite_FreeAssetFile           FUN_overlay_17__0211e8c4
#define StorySprite_SelectScene             FUN_overlay_17__0211e8dc
#define StorySprite_SetAnimTrack            FUN_overlay_17__0211e928
#define StorySprite_SetNodeHidden           FUN_overlay_17__0211e95c
#define StorySprite_SetNodePos              FUN_overlay_17__0211e984
#define StorySprite_SetNodeColor            FUN_overlay_17__0211e998
#define StorySprite_FindNode                FUN_overlay_17__0211e9a8
#define StorySprite_FindNodeRecursive       FUN_overlay_17__0211e9d8
#define StorySprite_InitIdentityMtx         FUN_overlay_17__0211ea08
#define StorySprite_PushMtx                 FUN_overlay_17__0211ea4c
#define StorySprite_TranslateMtx            FUN_overlay_17__0211ea68
#define StorySprite_RotateMtx               FUN_overlay_17__0211eae0
#define StorySprite_ScaleMtx                FUN_overlay_17__0211ecb4
#define StorySprite_MulRgba8888             FUN_overlay_17__0211edc0
#define StorySprite_LerpRgb555              FUN_overlay_17__0211ee08
#define StorySprite_EvalScalarKeys          FUN_overlay_17__0211ee7c
#define StorySprite_EvalRgb555Keys          FUN_overlay_17__0211ef20
#define StorySprite_EvalRgba8888Keys        FUN_overlay_17__0211efc0
#define StorySprite_ApplyUvKey              FUN_overlay_17__0211f0f0
#define StorySprite_EvalUvKeys              FUN_overlay_17__0211f124
#define StorySprite_EvalNodeTree            FUN_overlay_17__0211f288
#define StorySprite_EvalScene               FUN_overlay_17__0211f6cc
#define StorySprite_CopyQuadList            FUN_overlay_17__0211f720
#define StorySprite_BuildSceneQuads         FUN_overlay_17__0211f748
#define StorySprite_InitGxCmdTemplates      FUN_overlay_17__0211f768
#define StorySprite_RelocNodeTree           FUN_overlay_17__0211f794
#define StorySprite_RelocPartTable          FUN_overlay_17__0211f7d0
#define StorySprite_RelocAnimTracks         FUN_overlay_17__0211f860
#define StorySprite_RelocScene              FUN_overlay_17__0211f8ac
#define StorySprite_RelocDscse              FUN_overlay_17__0211f8fc
#define StorySprite_SetupOrthoGx            FUN_overlay_17__0211f91c
#define StorySprite_BeginVramTransfer       FUN_overlay_17__0211f958
#define StorySprite_EndVramTransfer         FUN_overlay_17__0211f96c
#define StorySprite_DispatchVramLoad        FUN_overlay_17__0211f980
#define StorySprite_UploadVramChunked       FUN_overlay_17__0211f9a0
#define StorySprite_SetDscseData            FUN_overlay_17__0211fa34
#define StorySprite_UploadTexture           FUN_overlay_17__0211fa3c
#define StorySprite_UploadPalette           FUN_overlay_17__0211fa74
#define StorySpriteBase_Ctor                FUN_overlay_17__0211faac
#define StorySpriteBase_DeletingDtor        FUN_overlay_17__0211fb50
#define StorySpriteBase_Dtor                FUN_overlay_17__0211fb5c
#define StorySprite_FinalizeLoad            FUN_overlay_17__0211fb60
#define StorySprite_Render                  FUN_overlay_17__0211fbb0
#define StorySprite_AdvanceFrame            FUN_overlay_17__0211fc64

/* ---- ov017 background, event CG, & portrait bridges ---- */
#define StoryBg_LoadBackground              FUN_overlay_17__0211fd40
#define StoryBg_QueueBackground             FUN_overlay_17__0211fdf0
#define StoryBg_ClearBackground             FUN_overlay_17__0211fdfc
#define StoryBg_LoadEventPicture            FUN_overlay_17__0211fe18
#define StoryBg_StartEventScroll            FUN_overlay_17__0211ff2c
#define StoryBg_QueueEventPicture           FUN_overlay_17__0211ff64
#define StoryBg_ClearEventPicture           FUN_overlay_17__0211ff70
#define StoryPortrait_ShowCharacter         FUN_overlay_17__021202e4
#define StoryPortrait_HideCharacter         FUN_overlay_17__021204a8
#define StoryPortrait_SetPosition           FUN_overlay_17__02120520
#define StoryPortrait_SetFace               FUN_overlay_17__021205c0

/* ---- ov017 StoryEventMgr, effects, & stage title bridges ---- */
#define StoryEventMgr_GetInstance           FUN_overlay_17__02120980
#define StoryEventMgr_Ctor                  FUN_overlay_17__02120c9c
#define StoryEventMgr_ShowMessage           FUN_overlay_17__02120d48
#define StoryEventMgr_ClearMessage          FUN_overlay_17__02120d6c
#define StoryEventMgr_ShowSelect            FUN_overlay_17__02120d88
#define StoryEventMgr_GetSelectResult       FUN_overlay_17__02120da4
#define StoryEventMgr_OpenWindow            FUN_overlay_17__02120dc8
#define StoryEventMgr_CloseWindow           FUN_overlay_17__02120dd8
#define StoryEventMgr_SetBackground         FUN_overlay_17__02120de8
#define StoryEventMgr_DeleteBackground      FUN_overlay_17__02120e04
#define StoryEventMgr_SetEventPicture       FUN_overlay_17__02120e14
#define StoryEventMgr_DeleteEventPicture    FUN_overlay_17__02120e30
#define StoryEventMgr_ScrollEventPicture    FUN_overlay_17__02120e40
#define StoryEventMgr_SetCharacter          FUN_overlay_17__02120e50
#define StoryEventMgr_DeleteCharacter       FUN_overlay_17__02120e78
#define StoryEventMgr_SetCharacterPos       FUN_overlay_17__02120e94
#define StoryEventMgr_SetCharacterFace      FUN_overlay_17__02120ea4
#define StoryEventMgr_StartFilter           FUN_overlay_17__02120eb4
#define StoryEventMgr_EndFilter             FUN_overlay_17__02120ec4
#define StoryEventMgr_StartQuake            FUN_overlay_17__02120ed8
#define StoryEventMgr_PlayThunder           FUN_overlay_17__02120f58
#define StoryEventMgr_WriteSaveWork         FUN_overlay_17__02120f68
#define StoryEventMgr_GetBagFreeSlots       FUN_overlay_17__02120f90
#define StoryEventMgr_CanAddRewardItem      FUN_overlay_17__02120fa4
#define StoryEventMgr_GiveRewardItem        FUN_overlay_17__02121050
#define StoryEventMgr_PlaySe                FUN_overlay_17__021211ac
#define StoryEventMgr_PlayBgm               FUN_overlay_17__021211e8
#define StoryEventMgr_StopBgm               FUN_overlay_17__02121208
#define StoryEventMgr_PlayLoopSe            FUN_overlay_17__02121214
#define StoryEventMgr_StopLoopSe            FUN_overlay_17__0212125c
#define StoryEffect_GetDirOffsetX           FUN_overlay_17__02121264
#define StoryEffect_ClearAll                FUN_overlay_17__0212128c
#define StoryEffect_StartSnow               FUN_overlay_17__0212136c
#define StoryEffect_EndSnow                 FUN_overlay_17__021213c0
#define StoryEffect_PlaySnowBall            FUN_overlay_17__021213d4
#define StoryEffect_PlayThunder             FUN_overlay_17__02121438
#define StoryStageTitle_Show                FUN_overlay_17__0212150c

/* ---- ov017 dialogue window & message tag expander bridges ---- */
#define StoryDialog_SetMessage              FUN_overlay_17__02121aac
#define StoryDialog_ClearMessage            FUN_overlay_17__02121b48
#define StoryDialog_SetSelect               FUN_overlay_17__02121b80
#define StoryDialog_StartFilter             FUN_overlay_17__02121ca4
#define StoryDialog_EndFilter               FUN_overlay_17__02121cd8
#define StoryDialog_OpenWindow              FUN_overlay_17__02121d2c
#define StoryDialog_CloseWindow             FUN_overlay_17__02121d68
#define StoryDialog_LoadNextPage            FUN_overlay_17__02121f00
#define StoryDialog_LookupSpeakerName       FUN_overlay_17__0212239c
#define StoryDialog_LookupMessageText       FUN_overlay_17__021223cc
#define StoryDialog_FormatPageText          FUN_overlay_17__021223f4
#define StoryDialog_ExpandTag               FUN_overlay_17__021224d4

/* ---- ov017 BASIC StoryScript VM bridges ---- */
#define StoryScript_IsAlpha                 FUN_overlay_17__02122728
#define StoryScript_ToUpper                 FUN_overlay_17__02122754
#define StoryScript_ReportError             FUN_overlay_17__02122770
#define StoryScript_AppendOutput            FUN_overlay_17__021227e0
#define StoryScript_NextToken               FUN_overlay_17__02122828
#define StoryScript_SeekCursor              FUN_overlay_17__02122c0c
#define StoryScript_ResolveVariable         FUN_overlay_17__02122c28
#define StoryScript_ParsePrimary            FUN_overlay_17__02122d18
#define StoryScript_ParseUnary              FUN_overlay_17__02122dd8
#define StoryScript_ParseMulDiv             FUN_overlay_17__02122e3c
#define StoryScript_ParseAddSub             FUN_overlay_17__02122ec4
#define StoryScript_ParseCompare            FUN_overlay_17__02122f14
#define StoryScript_ParseLogicalNot         FUN_overlay_17__0212301c
#define StoryScript_ParseExpression         FUN_overlay_17__02123068
#define StoryScript_ExecStatement           FUN_overlay_17__021230f0
#define StoryScript_RunFromCursor           FUN_overlay_17__02123788
#define StoryScript_Dtor                    FUN_overlay_17__02123bd8
#define StoryScript_DeletingDtor            FUN_overlay_17__02123c18
#define StoryScript_Resume                  FUN_overlay_17__02123d30
#define StoryScript_SetWaitFrames           FUN_overlay_17__02123d58
#define StoryScript_AdjustPauseLock         FUN_overlay_17__02123d6c
#define StoryScript_PushInt                 FUN_overlay_17__02123df4
#define StoryScript_PushFloat               FUN_overlay_17__02123e28
#define StoryScript_PushString              FUN_overlay_17__02123e68
#define StoryScript_PopInt                  FUN_overlay_17__02123eec
#define StoryScript_PopFloat                FUN_overlay_17__02123f20
#define StoryScript_PopString               FUN_overlay_17__02123f6c
#define StoryScriptStack_Dtor               FUN_overlay_17__021240a8
#define StoryScriptSymTable_DeletingDtor    FUN_overlay_17__02124120
#define StoryScriptSymTable_Dtor            FUN_overlay_17__0212412c
#define StoryScriptSymTable_FindOrInsert    FUN_overlay_17__02124194
#define StoryScriptSymTable_Find            FUN_overlay_17__02124200
#define StoryScriptSymTable_HashKey         FUN_overlay_17__02124254

/* ---- ov017 script native command handlers & static init bridges ---- */
#define StoryCmd_Rnd                        FUN_overlay_17__02124288
#define StoryCmd_Input                      FUN_overlay_17__021242cc
#define StoryCmd_CallEvent                  FUN_overlay_17__021242e8
#define StoryCmd_SetMessage                 FUN_overlay_17__02124314
#define StoryCmd_SetMessageNoDelete         FUN_overlay_17__0212434c
#define StoryCmd_SetMessageNoSkip           FUN_overlay_17__02124388
#define StoryCmd_SetSelect                  FUN_overlay_17__021243d4
#define StoryCmd_GetSelect                  FUN_overlay_17__02124430
#define StoryCmd_OpenWindow                 FUN_overlay_17__02124448
#define StoryCmd_CloseWindow                FUN_overlay_17__02124470
#define StoryCmd_Wait                       FUN_overlay_17__02124498
#define StoryCmd_GetQuestID                 FUN_overlay_17__021244ac
#define StoryCmd_GoToEnding                 FUN_overlay_17__02124504
#define StoryCmd_WriteSaveWork              FUN_overlay_17__02124530
#define StoryCmd_IsOnline                   FUN_overlay_17__02124548
#define StoryCmd_SetCharaSaveWork           FUN_overlay_17__0212458c
#define StoryCmd_GetCharaSaveFlag           FUN_overlay_17__021245b8
#define StoryCmd_SetCharacterNoFade         FUN_overlay_17__02124758
#define StoryCmd_SetCharacterNoWait         FUN_overlay_17__02124790
#define StoryCmd_DeleteCharacter            FUN_overlay_17__021247c8
#define StoryCmd_DeleteCharacterNoFade      FUN_overlay_17__021247e8
#define StoryCmd_SetCharacterPos            FUN_overlay_17__02124818
#define StoryCmd_SetCharacterFace           FUN_overlay_17__02124838
#define StoryCmd_SetBackground              FUN_overlay_17__02124858
#define StoryCmd_ChangeBackground           FUN_overlay_17__02124870
#define StoryCmd_DeleteBackground           FUN_overlay_17__02124890
#define StoryCmd_SetEventPicture            FUN_overlay_17__0212489c
#define StoryCmd_ScrollEventPicture         FUN_overlay_17__021248b4
#define StoryCmd_ChangeEventPicture         FUN_overlay_17__021248e8
#define StoryCmd_DeleteEventPicture         FUN_overlay_17__02124908
#define StoryCmd_FadeIn                     FUN_overlay_17__02124914
#define StoryCmd_FadeOut                    FUN_overlay_17__02124938
#define StoryCmd_FadeInMain                 FUN_overlay_17__0212495c
#define StoryCmd_FadeOutMain                FUN_overlay_17__02124980
#define StoryCmd_StartFilter                FUN_overlay_17__021249a4
#define StoryCmd_EndFilter                  FUN_overlay_17__021249e8
#define StoryCmd_StartQuake                 FUN_overlay_17__021249f4
#define StoryCmd_PlayThunder                FUN_overlay_17__02124a84
#define StoryCmd_IsExistAPC                 FUN_overlay_17__02124ab8
#define StoryCmd_PlaySe                     FUN_overlay_17__02124b2c
#define StoryCmd_PlayBGM                    FUN_overlay_17__02124b60
#define StoryCmd_StopBGM                    FUN_overlay_17__02124b74
#define StoryCmd_PlayLoopSe                 FUN_overlay_17__02124b84
#define StoryCmd_StopLoopSe                 FUN_overlay_17__02124bb8
#define StoryCmd_PlayMovie                  FUN_overlay_17__02124bc4
#define StoryCmd_GetPlayerRace              FUN_overlay_17__02124c2c
#define StoryCmd_GetPlayerJob               FUN_overlay_17__02124c48
#define StoryCmd_CheckItemEmpty             FUN_overlay_17__02124c64
#define StoryCmd_CheckCountableItemEmpty    FUN_overlay_17__02124c7c
#define StoryCmd_GiveItem                   FUN_overlay_17__02124ca4
#define StoryEventMgr_StaticInit            FUN_overlay_17__02124f64

/* ---- ov017 global data bridges ---- */
#define g_StoryEventMgr_DtorThumb           DAT_overlay_17__02120cd1
#define g_StorySprite_IdentityMtx           DAT_overlay_17__02124cc8
#define g_StorySprite_OrthoProjMtx          DAT_overlay_17__02124d00
#define g_StorySprite_VramLoadFnTable       DAT_overlay_17__02124d40
#define g_StorySprite_VramBeginFnTable      DAT_overlay_17__02124d84
#define g_StorySprite_VramEndFnTable        DAT_overlay_17__02124dc8
#define g_StoryBg_EventPicLayoutTable       DAT_overlay_17__02124e0c
#define g_StoryPortrait_VramSlotTable       DAT_overlay_17__02124ec4
#define g_StoryDialog_NewlineSep            DAT_overlay_17__02124ed8
#define g_StorySprite_Vtable                DAT_overlay_17__02124fa8
#define g_StorySpriteBase_Vtable            DAT_overlay_17__02124fb8
#define g_StoryBg_AssetPathTable            DAT_overlay_17__02124fc0
#define g_StoryPortrait_AssetPathTable      DAT_overlay_17__0212505c
#define g_StoryEvent_RewardListPaths        DAT_overlay_17__021250bc
#define g_StoryEffect_AssetPathTable        DAT_overlay_17__021251f8
#define g_StoryStageTitle_AssetPaths        DAT_overlay_17__02125360
#define g_StoryDialog_TagStringTable        DAT_overlay_17__021253dc
#define g_StoryDialog_TagNameTable          DAT_overlay_17__021253f4
#define g_StoryScript_Vtable                DAT_overlay_17__02125d10
#define g_StoryScriptSymTable_Vtable        DAT_overlay_17__02125d24
#define g_StoryScript_BuiltinTable          DAT_overlay_17__02125ff8
#define g_StoryScript_ErrLineFmt            DAT_overlay_17__02126624
#define g_StoryScript_ErrFuncNotFoundLex    DAT_overlay_17__02126638
#define g_StoryScript_ErrStrTooLong         DAT_overlay_17__02126650
#define g_StoryScript_ErrMissingQuote       DAT_overlay_17__02126668
#define g_StoryScript_StrLParen             DAT_overlay_17__02126680
#define g_StoryScript_FmtIntVar             DAT_overlay_17__02126684
#define g_StoryScript_StrComma              DAT_overlay_17__02126688
#define g_StoryScript_ErrMissingRParenVar   DAT_overlay_17__0212668c
#define g_StoryScript_StrRParen             DAT_overlay_17__021266a4
#define g_StoryScript_ErrMissingRParenExpr  DAT_overlay_17__021266a8
#define g_StoryScript_ErrSyntaxPrimary      DAT_overlay_17__021266c0
#define g_StoryScript_ErrSyntaxDivZero      DAT_overlay_17__021266d8
#define g_StoryScript_FmtStrPrint           DAT_overlay_17__021266f0
#define g_StoryScript_FmtIntPrint           DAT_overlay_17__021266f4
#define g_StoryScript_ErrMissingThen        DAT_overlay_17__021266f8
#define g_StoryScript_ErrMissingLabelGoto   DAT_overlay_17__02126714
#define g_StoryScript_StrColonGoto          DAT_overlay_17__02126730
#define g_StoryScript_FmtGosubKeyPush       DAT_overlay_17__02126734
#define g_StoryScript_ErrMissingLabelGosub  DAT_overlay_17__0212673c
#define g_StoryScript_StrColonGosub         DAT_overlay_17__02126758
#define g_StoryScript_ErrReturnNoGosub      DAT_overlay_17__0212675c
#define g_StoryScript_FmtGosubKeyPop        DAT_overlay_17__02126784
#define g_StoryScript_FmtForKeyPush         DAT_overlay_17__0212678c
#define g_StoryScript_ErrMissingVarFor      DAT_overlay_17__02126794
#define g_StoryScript_ErrMissingEqFor       DAT_overlay_17__021267b0
#define g_StoryScript_ErrMissingToFor       DAT_overlay_17__021267c8
#define g_StoryScript_ErrNextNoFor          DAT_overlay_17__021267e0
#define g_StoryScript_FmtForKeyPop          DAT_overlay_17__02126804
#define g_StoryScript_ErrBadNextParam       DAT_overlay_17__0212680c
#define g_StoryScript_FmtWhileKeyPush       DAT_overlay_17__02126824
#define g_StoryScript_ErrWendNoWhile        DAT_overlay_17__0212682c
#define g_StoryScript_FmtWhileKeyPop        DAT_overlay_17__02126854
#define g_StoryScript_ErrMissingEqAssign    DAT_overlay_17__0212685c
#define g_StoryScript_ErrFuncNotFoundCall   DAT_overlay_17__02126874
#define g_StoryScript_ErrMissingLParenCall  DAT_overlay_17__0212688c
#define g_StoryScript_ErrMissingRParenCall  DAT_overlay_17__021268a4
#define g_StoryScript_ErrMissingStmtSep     DAT_overlay_17__021268bc
#define g_StoryScriptStack_Vtable           DAT_overlay_17__021269ac
#define g_StoryScript_ErrIntStackOverflow   DAT_overlay_17__021269b8
#define g_StoryScript_ErrFloatStackOverflow DAT_overlay_17__021269e0
#define g_StoryScript_ErrStrStackOverflow   DAT_overlay_17__02126a08
#define g_StoryScript_ErrIntStackUnderflow  DAT_overlay_17__02126a30
#define g_StoryScript_ErrFloatStackUnderflow DAT_overlay_17__02126a58
#define g_StoryScript_ErrStrStackUnderflow  DAT_overlay_17__02126a80
#define g_StorySprite_RenderState           DAT_overlay_17__02126ac0
#define g_StorySprite_SlotTable             DAT_overlay_17__02126ac8
#define g_StoryEventMgr_AtExitNode          DAT_overlay_17__02126b48
#define g_StoryEventMgr_Instance            DAT_overlay_17__02126b54
#define g_StoryDialog_TagTableInitGuard     DAT_overlay_17__02126bac

/* ---- Codegen-neutral helpers & constants ---- */
#define OV17_GX_CMD_REGS                    OV_REG_U32_PTR(0x04000440u)
#define OV17_GX_CMD_WORDS                   ((unsigned int *)0x04000440u)
#define OV17_VPTR_VOLATILE_AT(p, off)       (*(Ov17VPtr *)((char *)(p) + (off)))
#define OV17_VOLATILE_U32_BARRIER(v)        ((unsigned int)(OvVu32)(v))
#define OV17_VU32_SLOT(arr, idx)            (((OvVu32 *)(arr))[(idx)])
#define OV17_VU32_REF(sym)                  (*(OvVu32 *)&(sym))
#define OV17_U32_SLOT(arr, idx)             (((unsigned int *)(arr))[(idx)])
#define OV17_S32_SLOT(arr, idx)             (((int *)(arr))[(idx)])
#define OV17_S8_OFF(p, off)                 (*(signed char *)((p) + (off)))
#define OV17_S32_OFF(p, off)                (*(int *)((p) + (off)))
#define OV17_U32_OFF(p, off)                (*(unsigned int *)((p) + (off)))
#define OV17_VPTR_OFF(p, off)               (*(void **)((p) + (off)))
#define OV17_CCPTR_OFF(p, off)              (*(const char **)((p) + (off)))
#define OV17_CCPTR_ADDR_OFF(p, off)         ((const char **)((p) + (off)))
#define OV17_RAW_OFF(p, off)                ((p) + (off))
#define OV17_RAW_OFF2(p, a, b)              ((p) + (a) + (b))
#define OV17_S32_OFF2(p, a, b)              (*(int *)((p) + (a) + (b)))
#define OV17_VPTR_OFF2(p, a, b)             (*(void **)((char *)(p) + (a) + (b)))
#define OV17_U32_OFF2(p, a, b)              (*(unsigned int *)((char *)(p) + (a) + (b)))
#define OV17_CSTR_OFF(p, off)               ((char *)(p) + (off))
#define OV17_CPTR_AT(p, off)                (*(char **)((char *)(p) + (off)))
#define OV17_CCPTR_AT(p, off)               (*(const char **)((char *)(p) + (off)))
#define OV17_S8PTR_AT(p, off)               (*(signed char **)((char *)(p) + (off)))
#define OV17_U32PTR_AT(p, off)              (*(unsigned int **)((char *)(p) + (off)))
#define OV17_S32PTR_AT(p, off)              (*(int **)((char *)(p) + (off)))
#define OV17_CCHAR_PTR(v)                   ((const char *)(v))
#define OV17_CONST_S8PTR(v)                 ((const signed char *)(v))
#define OV17_S8PTR(v)                       ((signed char *)(v))
#define OV17_U32PTR(v)                      ((unsigned int *)(v))
#define OV17_S32PTR(v)                      ((int *)(v))
#define OV17_U16PTR(v)                      ((unsigned short *)(v))
#define OV17_CONST_U32PTR(v)                ((const unsigned int *)(v))
#define OV17_S32_DEREF(p)                   (*(int *)(p))
#define OV17_U32_DEREF(p)                   (*(unsigned int *)(p))
#define OV17_U16_DEREF(p)                   (*(unsigned short *)(p))
#define OV17_CALL_CPU_COPY_FAST(s, d, n) \
    (((void (*)(const void *, void *, unsigned int))((unsigned int)g_StoryEvent_CpuCopyFastSym + 0u))((s), (d), (n)))
#define OV17_VRAM_BEGIN_FN(idx) \
    (((StoryVramToggleFn *)((unsigned int)g_StorySprite_VramBeginFnTable + 0u))[(idx)])
#define OV17_VRAM_END_FN(idx) \
    (((StoryVramToggleFn *)g_StorySprite_VramEndFnTable)[(idx)])
#define OV17_VRAM_LOAD_FN(idx) \
    (((StoryVramLoadFn *)g_StorySprite_VramLoadFnTable)[(idx)])

enum StoryScriptCmpBool {
    STORY_CMP_FALSE = 0,
    STORY_CMP_TRUE  = 1
};

#define OV17_CMP_BOOL(expr) \
    ((((expr) ? STORY_CMP_TRUE : STORY_CMP_FALSE) != 0) ? 1 : 0)

/* ---- Data structures ---- */
typedef struct StorySpriteHandle StorySpriteHandle;
struct StorySpriteHandle {
    StorySpriteHandle *(**vtable)(StorySpriteHandle *);
};

typedef struct StorySpriteSlotTable {
    StorySpriteHandle *slots[32];
} StorySpriteSlotTable;

typedef struct StorySpriteSceneTable {
    void *header;
    void *scenes[32];
} StorySpriteSceneTable;

typedef struct StorySpriteNode {
    struct StorySpriteNode *child;
    struct StorySpriteNode *next;
    int                     pos_x;
    int                     pos_y;
    unsigned short          angle;
    unsigned short          pad_12;
    int                     scale_x;
    int                     scale_y;
    int                     pivot_x;
    int                     pivot_y;
    unsigned int            color;
    unsigned int            flags;
} StorySpriteNode;

typedef struct StorySpriteNodeLink {
    struct StorySpriteNodeLink *child;
    struct StorySpriteNodeLink *next;
} StorySpriteNodeLink;

typedef struct StorySpriteMtx24 {
    int words[6];
} StorySpriteMtx24;

typedef struct StorySpriteMtx16 {
    int words[4];
} StorySpriteMtx16;

typedef struct StorySpriteMtx {
    StorySpriteMtx24 affine;
    StorySpriteMtx16 rot_part;
    StorySpriteMtx16 scale_part;
} StorySpriteMtx;

typedef struct StoryKeyScalar {
    unsigned short interp : 1;
    unsigned short frame : 15;
    short          value;
} StoryKeyScalar;

typedef struct StoryKeyRgb555 {
    unsigned short interp : 1;
    unsigned short frame : 15;
    unsigned short value;
} StoryKeyRgb555;

typedef struct StoryKeyRgba8888 {
    unsigned short interp : 1;
    unsigned short frame : 15;
    unsigned short pad_02;
    unsigned int   value;
} StoryKeyRgba8888;

typedef struct StoryKeyUv {
    unsigned short interp : 1;
    unsigned short frame : 15;
    unsigned short pad_02;
    int            tex_image_param;
    int            pltt_base;
    short          u_min;
    short          v_min;
    short          u_max;
    short          v_max;
} StoryKeyUv;

typedef struct StoryGxQuadTemplate {
    unsigned int words[40];
} StoryGxQuadTemplate;

typedef struct StoryDscsePartQuad {
    unsigned int  tex_image_param;
    unsigned int  pltt_base;
    unsigned char rest[0x64];
} StoryDscsePartQuad;

typedef struct StoryDscsePartGroup {
    unsigned int  quad_count;
    char         *node_tree_off;
    char         *quad_list_off;
} StoryDscsePartGroup;

typedef struct StoryVramTransfer {
    unsigned int kind;
    unsigned int destination;
    unsigned int source;
    unsigned int count;
    unsigned int extra;
} StoryVramTransfer;

typedef struct StoryBgPathPair {
    char pltt_path[32];
    char tex_path[32];
} StoryBgPathPair;

typedef struct StoryPortraitVramPair {
    unsigned int slot_addr[2];
} StoryPortraitVramPair;

typedef struct StoryPortraitVramConfig {
    unsigned int          reserved_00;
    StoryPortraitVramPair tex_vram;
    StoryPortraitVramPair pltt_vram;
} StoryPortraitVramConfig;

typedef struct StoryPortraitEntry {
    int active;
    int main_sprite_id;
    int crossfade_sprite_id;
    int pos_slot;
    int face_id;
    int prev_pos_slot;
    int reserved_18;
    int alpha;
    int reserved_20;
    int state;
} StoryPortraitEntry;

typedef struct StoryPortraitMgr {
    int                reserved_00;
    StoryPortraitEntry entries[33];
    int                active_slots[2];
} StoryPortraitMgr;

typedef struct StoryRewardRow {
    int cols[12];
} StoryRewardRow;

typedef struct StoryRewardCheckFrame {
    int           needs_new_slot;
    int           file_size;
    unsigned char item[16];
} StoryRewardCheckFrame;

typedef struct StoryNewlineSep {
    unsigned char chars[2];
} StoryNewlineSep;

typedef struct StoryDialogSelectView {
    int          pad_before_sprite[63];
    unsigned int window_sprite_id;
    int          pad_sprite_meta;
    int          dialog_mode;
    int          pad_before_select[75];
    int          select_active;
    int          option_count;
    int          selected_index;
    int          pad_select_mid;
    int          select_dirty;
    int          pad_before_buf;
    char         option_text_buf[256];
    int          option_y_offset;
    int          option_msg_ids[6];
} StoryDialogSelectView;

typedef struct StoryScriptSymEntry {
    char name[32];
    int  data[2];
} StoryScriptSymEntry;

typedef struct StoryScriptSymTable {
    int                 vtable_pad;
    StoryScriptSymEntry entries[1000];
} StoryScriptSymTable;

typedef struct StoryScriptBuiltin {
    const char *name;
    void      (*callback)(void *);
    signed char arg_types[8];
    signed char result_type;
    signed char pad_11[3];
} StoryScriptBuiltin;

typedef struct StoryScriptErrorView {
    unsigned char pad_head[0x9d14];
    signed char  *script_base;
    signed char  *cursor;
    unsigned char pad_mid[0x28];
    char          err_buf[1024];
} StoryScriptErrorView;

typedef struct StoryScriptOutView {
    char pad_head[0xa144];
    char output_buf[256];
} StoryScriptOutView;

typedef struct StoryScriptAddSubView {
    char                 pad_head[0x9d3c];
    signed char          token;
    char                 pad_mid[3];
    OvVu32               token_value;
} StoryScriptAddSubView;

typedef struct StoryScriptPauseView {
    unsigned char pad_head[0x9d24];
    int           pause_lock;
} StoryScriptPauseView;

/* ---- Global data declarations ---- */
extern unsigned char              g_StoryEvent_CpuCopyFastSym[];
extern const short                g_StoryEvent_FxSinCosTable[];
extern unsigned char              g_StoryEvent_GxDefaultDmaNo[];
extern unsigned char              g_StoryEvent_NetModeState[];
extern unsigned long long         g_StoryEvent_RngState[3];

extern char                       g_StoryEventMgr_DtorThumb[];
extern const StorySpriteMtx       g_StorySprite_IdentityMtx;
extern unsigned char              g_StorySprite_OrthoProjMtx[];
extern char                       g_StorySprite_VramLoadFnTable[];
extern unsigned char              g_StorySprite_VramBeginFnTable[];
extern char                       g_StorySprite_VramEndFnTable[];
extern const int                  g_StoryBg_EventPicLayoutTable[];
extern const StoryPortraitVramConfig g_StoryPortrait_VramSlotTable;
extern const StoryNewlineSep      g_StoryDialog_NewlineSep;
extern unsigned char              g_StorySprite_Vtable[];
extern unsigned char              g_StorySpriteBase_Vtable[];
extern const char                *g_StoryBg_AssetPathTable[];
extern const char                *g_StoryPortrait_AssetPathTable[];
extern const char                *g_StoryEvent_RewardListPaths[];
extern int                        g_StoryEffect_AssetPathTable[];
extern int                        g_StoryStageTitle_AssetPaths[];
extern unsigned int               g_StoryDialog_TagStringTable[];
extern const char                *g_StoryDialog_TagNameTable[];
extern unsigned char              g_StoryScript_Vtable[];
extern unsigned char              g_StoryScriptSymTable_Vtable[];
extern const StoryScriptBuiltin   g_StoryScript_BuiltinTable[];
extern const char                 g_StoryScript_ErrLineFmt[];
extern const char                 g_StoryScript_ErrFuncNotFoundLex[];
extern const char                 g_StoryScript_ErrStrTooLong[];
extern const char                 g_StoryScript_ErrMissingQuote[];
extern const char                 g_StoryScript_StrLParen[];
extern const char                 g_StoryScript_FmtIntVar[];
extern const char                 g_StoryScript_StrComma[];
extern const char                 g_StoryScript_ErrMissingRParenVar[];
extern const char                 g_StoryScript_StrRParen[];
extern const char                 g_StoryScript_ErrMissingRParenExpr[];
extern const char                 g_StoryScript_ErrSyntaxPrimary[];
extern const char                 g_StoryScript_ErrSyntaxDivZero[];
extern const char                 g_StoryScript_FmtStrPrint[];
extern const char                 g_StoryScript_FmtIntPrint[];
extern const char                 g_StoryScript_ErrMissingThen[];
extern const char                 g_StoryScript_ErrMissingLabelGoto[];
extern const char                 g_StoryScript_StrColonGoto[];
extern const char                 g_StoryScript_FmtGosubKeyPush[];
extern const char                 g_StoryScript_ErrMissingLabelGosub[];
extern const char                 g_StoryScript_StrColonGosub[];
extern const char                 g_StoryScript_ErrReturnNoGosub[];
extern const char                 g_StoryScript_FmtGosubKeyPop[];
extern const char                 g_StoryScript_FmtForKeyPush[];
extern const char                 g_StoryScript_ErrMissingVarFor[];
extern const char                 g_StoryScript_ErrMissingEqFor[];
extern const char                 g_StoryScript_ErrMissingToFor[];
extern const char                 g_StoryScript_ErrNextNoFor[];
extern const char                 g_StoryScript_FmtForKeyPop[];
extern const char                 g_StoryScript_ErrBadNextParam[];
extern const char                 g_StoryScript_FmtWhileKeyPush[];
extern const char                 g_StoryScript_ErrWendNoWhile[];
extern const char                 g_StoryScript_FmtWhileKeyPop[];
extern const char                 g_StoryScript_ErrMissingEqAssign[];
extern const char                 g_StoryScript_ErrFuncNotFoundCall[];
extern const char                 g_StoryScript_ErrMissingLParenCall[];
extern const char                 g_StoryScript_ErrMissingRParenCall[];
extern const char                 g_StoryScript_ErrMissingStmtSep[];
extern unsigned char              g_StoryScriptStack_Vtable[];
extern const char                 g_StoryScript_ErrIntStackOverflow[];
extern const char                 g_StoryScript_ErrFloatStackOverflow[];
extern const char                 g_StoryScript_ErrStrStackOverflow[];
extern const char                 g_StoryScript_ErrIntStackUnderflow[];
extern const char                 g_StoryScript_ErrFloatStackUnderflow[];
extern const char                 g_StoryScript_ErrStrStackUnderflow[];
extern int                        g_StorySprite_RenderState[];
#ifdef OV17_SLOT_TABLE_TYPED
extern StorySpriteSlotTable       g_StorySprite_SlotTable;
#else
extern void                      *g_StorySprite_SlotTable[];
#endif
extern char                       g_StoryEventMgr_AtExitNode[];
extern char                       g_StoryEventMgr_Instance[];
extern unsigned int               g_StoryDialog_TagTableInitGuard;

/* ---- Extern declarations: ARM9 (with Thumb->ARM interwork pragma where needed) ---- */
#ifdef OV17_THUMB_CALLS_ARM
#pragma thumb off
extern void         Mem_FillZeroBytes(void *, int, unsigned int);
extern int          crt_snprintf(char *, unsigned int, const char *, ...);
extern unsigned int G10_StrLen(const char *);
extern void        *Upper5_StrNCpy(void *, const void *, unsigned int);
extern char        *crt_strncat(char *, const char *, unsigned int);
extern int          MSL_StrNCmp(const void *, const void *, unsigned int);
#pragma thumb on
#else
extern void        *Mem_FillZeroBytes(void *, int, unsigned int);
extern int          crt_snprintf(char *, unsigned int, const char *, ...);
extern unsigned int G10_StrLen(const char *);
extern void        *Upper5_StrNCpy(void *, const void *, unsigned int);
extern char        *crt_strncat(char *, const char *, unsigned int);
extern int          MSL_StrNCmp(const void *, const void *, unsigned int);
#endif

extern void               MI_SendGXCommand(unsigned int, const void *, unsigned int);
extern void              *crt_memcpy(void *, const void *, unsigned int);
extern int                G10_StrCmp(const char *, const char *);
extern void               crt_register_atexit(void *, void *, void *);
extern void               FbMem_ZeroBytes(void *, unsigned int);
extern void              *GameStateManager_GetInstance(void);
extern int                GameStateManager_RequestTransition(void *, int, int);
extern void               NNS_G3dGeFlushBuffer(void);
extern void              *BattleItemEntry_Clear(void *);
extern void               G3_LoadMtx44(const void *);
extern void               MI_CpuCopyFast(const void *, void *, unsigned int);
extern unsigned int       OS_SetIrqMask(unsigned int);
extern void               DC_FlushAll(void);
extern void               DC_StoreRange(unsigned int, unsigned int);
extern unsigned long long OS_GetTick(void);
extern void               OS_WaitVBlankIntr(void);
extern int                QuestStory_GetActiveQuestId(void);
extern int                G8MissionBits_CanSet(void *, int);
extern void               QuestTransition_MarkReady(void);
extern void               QuestTransition_SetDestSlotA(unsigned int);
extern void               QuestTransition_SetNextQuest(int);
extern void               QuestTransition_SetDestSlotB(int);
extern void               G10_ItemSetStackCount(void *, unsigned int);
extern int                G8NetMode_IsMultiplayer(const void *);
extern void              *EquipBag_GetInstance(void);
extern void              *SaveMgr_GetActiveRecord(void *);
extern int                SaveSlot_CopySummaryRecord(void *, void *);
extern int                SaveMgr_StartSlotRead(void *);
extern void              *ResourceTable_LookupEntry(void *, int, int, int);
extern void              *Gp2_MsgMgrGetInstance(void);
extern void               G10_ItemSetWeaponAttr(void *, int, int);
extern void               G10_ItemSetArmorAttr(void *, int, int);
extern void              *G10_AiMgrGetInstance(void);
extern int                NpcPartyMgr_CollectPendingIds(void *, int *);
extern int                BagInventory_CalcAddRoom(void *, void *, int, int *);
extern int                G8Inventory_AddItem(void *, const void *, int);
extern int                ItemBag_CountOccupied(void *);
extern void              *File_LoadSync(const void *, int *, unsigned int);
extern void              *Rel_ResolveTable(void *);
extern void              *psz_new(unsigned int);
extern void               psz_delete(void *);
extern void              *psz_alloc_array_aligned(unsigned int, unsigned int);
extern void               psz_delete_array(void *);
extern unsigned int       Pad_GetRepeatMask(void);
extern void               SoundMgr_PopMainHeapLevel(int);
extern void               SoundMgr_PopSubHeapLevel(int, int);
extern void               SoundMgr_PlayBgm(unsigned int, int);
extern void               StageAudio_PlayCue(int, int, int, int, int);
extern void               SoundMgr_StopBgm(int);
extern void               AudioMgr_SetTrackParam(int, int);
extern void               SoundMgr_LoadSeq(unsigned int, int);
extern void               AudioMgr_PlayStreamSlot(int, int, int, int, int);
extern void               ScreenFade_Start(int, int, int);
extern void               TextLayer_DrawControlStr(void *, void *, int, int, unsigned int);
extern void               TextBoxCanvas_ClearSurface(void *, int);
extern void               PSZ_StrCatControl1(char *, const void *, unsigned int);
extern char              *PSZ_StrCopyPadControl1(char *, const char *, unsigned int);
extern int                PSZ_StrNCmp(const char *, const char *, unsigned int);
extern unsigned int       PSZ_StrNLen(const char *, unsigned int);
extern void              *PSZ_Str16_Init(void *);
extern void              *TextTag_CopyNarrow(void *, const void *);

/* ---- Extern declarations: ov017 internal functions (guarded by OV_SELF_<ADDR8>) ---- */
#ifndef OV_SELF_0211E640
extern void StorySpritePool_ClearAll(void);
#endif
#ifndef OV_SELF_0211E69C
extern unsigned int StorySpritePool_GetRenderLayer(void);
#endif
#ifndef OV_SELF_0211E6A8
extern unsigned int StorySpritePool_LoadEntry(unsigned int, unsigned int, const void *, const void *, const void *, unsigned int);
#endif
#ifndef OV_SELF_0211E784
extern void StorySpritePool_DestroyEntry(unsigned int);
#endif
#ifndef OV_SELF_0211E7A8
extern void *StorySpritePool_GetEntry(unsigned int);
#endif
#ifndef OV_SELF_0211E7BC
extern void StorySprite_ReloadTexPltt(void *, const void *, const void *);
#endif
#ifndef OV_SELF_0211E828
extern void *StorySprite_Ctor(void *);
#endif
#ifndef OV_SELF_0211E848
extern void *StorySprite_Dtor(void *);
#endif
#ifndef OV_SELF_0211E874
extern void *StorySprite_DeletingDtor(void *);
#endif
#ifndef OV_SELF_0211E8A8
extern void StorySprite_LoadAssetFile(void *, const void *, void **, int *);
#endif
#ifndef OV_SELF_0211E8C4
extern void StorySprite_FreeAssetFile(void *, void **);
#endif
#ifndef OV_SELF_0211E8DC
extern void StorySprite_SelectScene(void *, int);
#endif
#ifndef OV_SELF_0211E928
extern void StorySprite_SetAnimTrack(void *, int, int);
#endif
#ifndef OV_SELF_0211E95C
extern void StorySprite_SetNodeHidden(void *, int, int, int);
#endif
#ifndef OV_SELF_0211E984
extern void StorySprite_SetNodePos(void *, int, int, int, int);
#endif
#ifndef OV_SELF_0211E998
extern void StorySprite_SetNodeColor(void *, int, int, int);
#endif
#ifndef OV_SELF_0211E9A8
extern void *StorySprite_FindNode(void *, int, int);
#endif
#ifndef OV_SELF_0211E9D8
extern void *StorySprite_FindNodeRecursive(void *, void *, int *);
#endif
#ifndef OV_SELF_0211EA08
extern void StorySprite_InitIdentityMtx(void *, void *);
#endif
#ifndef OV_SELF_0211EA4C
extern void StorySprite_PushMtx(void *);
#endif
#ifndef OV_SELF_0211EA68
extern void StorySprite_TranslateMtx(void *, int, int);
#endif
#ifndef OV_SELF_0211EAE0
extern void StorySprite_RotateMtx(void *, int, int);
#endif
#ifndef OV_SELF_0211ECB4
extern void StorySprite_ScaleMtx(void *, int, int);
#endif
#ifndef OV_SELF_0211EDC0
extern unsigned int StorySprite_MulRgba8888(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0211EE08
extern unsigned short StorySprite_LerpRgb555(void *, int, int, int, int);
#endif
#ifndef OV_SELF_0211EE7C
extern int StorySprite_EvalScalarKeys(void *, const void *, unsigned int, int);
#endif
#ifndef OV_SELF_0211EF20
extern unsigned short StorySprite_EvalRgb555Keys(void *, const void *, unsigned int, int);
#endif
#ifndef OV_SELF_0211EFC0
extern unsigned int StorySprite_EvalRgba8888Keys(void *, const void *, unsigned int, int);
#endif
#ifndef OV_SELF_0211F0F0
extern void StorySprite_ApplyUvKey(void *, void *, const void *);
#endif
#ifndef OV_SELF_0211F124
extern void StorySprite_EvalUvKeys(void *, void *, const void *, unsigned int, int);
#endif
#ifndef OV_SELF_0211F288
extern void *StorySprite_EvalNodeTree(void *, void *, void *, void *, int, int, int);
#endif
#ifndef OV_SELF_0211F6CC
extern void *StorySprite_EvalScene(void *, void *, void *, unsigned int, int);
#endif
#ifndef OV_SELF_0211F720
extern char *StorySprite_CopyQuadList(void *, char *, void *);
#endif
#ifndef OV_SELF_0211F748
extern void *StorySprite_BuildSceneQuads(void *, void *, void *);
#endif
#ifndef OV_SELF_0211F768
extern void StorySprite_InitGxCmdTemplates(void *, void *, unsigned int);
#endif
#ifndef OV_SELF_0211F794
extern void StorySprite_RelocNodeTree(void *, void *);
#endif
#ifndef OV_SELF_0211F7D0
extern void StorySprite_RelocPartTable(void *, void *);
#endif
#ifndef OV_SELF_0211F860
extern void StorySprite_RelocAnimTracks(void *, void *);
#endif
#ifndef OV_SELF_0211F8AC
extern void StorySprite_RelocScene(void *, void *);
#endif
#ifndef OV_SELF_0211F8FC
extern void StorySprite_RelocDscse(void *, void *);
#endif
#ifndef OV_SELF_0211F91C
extern void StorySprite_SetupOrthoGx(void *);
#endif
#ifndef OV_SELF_0211F958
extern void StorySprite_BeginVramTransfer(void *, unsigned int);
#endif
#ifndef OV_SELF_0211F96C
extern void StorySprite_EndVramTransfer(void *, unsigned int);
#endif
#ifndef OV_SELF_0211F980
extern void StorySprite_DispatchVramLoad(void *, void *);
#endif
#ifndef OV_SELF_0211F9A0
extern unsigned int StorySprite_UploadVramChunked(void *, const void *);
#endif
#ifndef OV_SELF_0211FA34
extern void *StorySprite_SetDscseData(void *, void *);
#endif
#ifndef OV_SELF_0211FA3C
extern unsigned int StorySprite_UploadTexture(void *, void *, unsigned int, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0211FA74
extern unsigned int StorySprite_UploadPalette(void *, void *, unsigned int, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0211FAAC
extern void *StorySpriteBase_Ctor(void *);
#endif
#ifndef OV_SELF_0211FB50
extern char *StorySpriteBase_DeletingDtor(char *);
#endif
#ifndef OV_SELF_0211FB5C
extern void StorySpriteBase_Dtor(void *);
#endif
#ifndef OV_SELF_0211FB60
extern void StorySprite_FinalizeLoad(void *);
#endif
#ifndef OV_SELF_0211FBB0
extern void StorySprite_Render(void *);
#endif
#ifndef OV_SELF_0211FC64
extern void StorySprite_AdvanceFrame(void *);
#endif
#ifndef OV_SELF_0211FD40
extern void StoryBg_LoadBackground(void *, int);
#endif
#ifndef OV_SELF_0211FDF0
extern void StoryBg_QueueBackground(void *, int);
#endif
#ifndef OV_SELF_0211FDFC
extern void StoryBg_ClearBackground(void *);
#endif
#ifndef OV_SELF_0211FE18
extern void StoryBg_LoadEventPicture(void *, int);
#endif
#ifndef OV_SELF_0211FF2C
extern void StoryBg_StartEventScroll(void *, int, int, int);
#endif
#ifndef OV_SELF_0211FF64
extern void StoryBg_QueueEventPicture(void *, int);
#endif
#ifndef OV_SELF_0211FF70
extern void StoryBg_ClearEventPicture(void *);
#endif
#ifndef OV_SELF_021202E4
extern void StoryPortrait_ShowCharacter(void *, int, unsigned int, unsigned int, int);
#endif
#ifndef OV_SELF_021204A8
extern void StoryPortrait_HideCharacter(void *, int, int);
#endif
#ifndef OV_SELF_02120520
extern void StoryPortrait_SetPosition(void *, int, int);
#endif
#ifndef OV_SELF_021205C0
extern void StoryPortrait_SetFace(void *, int, int);
#endif
#ifndef OV_SELF_02120980
extern void *StoryEventMgr_GetInstance(void);
#endif
#ifndef OV_SELF_02120C9C
extern void StoryEventMgr_Ctor(void *);
#endif
#ifndef OV_SELF_02120D48
extern void StoryEventMgr_ShowMessage(void *, int, int, unsigned int);
#endif
#ifndef OV_SELF_02120D6C
extern void StoryEventMgr_ClearMessage(void *, int);
#endif
#ifndef OV_SELF_02120D88
extern void StoryEventMgr_ShowSelect(void *, const void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02120DA4
extern int StoryEventMgr_GetSelectResult(void *);
#endif
#ifndef OV_SELF_02120DC8
extern void StoryEventMgr_OpenWindow(void *, int);
#endif
#ifndef OV_SELF_02120DD8
extern void StoryEventMgr_CloseWindow(void *, int);
#endif
#ifndef OV_SELF_02120DE8
extern void StoryEventMgr_SetBackground(void *, int, unsigned int);
#endif
#ifndef OV_SELF_02120E04
extern void StoryEventMgr_DeleteBackground(void *);
#endif
#ifndef OV_SELF_02120E14
extern void StoryEventMgr_SetEventPicture(void *, int, unsigned int);
#endif
#ifndef OV_SELF_02120E30
extern void StoryEventMgr_DeleteEventPicture(void *);
#endif
#ifndef OV_SELF_02120E40
extern void StoryEventMgr_ScrollEventPicture(void *, int, int, int);
#endif
#ifndef OV_SELF_02120E50
extern int StoryEventMgr_SetCharacter(void *, int, int, int, unsigned int);
#endif
#ifndef OV_SELF_02120E78
extern void StoryEventMgr_DeleteCharacter(void *, int, unsigned int);
#endif
#ifndef OV_SELF_02120E94
extern void StoryEventMgr_SetCharacterPos(void *, int, int);
#endif
#ifndef OV_SELF_02120EA4
extern void StoryEventMgr_SetCharacterFace(void *, int, int);
#endif
#ifndef OV_SELF_02120EB4
extern void StoryEventMgr_StartFilter(void *, int, int);
#endif
#ifndef OV_SELF_02120EC4
extern void StoryEventMgr_EndFilter(void *);
#endif
#ifndef OV_SELF_02120ED8
extern void StoryEventMgr_StartQuake(void *, unsigned int);
#endif
#ifndef OV_SELF_02120F58
extern void StoryEventMgr_PlayThunder(void *, unsigned int);
#endif
#ifndef OV_SELF_02120F68
extern int StoryEventMgr_WriteSaveWork(void *);
#endif
#ifndef OV_SELF_02120F90
extern int StoryEventMgr_GetBagFreeSlots(void);
#endif
#ifndef OV_SELF_02120FA4
extern unsigned int StoryEventMgr_CanAddRewardItem(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02121050
extern int StoryEventMgr_GiveRewardItem(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_021211AC
extern void StoryEventMgr_PlaySe(void *, int, int, int, int);
#endif
#ifndef OV_SELF_021211E8
extern void StoryEventMgr_PlayBgm(void *, unsigned int);
#endif
#ifndef OV_SELF_02121208
extern void StoryEventMgr_StopBgm(void);
#endif
#ifndef OV_SELF_02121214
extern void StoryEventMgr_PlayLoopSe(void *, int, int, int, int);
#endif
#ifndef OV_SELF_0212125C
extern void StoryEventMgr_StopLoopSe(void *);
#endif
#ifndef OV_SELF_02121264
extern int StoryEffect_GetDirOffsetX(int);
#endif
#ifndef OV_SELF_0212128C
extern void *StoryEffect_ClearAll(void *);
#endif
#ifndef OV_SELF_0212136C
extern void StoryEffect_StartSnow(void *);
#endif
#ifndef OV_SELF_021213C0
extern void StoryEffect_EndSnow(void *);
#endif
#ifndef OV_SELF_021213D4
extern void StoryEffect_PlaySnowBall(void *, int);
#endif
#ifndef OV_SELF_02121438
extern void StoryEffect_PlayThunder(void *, int);
#endif
#ifndef OV_SELF_0212150C
extern void StoryStageTitle_Show(void *, int);
#endif
#ifndef OV_SELF_02121AAC
extern void StoryDialog_SetMessage(void *, int, int, unsigned int);
#endif
#ifndef OV_SELF_02121B48
extern void StoryDialog_ClearMessage(void *, int);
#endif
#ifndef OV_SELF_02121B80
extern void StoryDialog_SetSelect(void *, const void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02121CA4
extern void StoryDialog_StartFilter(void *, int, int);
#endif
#ifndef OV_SELF_02121CD8
extern void StoryDialog_EndFilter(void *, int);
#endif
#ifndef OV_SELF_02121D2C
extern void StoryDialog_OpenWindow(void *, int);
#endif
#ifndef OV_SELF_02121D68
extern void StoryDialog_CloseWindow(void *, int);
#endif
#ifndef OV_SELF_02121F00
extern void StoryDialog_LoadNextPage(void *, void *);
#endif
#ifndef OV_SELF_0212239C
extern void *StoryDialog_LookupSpeakerName(void *, int);
#endif
#ifndef OV_SELF_021223CC
extern const char *StoryDialog_LookupMessageText(void *, int);
#endif
#ifndef OV_SELF_021223F4
extern int StoryDialog_FormatPageText(void *, char *, unsigned int, const char **, int);
#endif
#ifndef OV_SELF_021224D4
extern int StoryDialog_ExpandTag(void *, char *, unsigned int, const char *);
#endif
#ifndef OV_SELF_02122728
extern int StoryScript_IsAlpha(int);
#endif
#ifndef OV_SELF_02122754
extern int StoryScript_ToUpper(int);
#endif
#ifndef OV_SELF_02122770
extern void StoryScript_ReportError(void *, int, const char *);
#endif
#ifndef OV_SELF_021227E0
extern void StoryScript_AppendOutput(void *, const char *);
#endif
#ifndef OV_SELF_02122828
extern int StoryScript_NextToken(void *);
#endif
#ifndef OV_SELF_02122C0C
extern void StoryScript_SeekCursor(void *, const char *);
#endif
#ifndef OV_SELF_02122C28
extern unsigned int *StoryScript_ResolveVariable(void *);
#endif
#ifndef OV_SELF_02122D18
extern int StoryScript_ParsePrimary(void *);
#endif
#ifndef OV_SELF_02122DD8
extern int StoryScript_ParseUnary(void *);
#endif
#ifndef OV_SELF_02122E3C
extern int StoryScript_ParseMulDiv(void *);
#endif
#ifndef OV_SELF_02122EC4
extern int StoryScript_ParseAddSub(void *);
#endif
#ifndef OV_SELF_02122F14
extern int StoryScript_ParseCompare(void *);
#endif
#ifndef OV_SELF_0212301C
extern int StoryScript_ParseLogicalNot(void *);
#endif
#ifndef OV_SELF_02123068
extern int StoryScript_ParseExpression(void *);
#endif
#ifndef OV_SELF_021230F0
extern void StoryScript_ExecStatement(void *);
#endif
#ifndef OV_SELF_02123788
extern int StoryScript_RunFromCursor(void *, const char *);
#endif
#ifndef OV_SELF_02123BD8
extern void *StoryScript_Dtor(void *);
#endif
#ifndef OV_SELF_02123C18
extern void *StoryScript_DeletingDtor(void *);
#endif
#ifndef OV_SELF_02123D30
extern int StoryScript_Resume(void *);
#endif
#ifndef OV_SELF_02123D58
extern void StoryScript_SetWaitFrames(void *, int);
#endif
#ifndef OV_SELF_02123D6C
extern void StoryScript_AdjustPauseLock(void *, int);
#endif
#ifndef OV_SELF_02123DF4
extern void StoryScript_PushInt(void *, unsigned int);
#endif
#ifndef OV_SELF_02123E28
extern void StoryScript_PushFloat(void *, unsigned int);
#endif
#ifndef OV_SELF_02123E68
extern void StoryScript_PushString(void *, const char *);
#endif
#ifndef OV_SELF_02123EEC
extern unsigned int StoryScript_PopInt(void *);
#endif
#ifndef OV_SELF_02123F20
extern unsigned int StoryScript_PopFloat(void *);
#endif
#ifndef OV_SELF_02123F6C
extern int StoryScript_PopString(void *, char *, unsigned int);
#endif
#ifndef OV_SELF_021240A8
extern void *StoryScriptStack_Dtor(void *);
#endif
#ifndef OV_SELF_02124120
extern char *StoryScriptSymTable_DeletingDtor(char *);
#endif
#ifndef OV_SELF_0212412C
extern void StoryScriptSymTable_Dtor(void *);
#endif
#ifndef OV_SELF_02124194
extern unsigned int *StoryScriptSymTable_FindOrInsert(void *, const char *);
#endif
#ifndef OV_SELF_02124200
extern unsigned int *StoryScriptSymTable_Find(void *, const char *);
#endif
#ifndef OV_SELF_02124254
extern int StoryScriptSymTable_HashKey(void *, const char *);
#endif

#ifdef __cplusplus
}

/* ---- C++ StoryScript VM class layout (exact vtable slot 2 diagnostic dispatch) ---- */
struct StoryScriptVm {
    int           int_stack[16];      /* 0x0004 */
    int           int_stack_top;      /* 0x0044 */
    int           float_stack[16];    /* 0x0048 */
    int           float_stack_top;    /* 0x0088 */
    char         *str_stack[16];      /* 0x008c */
    int           str_stack_top;      /* 0x00cc */
    unsigned char sym_table[0x9c44];  /* 0x00d0 */
    signed char  *script_buf;         /* 0x9d14 */
    signed char  *cursor;             /* 0x9d18 */
    signed char  *token_start;        /* 0x9d1c */
    int           wait_frames;        /* 0x9d20 */
    int           pause_lock;         /* 0x9d24 */
    int           is_paused;          /* 0x9d28 */
    int           reserved_9d2c;      /* 0x9d2c */
    unsigned int  gosub_depth;        /* 0x9d30 */
    unsigned int  for_depth;          /* 0x9d34 */
    unsigned int  while_depth;        /* 0x9d38 */
    signed char   token;              /* 0x9d3c */
    signed char   cur_char;           /* 0x9d3d */
    unsigned char pad_9d3e[2];        /* 0x9d3e */
    unsigned int  token_value;        /* 0x9d40 */
    char          token_text[1024];   /* 0x9d44 */
    char          output_buf[256];    /* 0xa144 */

    virtual void VReserved0(void);
    virtual void VReserved1(void);
    virtual void CheckError(int condition, const char *message);
};

/* Inline character helpers for StoryScript_NextToken (preserves C++ bool parity) */
static inline int story_lex_is_space(signed char ch)
{
    return OV_BOOL_TEST(ch > 0 && ch <= 32);
}

static inline int story_lex_is_ws(signed char ch)
{
    return OV_BOOL_TEST(story_lex_is_space(ch) && ch != 10);
}

static inline int story_lex_is_comment(signed char ch)
{
    return OV_BOOL_TEST(ch == '#');
}

static inline int story_lex_is_underscore(signed char ch)
{
    return OV_BOOL_TEST(ch == '_');
}

static inline int story_lex_is_digit(signed char ch)
{
    return OV_BOOL_TEST(ch >= '0' && ch <= '9');
}

static inline signed char story_lex_to_digit(signed char ch)
{
    return OV_S8(story_lex_is_digit(ch) ? (ch - '0') : 0);
}
#endif

#endif /* PSZ_OV017_H */
