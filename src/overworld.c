#include "global.h"
#include "overworld.h"
#include "battle_pyramid.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "berry.h"
#include "bg.h"
#include "cable_club.h"
#include "credits_frlg.h"
#include "clock.h"
#include "dexnav.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "fake_rtc.h"
#include "field_camera.h"
#include "field_control_avatar.h"
#include "field_effect.h"
#include "field_effect_helpers.h"
#include "field_message_box.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "field_special_scene.h"
#include "field_specials.h"
#include "field_tasks.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "fldeff.h"
#include "follower_npc.h"
#include "gpu_regs.h"
#include "heal_location.h"
#include "io_reg.h"
#include "item.h"
#include "item_icon.h"
#include "link.h"
#include "link_rfu.h"
#include "load_save.h"
#include "main.h"
#include "malloc.h"
#include "m4a.h"
#include "map_name_popup.h"
#include "map_preview_screen.h"
#include "match_call.h"
#include "menu.h"
#include "metatile_behavior.h"
#include "mirage_tower.h"
#include "money.h"
#include "new_game.h"
#include "oras_dowse.h"
#include "palette.h"
#include "play_time.h"
#include "random.h"
#include "roamer.h"
#include "rotating_gate.h"
#include "rtc.h"
#include "safari_zone.h"
#include "save.h"
#include "save_location.h"
#include "script.h"
#include "script_movement.h"
#include "script_pokemon_util.h"
#include "secret_base.h"
#include "sound.h"
#include "start_menu.h"
#include "string_util.h"
#include "task.h"
#include "tileset_anims.h"
#include "time_events.h"
#include "trainer_hill.h"
#include "trainer_pokemon_sprites.h"
#include "tv.h"
#include "scanline_effect.h"
#include "wild_encounter.h"
#include "wild_encounter_ow.h"
#include "vs_seeker.h"
#include "frontier_util.h"
#include "constants/abilities.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/field_effects.h"
#include "constants/layouts.h"
#include "constants/metatile_labels.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/trainer_hill.h"
#include "constants/weather.h"

STATIC_ASSERT((B_FLAG_FOLLOWERS_DISABLED == 0 || OW_FOLLOWERS_ENABLED), FollowersFlagAssignedWithoutEnablingThem);

struct CableClubPlayer
{
    u8 playerId;
    u8 isLocalPlayer;
    u8 movementMode;
    u8 facing;
    struct MapPosition pos;
    u16 metatileBehavior;
};

#define PLAYER_LINK_STATE_IDLE 0x80
#define PLAYER_LINK_STATE_BUSY 0x81
#define PLAYER_LINK_STATE_READY 0x82
#define PLAYER_LINK_STATE_EXITING_ROOM 0x83

#define FACING_NONE 0
#define FACING_UP 1
#define FACING_DOWN 2
#define FACING_LEFT 3
#define FACING_RIGHT 4
#define FACING_FORCED_UP 7
#define FACING_FORCED_DOWN 8
#define FACING_FORCED_LEFT 9
#define FACING_FORCED_RIGHT 10

extern const struct MapLayout *const gMapLayouts[];
extern const struct MapHeader *const *const gMapGroups[];

static void Overworld_ResetStateAfterWhiteOut(void);
static void CB2_ReturnToFieldLocal(void);
static void CB2_LoadMapOnReturnToFieldCableClub(void);
static void CB2_LoadMap2(void);
static void VBlankCB_Field(void);
static void SpriteCB_LinkPlayer(struct Sprite *);
static void ChooseAmbientCrySpecies(void);
static void DoMapLoadLoop(u8 *);
static bool32 LoadMapInStepsLocal(u8 *, bool32);
static bool32 LoadMapInStepsLink(u8 *);
static bool32 ReturnToFieldLocal(u8 *);
static bool32 ReturnToFieldLink(u8 *);
// static void InitObjectEventsLink(void);
static void InitObjectEventsLocal(void);
static void InitOverworldGraphicsRegisters(void);
static u8 GetSpriteForLinkedPlayer(u8);
static u16 KeyInterCB_SendNothing(u32);
static void ResetMirageTowerAndSaveBlockPtrs(void);
static void ResetScreenForMapLoad(void);
// static void OffsetCameraFocusByLinkPlayerId(void);
// static void SpawnLinkPlayers(void);
// static void SetCameraToTrackGuestPlayer(void);
static void ResumeMap(bool32);
static void SetCameraToTrackPlayer(void);
static void InitObjectEventsReturnToField(void);
static void InitViewGraphics(void);
static void SetCameraToTrackGuestPlayer_2(void);
static void CreateLinkPlayerSprites(void);
static void ClearAllPlayerKeys(void);
static void ResetAllPlayerLinkStates(void);
static void UpdateHeldKeyCode(u16);
static void UpdateAllLinkPlayers(u16 *, s32);
static enum Direction FlipVerticalAndClearForced(u8, u8);
static u8 LinkPlayerGetCollision(u8, enum Direction, s16, s16);
static void CreateLinkPlayerSprite(u8, enum GameVersion);
// static void GetLinkPlayerCoords(u8, s16 *, s16 *);
// static u8 GetLinkPlayerFacingDirection(u8);
// static u8 GetLinkPlayerElevation(u8);
// static u8 GetLinkPlayerIdAt(s16, s16);
// static void SetPlayerFacingDirection(u8, u8);
// static void ZeroObjectEvent(struct ObjectEvent *);
// static void SpawnLinkPlayerObjectEvent(u8);
// static void InitLinkPlayerObjectEventPos(struct ObjectEvent *, s16, s16);
static u8 GetSpriteForLinkedPlayer(u8);
// static void RunTerminateLinkScript(void);
static u32 GetLinkSendQueueLength(void);
// static void ZeroLinkPlayerObjectEvent(struct LinkPlayerObjectEvent *);
// static const u8 *TryInteractWithPlayer(struct CableClubPlayer *);
// static u16 GetDirectionForEventScript(const u8 *);
// static void InitLinkPlayerQueueScript(void);
// static void InitLinkRoomStartMenuScript(void);
// static void RunInteractLocalPlayerScript(const u8 *);
// static void RunConfirmLeaveCableClubScript(void);
// static void InitMenuBasedScript(const u8 *);
// static void LoadCableClubPlayer(s32, s32, struct CableClubPlayer *);
// static bool32 IsCableClubPlayerUnfrozen(struct CableClubPlayer *);
// static bool32 CanCableClubPlayerPressStart(struct CableClubPlayer *);
// static const u8 *TryGetTileEventScript(struct CableClubPlayer *);
// static bool32 PlayerIsAtSouthExit(struct CableClubPlayer *);
static u16 KeyInterCB_DeferToRecvQueue(u32);
static u16 KeyInterCB_DeferToSendQueue(u32);
static void ResetPlayerHeldKeys(u16 *);
static u16 KeyInterCB_SelfIdle(u32);
static u16 KeyInterCB_DeferToEventScript(u32);
// static u16 GetDirectionForDpadKey(u16);
static void SetKeyInterceptCallback(u16 (*func)(u32));
static void SetFieldVBlankCallback(void);
static void FieldClearVBlankHBlankCallbacks(void);
static void TransitionMapMusic(void);
static u8 GetAdjustedInitialTransitionFlags(struct InitialPlayerAvatarState *playerStruct, u16 metatileBehavior, enum MapType mapType);
static enum Direction GetAdjustedInitialDirection(struct InitialPlayerAvatarState *playerStruct, u8 transitionFlags, u16 metatileBehavior, enum MapType mapType);
static u16 GetCenterScreenMetatileBehavior(void);
static bool32 SetUpScrollSceneForCredits(u8 *state, u8 unused);
static bool8 MapLdr_Credits(void);
static void CameraCB_CreditsPan(struct CameraObject *camera);
static void Task_OvwldCredits_FadeOut(u8 taskId);
static void Task_OvwldCredits_WaitFade(u8 taskId);

static u8 sPlayerLinkStates[MAX_LINK_PLAYERS];
// This callback is called with a player's key code. It then returns an
// adjusted key code, effectively intercepting the input before anything
// can process it.
static u16 (*sPlayerKeyInterceptCallback)(u32);
static bool8 sReceivingFromLink;
static u8 sRfuKeepAliveTimer;

COMMON_DATA u16 *gOverworldTilemapBuffer_Bg2 = NULL;
COMMON_DATA u16 *gOverworldTilemapBuffer_Bg1 = NULL;
COMMON_DATA u16 *gOverworldTilemapBuffer_Bg3 = NULL;
COMMON_DATA u16 gHeldKeyCodeToSend = 0;
COMMON_DATA void (*gFieldCallback)(void) = NULL;
COMMON_DATA bool8 (*gFieldCallback2)(void) = NULL;
COMMON_DATA u8 gLocalLinkPlayerId = 0; // This is our player id in a multiplayer mode.
COMMON_DATA u8 gFieldLinkPlayerCount = 0;
COMMON_DATA u16 gP2CommandsToSendQueue[4][P2_CMD_QUEUE_SIZE] = {0};

u8 gTimeOfDay;
struct TimeBlendSettings gTimeBlend;
s16 gTimeUpdateCounter; // playTimeVBlanks will eventually overflow, so this is used to update TOD

// EWRAM vars
EWRAM_DATA static u8 sObjectEventLoadFlag = 0;
EWRAM_DATA struct WarpData gLastUsedWarp = {0};
EWRAM_DATA static struct WarpData sWarpDestination = {0};  // new warp position
EWRAM_DATA static struct WarpData sFixedDiveWarp = {0};
EWRAM_DATA static struct WarpData sFixedHoleWarp = {0};
EWRAM_DATA static mapsec_u16_t sLastMapSectionId = 0;
EWRAM_DATA static struct InitialPlayerAvatarState sInitialPlayerAvatarState = {0};
EWRAM_DATA static enum Species sAmbientCrySpecies = SPECIES_NONE;
EWRAM_DATA static bool8 sIsAmbientCryWaterMon = FALSE;
EWRAM_DATA static u8 sHoursOverride = 0; // used to override apparent time of day hours
EWRAM_DATA struct LinkPlayerObjectEvent gLinkPlayerObjectEvents[4] = {0};
EWRAM_DATA bool8 gExitStairsMovementDisabled = FALSE;
EWRAM_DATA bool8 gDisableMapMusicChangeOnMapLoad = MUSIC_DISABLE_OFF;
static EWRAM_DATA const struct CreditsOverworldCmd *sCreditsOverworld_Script = NULL;
static EWRAM_DATA s16 sCreditsOverworld_CmdLength = 0;
static EWRAM_DATA s16 sCreditsOverworld_CmdIndex = 0;

static const struct WarpData sDummyWarpData =
{
    .mapGroup = MAP_GROUP(MAP_UNDEFINED),
    .mapNum = MAP_NUM(MAP_UNDEFINED),
    .warpId = WARP_ID_NONE,
    .x = -1,
    .y = -1,
};

static const u32 sUnusedData[] =
{
    1200, 3600, 1200, 2400, 50, 80, -44, 44
};

const struct UCoords32 gDirectionToVectors[] =
{
    [DIR_NONE] =
    {
        .x =  0,
        .y =  0,
    },
    [DIR_SOUTH] =
    {
        .x =  0,
        .y =  1,
    },
    [DIR_NORTH] =
    {
        .x =  0,
        .y = -1,
    },
    [DIR_WEST] =
    {
        .x = -1,
        .y =  0,
    },
    [DIR_EAST] =
    {
        .x =  1,
        .y =  0,
    },
    [DIR_SOUTHWEST] =
    {
        .x = -1,
        .y =  1,
    },
    [DIR_SOUTHEAST] =
    {
        .x =  1,
        .y =  1,
    },
    [DIR_NORTHWEST] =
    {
        .x = -1,
        .y = -1,
    },
    [DIR_NORTHEAST] =
    {
        .x =  1,
        .y = -1,
    },
};

static const struct BgTemplate sOverworldBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 2,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 0,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 0,
        .mapBaseIndex = 28,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 3,
        .charBaseIndex = 0,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    }
};

static const struct ScanlineEffectParams sFlashEffectParams =
{
    &REG_WIN0H,
    ((DMA_ENABLE | DMA_START_HBLANK | DMA_REPEAT | DMA_DEST_RELOAD) << 16) | 1,
    1,
    0,
};

static u8 MovementEventModeCB_Normal(struct LinkPlayerObjectEvent *, struct ObjectEvent *, enum Direction);
static u8 MovementEventModeCB_Ignored(struct LinkPlayerObjectEvent *, struct ObjectEvent *, enum Direction);
static u8 MovementEventModeCB_Scripted(struct LinkPlayerObjectEvent *, struct ObjectEvent *, enum Direction);

static u8 (*const sLinkPlayerMovementModes[])(struct LinkPlayerObjectEvent *, struct ObjectEvent *, enum Direction) =
{
    [MOVEMENT_MODE_FREE]     = MovementEventModeCB_Normal,
    [MOVEMENT_MODE_FROZEN]   = MovementEventModeCB_Ignored,
    [MOVEMENT_MODE_SCRIPTED] = MovementEventModeCB_Scripted,
};

static u8 FacingHandler_DoNothing(struct LinkPlayerObjectEvent *, struct ObjectEvent *, enum Direction);
static u8 FacingHandler_DpadMovement(struct LinkPlayerObjectEvent *, struct ObjectEvent *, enum Direction);
static u8 FacingHandler_ForcedFacingChange(struct LinkPlayerObjectEvent *, struct ObjectEvent *, enum Direction);

// These handlers return TRUE if the movement was scripted and successful, and FALSE otherwise.
static bool8 (*const sLinkPlayerFacingHandlers[])(struct LinkPlayerObjectEvent *, struct ObjectEvent *, enum Direction) =
{
    FacingHandler_DoNothing,
    FacingHandler_DpadMovement,
    FacingHandler_DpadMovement,
    FacingHandler_DpadMovement,
    FacingHandler_DpadMovement,
    FacingHandler_DoNothing,
    FacingHandler_DoNothing,
    FacingHandler_ForcedFacingChange,
    FacingHandler_ForcedFacingChange,
    FacingHandler_ForcedFacingChange,
    FacingHandler_ForcedFacingChange,
};

static void MovementStatusHandler_EnterFreeMode(struct LinkPlayerObjectEvent *, struct ObjectEvent *);
static void MovementStatusHandler_TryAdvanceScript(struct LinkPlayerObjectEvent *, struct ObjectEvent *);

// These handlers are run after an attempted movement.
static void (*const sMovementStatusHandler[])(struct LinkPlayerObjectEvent *, struct ObjectEvent *) =
{
    // FALSE:
    MovementStatusHandler_EnterFreeMode,
    // TRUE:
    MovementStatusHandler_TryAdvanceScript,
};

// code
void DoWhiteOut(void)
{
    RunScriptImmediately(EventScript_WhiteOut);
    HealPlayerParty();
    Overworld_ResetStateAfterWhiteOut();
    SetWarpDestinationToLastHealLocation();
    WarpIntoMap();
}

void Overworld_ResetStateAfterFly(void)
{
    ResetInitialPlayerAvatarState();
    FlagClear(FLAG_SYS_CYCLING_ROAD);
    FlagClear(FLAG_SYS_CRUISE_MODE);
    FlagClear(FLAG_SYS_SAFARI_MODE);
    VarSet(VAR_MAP_SCENE_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 0);
    FlagClear(FLAG_SYS_USE_STRENGTH);
    FlagClear(FLAG_SYS_USE_FLASH);
}

void Overworld_ResetStateAfterTeleport(void)
{
    ResetInitialPlayerAvatarState();
    FlagClear(FLAG_SYS_CYCLING_ROAD);
    FlagClear(FLAG_SYS_CRUISE_MODE);
    FlagClear(FLAG_SYS_SAFARI_MODE);
    VarSet(VAR_MAP_SCENE_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 0);
    FlagClear(FLAG_SYS_USE_STRENGTH);
    FlagClear(FLAG_SYS_USE_FLASH);
    RunScriptImmediately(EventScript_ResetMrBriney);
}

void Overworld_ResetStateAfterDigEscRope(void)
{
    ResetInitialPlayerAvatarState();
    FlagClear(FLAG_SYS_CYCLING_ROAD);
    FlagClear(FLAG_SYS_CRUISE_MODE);
    FlagClear(FLAG_SYS_SAFARI_MODE);
    VarSet(VAR_MAP_SCENE_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 0);
    FlagClear(FLAG_SYS_USE_STRENGTH);
    FlagClear(FLAG_SYS_USE_FLASH);
}

#if B_RESET_FLAGS_VARS_AFTER_WHITEOUT == TRUE
void Overworld_ResetBattleFlagsAndVars(void)
{
    ResetStartingStatuses();

    #if B_VAR_WILD_AI_FLAGS != 0
        VarSet(B_VAR_WILD_AI_FLAGS,0);
    #endif

    #if B_VAR_NO_BAG_USE != 0
        VarSet(B_VAR_NO_BAG_USE, 0);
    #endif

    FlagClear(B_FLAG_INVERSE_BATTLE);
    FlagClear(WE_FLAG_FORCE_DOUBLE_WILD);
    FlagClear(WE_SMART_WILD_AI_FLAG);
    FlagClear(WE_FLAG_NO_CATCHING);
    FlagClear(WE_FLAG_NO_RUNNING);
    FlagClear(B_FLAG_DYNAMAX_BATTLE);
    FlagClear(B_FLAG_SKY_BATTLE);
    FlagClear(B_FLAG_NO_WHITEOUT);
    FlagClear(WE_FLAG_WILD_BOSS);
}
#endif

static void Overworld_ResetStateAfterWhiteOut(void)
{
    ResetInitialPlayerAvatarState();
    FlagClear(FLAG_SYS_CYCLING_ROAD);
    FlagClear(FLAG_SYS_CRUISE_MODE);
    FlagClear(FLAG_SYS_SAFARI_MODE);
    VarSet(VAR_MAP_SCENE_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 0);
    FlagClear(FLAG_SYS_USE_STRENGTH);
    FlagClear(FLAG_SYS_USE_FLASH);
    if (B_RESET_FLAGS_VARS_AFTER_WHITEOUT == TRUE)
        Overworld_ResetBattleFlagsAndVars();
    // If you were defeated by Kyogre/Groudon and the step counter has
    // maxed out, end the abnormal weather.
    if (VarGet(VAR_SHOULD_END_ABNORMAL_WEATHER) == 1)
    {
        VarSet(VAR_SHOULD_END_ABNORMAL_WEATHER, 0);
        VarSet(VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_NONE);
    }
    FollowerNPC_TryRemoveFollowerOnWhiteOut();
}

static void UpdateMiscOverworldStates(void)
{
    FlagClear(FLAG_SYS_SAFARI_MODE);
    VarSet(VAR_MAP_SCENE_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 0);
    ChooseAmbientCrySpecies();
    ResetCyclingRoadChallengeData();
    UpdateLocationHistoryForRoamer();
    MoveAllRoamersToOtherLocationSets();
}

void ResetGameStats(void)
{
    s32 i;

    for (i = 0; i < NUM_GAME_STATS; i++)
        SetGameStat(i, 0);
}

void IncrementGameStat(u8 index)
{
    if (index < NUM_USED_GAME_STATS)
    {
        u32 statVal = GetGameStat(index);
        if (statVal < 0xFFFFFF)
            statVal++;
        else
            statVal = 0xFFFFFF;

        SetGameStat(index, statVal);
    }
}

u32 GetGameStat(u8 index)
{
    if (index >= NUM_USED_GAME_STATS)
        return 0;

    return gSaveBlock1Ptr->gameStats[index] ^ gSaveBlock2Ptr->encryptionKey;
}

void SetGameStat(u8 index, u32 value)
{
    if (index < NUM_USED_GAME_STATS)
        gSaveBlock1Ptr->gameStats[index] = value ^ gSaveBlock2Ptr->encryptionKey;
}

void ApplyNewEncryptionKeyToGameStats(u32 newKey)
{
    u8 i;

    for (i = 0; i < NUM_GAME_STATS; i++)
        ApplyNewEncryptionKeyToWord(&gSaveBlock1Ptr->gameStats[i], newKey);
}

void LoadObjEventTemplatesFromHeader(void)
{
    // Clear map object templates
    CpuFill32(0, gSaveBlock1Ptr->objectEventTemplates, sizeof(gSaveBlock1Ptr->objectEventTemplates));

    for (u32 i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        if (gMapHeader.events->objectEvents[i].kind == OBJ_KIND_CLONE)
        {
            // load target object from the connecting map
            u8 localId = gMapHeader.events->objectEvents[i].targetLocalId;
            u8 mapNum = gMapHeader.events->objectEvents[i].targetMapNum;
            u8 mapGroup = gMapHeader.events->objectEvents[i].targetMapGroup;
            const struct MapHeader *connectionMap = Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum);

            gSaveBlock1Ptr->objectEventTemplates[i] = connectionMap->events->objectEvents[localId - 1];
            gSaveBlock1Ptr->objectEventTemplates[i].localId = gMapHeader.events->objectEvents[i].localId;
            gSaveBlock1Ptr->objectEventTemplates[i].x = gMapHeader.events->objectEvents[i].x;
            gSaveBlock1Ptr->objectEventTemplates[i].y = gMapHeader.events->objectEvents[i].y;
            gSaveBlock1Ptr->objectEventTemplates[i].targetLocalId = localId;
            gSaveBlock1Ptr->objectEventTemplates[i].targetMapNum = mapNum;
            gSaveBlock1Ptr->objectEventTemplates[i].targetMapGroup = mapGroup;
            gSaveBlock1Ptr->objectEventTemplates[i].kind = OBJ_KIND_CLONE;
        }
        else
        {
            gSaveBlock1Ptr->objectEventTemplates[i] = gMapHeader.events->objectEvents[i];
        }
    }
}

void LoadSaveblockObjEventScripts(void)
{
    const struct ObjectEventTemplate *mapHeaderObjTemplates = gMapHeader.events->objectEvents;
    struct ObjectEventTemplate *savObjTemplates = gSaveBlock1Ptr->objectEventTemplates;
    s32 i;

    for (i = 0; i < OBJECT_EVENT_TEMPLATES_COUNT; i++)
        savObjTemplates[i].script = mapHeaderObjTemplates[i].script;
}

static struct ObjectEventTemplate *GetObjectEventTemplate(u8 localId)
{
    for (u32 i = 0; i < OBJECT_EVENT_TEMPLATES_COUNT; i++)
    {
        if (gSaveBlock1Ptr->objectEventTemplates[i].localId == localId)
            return &gSaveBlock1Ptr->objectEventTemplates[i];
    }

    errorf("no object event template for localId %d", localId);
    return NULL;
}

void SetObjEventTemplateCoords(u8 localId, s16 x, s16 y)
{
    struct ObjectEventTemplate *objectEventTemplate = GetObjectEventTemplate(localId);
    if (objectEventTemplate)
    {
        objectEventTemplate->x = x;
        objectEventTemplate->y = y;
    }
}

void SetObjEventTemplateMovementType(u8 localId, u8 movementType)
{
    struct ObjectEventTemplate *objectEventTemplate = GetObjectEventTemplate(localId);
    if (objectEventTemplate)
        objectEventTemplate->movementType = movementType;
}

static void InitMapView(void)
{
    ResetFieldCamera();
    CopyMapTilesetsToVram(gMapHeader.mapLayout);
    LoadMapTilesetPalettes(gMapHeader.mapLayout);
    DrawWholeMapView();
    InitTilesetAnimations();
}

const struct MapLayout *GetMapLayout(u16 mapLayoutId)
{
    return gMapLayouts[mapLayoutId - 1];
}

void ApplyCurrentWarp(void)
{
    gLastUsedWarp = gSaveBlock1Ptr->location;
    gSaveBlock1Ptr->location = sWarpDestination;
    sFixedDiveWarp = sDummyWarpData;
    sFixedHoleWarp = sDummyWarpData;
}

static void ClearDiveAndHoleWarps(void)
{
    sFixedDiveWarp = sDummyWarpData;
    sFixedHoleWarp = sDummyWarpData;
}

static void SetWarpData(struct WarpData *warp, s8 mapGroup, s8 mapNum, s8 warpId, s8 x, s8 y)
{
    warp->mapGroup = mapGroup;
    warp->mapNum = mapNum;
    warp->warpId = warpId;
    warp->x = x;
    warp->y = y;
}

static bool32 IsDummyWarp(struct WarpData *warp)
{
    if (warp->mapGroup != (s8)MAP_GROUP(MAP_UNDEFINED))
        return FALSE;
    else if (warp->mapNum != (s8)MAP_NUM(MAP_UNDEFINED))
        return FALSE;
    else if (warp->warpId != WARP_ID_NONE)
        return FALSE;
    else if (warp->x != -1)
        return FALSE;
    else if (warp->y != -1)
        return FALSE;
    else
        return TRUE;
}

struct MapHeader const *const Overworld_GetMapHeaderByGroupAndId(u16 mapGroup, u16 mapNum)
{
    return gMapGroups[mapGroup][mapNum];
}

struct MapHeader const *const GetDestinationWarpMapHeader(void)
{
    return Overworld_GetMapHeaderByGroupAndId(sWarpDestination.mapGroup, sWarpDestination.mapNum);
}

static void LoadCurrentMapData(void)
{
    sLastMapSectionId = gMapHeader.regionMapSectionId;
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);
    gSaveBlock1Ptr->mapLayoutId = gMapHeader.mapLayoutId;
    gMapHeader.mapLayout = GetMapLayout(gMapHeader.mapLayoutId);
}

static void LoadSaveblockMapHeader(void)
{
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);
    gMapHeader.mapLayout = GetMapLayout(gSaveBlock1Ptr->mapLayoutId);
}

static void SetPlayerCoordsFromWarp(void)
{
    if (gSaveBlock1Ptr->location.warpId >= 0 && gSaveBlock1Ptr->location.warpId < gMapHeader.events->warpCount)
    {
        // warpId is a valid warp for this map, use the coords of that warp.
        gSaveBlock1Ptr->pos.x = gMapHeader.events->warps[gSaveBlock1Ptr->location.warpId].x;
        gSaveBlock1Ptr->pos.y = gMapHeader.events->warps[gSaveBlock1Ptr->location.warpId].y;
    }
    else if (gSaveBlock1Ptr->location.x >= 0 && gSaveBlock1Ptr->location.y >= 0)
    {
        // Invalid warpId given. The given coords are valid, use those instead.
        // WARP_ID_NONE is used to reach this intentionally.
        gSaveBlock1Ptr->pos.x = gSaveBlock1Ptr->location.x;
        gSaveBlock1Ptr->pos.y = gSaveBlock1Ptr->location.y;
    }
    else
    {
        // Invalid warpId and coords given. Put player in center of map.
        gSaveBlock1Ptr->pos.x = gMapHeader.mapLayout->width / 2;
        gSaveBlock1Ptr->pos.y = gMapHeader.mapLayout->height / 2;
    }
}

void WarpIntoMap(void)
{
    ApplyCurrentWarp();
    LoadCurrentMapData();
    SetPlayerCoordsFromWarp();
}

void GetWarpGroupAndNum(s8 *mapGroup, s8 *mapNum)
{
    *mapGroup = sWarpDestination.mapGroup;
    *mapNum = sWarpDestination.mapNum;
}

void SetWarpDestination(s8 mapGroup, s8 mapNum, s8 warpId, s8 x, s8 y)
{
    SetWarpData(&sWarpDestination, mapGroup, mapNum, warpId, x, y);
}

void SetWarpDestinationToMapWarp(s8 mapGroup, s8 mapNum, s8 warpId)
{
    SetWarpDestination(mapGroup, mapNum, warpId, -1, -1);
}

void SetDynamicWarp(s32 unused, s8 mapGroup, s8 mapNum, s8 warpId)
{
    SetWarpData(&gSaveBlock1Ptr->dynamicWarp, mapGroup, mapNum, warpId, gSaveBlock1Ptr->pos.x, gSaveBlock1Ptr->pos.y);
}

void SetDynamicWarpWithCoords(s32 unused, s8 mapGroup, s8 mapNum, s8 warpId, s8 x, s8 y)
{
    SetWarpData(&gSaveBlock1Ptr->dynamicWarp, mapGroup, mapNum, warpId, x, y);
}

void SetWarpDestinationToDynamicWarp(u8 unusedWarpId)
{
    sWarpDestination = gSaveBlock1Ptr->dynamicWarp;
}

void SetWarpDestinationToHealLocation(u8 healLocationId)
{
    const struct HealLocation *healLocation = GetHealLocation(healLocationId);
    if (healLocation)
        SetWarpDestination(healLocation->mapGroup, healLocation->mapNum, WARP_ID_NONE, healLocation->x, healLocation->y);
}

static bool32 IsWhiteoutCutscene(void)
{
    if (OW_WHITEOUT_CUTSCENE < GEN_4)
        return FALSE;
    return GetHealNpcLocalId(GetHealLocationIndexByWarpData(&gSaveBlock1Ptr->lastHealLocation)) != LOCALID_NONE;
}

void SetWarpDestinationToLastHealLocation(void)
{
    if (IsWhiteoutCutscene())
        SetWhiteoutRespawnWarpAndHealerNPC(&sWarpDestination);
    else
        sWarpDestination = gSaveBlock1Ptr->lastHealLocation;
}

void SetWarpDestinationForTeleport(void)
{
    sWarpDestination = gSaveBlock1Ptr->lastHealLocation;
}

void SetLastHealLocationWarp(u8 healLocationId)
{
    const struct HealLocation *healLocation = GetHealLocation(healLocationId);
    if (healLocation)
        SetWarpData(&gSaveBlock1Ptr->lastHealLocation, healLocation->mapGroup, healLocation->mapNum, WARP_ID_NONE, healLocation->x, healLocation->y);
}

void UpdateEscapeWarp(s16 x, s16 y)
{
    enum MapType currMapType = GetCurrentMapType();
    enum MapType destMapType = GetMapTypeByGroupAndId(sWarpDestination.mapGroup, sWarpDestination.mapNum);
    if (IsMapTypeOutdoors(currMapType) && IsMapTypeOutdoors(destMapType) != TRUE)
        SetEscapeWarp(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum, WARP_ID_NONE, x - MAP_OFFSET, y - MAP_OFFSET + 1);
}

void SetEscapeWarp(s8 mapGroup, s8 mapNum, s8 warpId, s8 x, s8 y)
{
    SetWarpData(&gSaveBlock1Ptr->escapeWarp, mapGroup, mapNum, warpId, x, y);
}

void SetWarpDestinationToEscapeWarp(void)
{
    sWarpDestination = gSaveBlock1Ptr->escapeWarp;
}

void SetFixedDiveWarp(s8 mapGroup, s8 mapNum, s8 warpId, s8 x, s8 y)
{
    SetWarpData(&sFixedDiveWarp, mapGroup, mapNum, warpId, x, y);
}

static void SetWarpDestinationToDiveWarp(void)
{
    sWarpDestination = sFixedDiveWarp;
}

void SetFixedHoleWarp(s8 mapGroup, s8 mapNum, s8 warpId, s8 x, s8 y)
{
    SetWarpData(&sFixedHoleWarp, mapGroup, mapNum, warpId, x, y);
}

void SetWarpDestinationToFixedHoleWarp(s16 x, s16 y)
{
    if (IsDummyWarp(&sFixedHoleWarp) == TRUE)
        sWarpDestination = gLastUsedWarp;
    else
        SetWarpDestination(sFixedHoleWarp.mapGroup, sFixedHoleWarp.mapNum, WARP_ID_NONE, x, y);
}

static void SetWarpDestinationToContinueGameWarp(void)
{
    sWarpDestination = gSaveBlock1Ptr->continueGameWarp;
}

void SetContinueGameWarpToHealLocation(u8 healLocationId)
{
    const struct HealLocation *healLocation = GetHealLocation(healLocationId);
    if (healLocation)
        SetWarpData(&gSaveBlock1Ptr->continueGameWarp, healLocation->mapGroup, healLocation->mapNum, WARP_ID_NONE, healLocation->x, healLocation->y);
}

void SetContinueGameWarpToDynamicWarp(int unused)
{
    gSaveBlock1Ptr->continueGameWarp = gSaveBlock1Ptr->dynamicWarp;
}

const struct MapConnection *GetMapConnection(u8 dir)
{
    s32 i;
    s32 count = gMapHeader.connections->count;
    const struct MapConnection *connection = gMapHeader.connections->connections;

    if (connection == NULL)
        return NULL;

    for (i = 0; i < count; i++, connection++)
        if (connection->direction == dir)
            return connection;

    return NULL;
}

static bool8 SetDiveWarp(enum Connection dir, u16 x, u16 y)
{
    const struct MapConnection *connection = GetMapConnection(dir);

    if (connection != NULL)
    {
        SetWarpDestination(connection->mapGroup, connection->mapNum, WARP_ID_NONE, x, y);
    }
    else
    {
        RunOnDiveWarpMapScript();
        if (IsDummyWarp(&sFixedDiveWarp))
            return FALSE;
        SetWarpDestinationToDiveWarp();
    }
    return TRUE;
}

bool8 SetDiveWarpEmerge(u16 x, u16 y)
{
    return SetDiveWarp(CONNECTION_EMERGE, x, y);
}

bool8 SetDiveWarpDive(u16 x, u16 y)
{
    return SetDiveWarp(CONNECTION_DIVE, x, y);
}

void LoadMapFromCameraTransition(u8 mapGroup, u8 mapNum)
{
    SetWarpDestination(mapGroup, mapNum, WARP_ID_NONE, -1, -1);

    // Dont transition map music between BF Outside West/East
    if (gMapHeader.regionMapSectionId != MAPSEC_BATTLE_FRONTIER)
        TransitionMapMusic();

    ApplyCurrentWarp();
    LoadCurrentMapData();
    LoadObjEventTemplatesFromHeader();
    TrySetMapSaveWarpStatus();
    ClearTempFieldEventData();
    ResetDexNavSearch();
    ResetCyclingRoadChallengeData();
    RestartWildEncounterImmunitySteps();
#if FREE_MATCH_CALL == FALSE
    TryUpdateRandomTrainerRematches(mapGroup, mapNum);
#endif //FREE_MATCH_CALL

    if (I_VS_SEEKER_CHARGING != 0)
        MapResetTrainerRematches(mapGroup, mapNum);

    DoTimeBasedEvents();
    SetSavedWeatherFromCurrMapHeader();
    ChooseAmbientCrySpecies();
    SetDefaultFlashLevel();
    Overworld_ClearSavedMusic();
    RunOnTransitionMapScript();
    InitMap();
    CopySecondaryTilesetToVramUsingHeap(gMapHeader.mapLayout);
    LoadSecondaryTilesetPalette(gMapHeader.mapLayout, TRUE); // skip copying to Faded, gamma shift will take care of it

    ApplyWeatherColorMapToPals(GetNumPalsInPrimary(gMapHeader.mapLayout), NUM_PALS_TOTAL - GetNumPalsInPrimary(gMapHeader.mapLayout)); // palettes [6,12]

    InitSecondaryTilesetAnimation();
    UpdateLocationHistoryForRoamer();
    MoveAllRoamers();
    DoCurrentWeather();
    ResetFieldTasksArgs();
    RunOnResumeMapScript();

    if (OW_HIDE_REPEAT_MAP_POPUP)
    {
        if (gMapHeader.regionMapSectionId != sLastMapSectionId)
            ShowMapNamePopup();
    }
    else
    {
        if (gMapHeader.regionMapSectionId != MAPSEC_BATTLE_FRONTIER
         || gMapHeader.regionMapSectionId != sLastMapSectionId)
            ShowMapNamePopup();
    }
    SetMinimumOWESpawnTimer();
}

static void LoadMapFromWarp(bool32 a1)
{
    bool8 isOutdoors;
    bool8 isIndoors;

    LoadCurrentMapData();
    if (!(sObjectEventLoadFlag & SKIP_OBJECT_EVENT_LOAD))
    {
        if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_FLOOR)
            LoadBattlePyramidObjectEventTemplates();
        else if (InTrainerHill())
            LoadTrainerHillObjectEventTemplates();
        else
            LoadObjEventTemplatesFromHeader();
    }

    isOutdoors = IsMapTypeOutdoors(gMapHeader.mapType);
    isIndoors = IsMapTypeIndoors(gMapHeader.mapType);

    CheckLeftFriendsSecretBase();
    TrySetMapSaveWarpStatus();
    ClearTempFieldEventData();
    ResetDexNavSearch();
    // reset hours override on every warp
    sHoursOverride = 0;
    ResetCyclingRoadChallengeData();
    RestartWildEncounterImmunitySteps();
#if FREE_MATCH_CALL == FALSE
    TryUpdateRandomTrainerRematches(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);
#endif //FREE_MATCH_CALL

    if (I_VS_SEEKER_CHARGING != 0)
         MapResetTrainerRematches(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);

    if (a1 != TRUE)
        DoTimeBasedEvents();
    SetSavedWeatherFromCurrMapHeader();
    ChooseAmbientCrySpecies();
    if (isOutdoors)
        FlagClear(FLAG_SYS_USE_FLASH);
    SetDefaultFlashLevel();
    Overworld_ClearSavedMusic();
    RunOnTransitionMapScript();
    UpdateLocationHistoryForRoamer();
    MoveAllRoamersToOtherLocationSets();
    gChainFishingDexNavStreak = 0;
    if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_FLOOR)
        InitBattlePyramidMap(FALSE);
    else if (InTrainerHill())
        InitTrainerHillMap();
    else
        InitMap();

    if (a1 != TRUE && isIndoors)
    {
        UpdateTVScreensOnMap(gBackupMapLayout.width, gBackupMapLayout.height);
        InitSecretBaseAppearance(TRUE);
    }
    SetMinimumOWESpawnTimer();
}

void ResetInitialPlayerAvatarState(void)
{
    sInitialPlayerAvatarState.direction = DIR_SOUTH;
    sInitialPlayerAvatarState.transitionFlags = PLAYER_AVATAR_FLAG_ON_FOOT;
}

void StoreInitialPlayerAvatarState(void)
{
    sInitialPlayerAvatarState.direction = GetPlayerFacingDirection();

    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_MACH_BIKE))
        sInitialPlayerAvatarState.transitionFlags = PLAYER_AVATAR_FLAG_MACH_BIKE;
    else if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_ACRO_BIKE))
        sInitialPlayerAvatarState.transitionFlags = PLAYER_AVATAR_FLAG_ACRO_BIKE;
    else if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        sInitialPlayerAvatarState.transitionFlags = PLAYER_AVATAR_FLAG_SURFING;
    else if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_UNDERWATER))
        sInitialPlayerAvatarState.transitionFlags = PLAYER_AVATAR_FLAG_UNDERWATER;
    else
        sInitialPlayerAvatarState.transitionFlags = PLAYER_AVATAR_FLAG_ON_FOOT;
}

static struct InitialPlayerAvatarState *GetInitialPlayerAvatarState(void)
{
    struct InitialPlayerAvatarState playerStruct;
    enum MapType mapType = GetCurrentMapType();
    u16 metatileBehavior = GetCenterScreenMetatileBehavior();
    u8 transitionFlags = GetAdjustedInitialTransitionFlags(&sInitialPlayerAvatarState, metatileBehavior, mapType);
    playerStruct.transitionFlags = transitionFlags;
    playerStruct.direction = GetAdjustedInitialDirection(&sInitialPlayerAvatarState, transitionFlags, metatileBehavior, mapType);
    sInitialPlayerAvatarState = playerStruct;
    return &sInitialPlayerAvatarState;
}

static u8 GetAdjustedInitialTransitionFlags(struct InitialPlayerAvatarState *playerStruct, u16 metatileBehavior, enum MapType mapType)
{
    if (mapType != MAP_TYPE_INDOOR && FlagGet(FLAG_SYS_CRUISE_MODE))
        return PLAYER_AVATAR_FLAG_ON_FOOT;
    else if (mapType == MAP_TYPE_UNDERWATER)
        return PLAYER_AVATAR_FLAG_UNDERWATER;
    else if (MetatileBehavior_IsSurfableInSeafoamIslands(metatileBehavior) == TRUE)
        return PLAYER_AVATAR_FLAG_ON_FOOT;
    else if (MetatileBehavior_IsSurfableWaterOrUnderwater(metatileBehavior) == TRUE
          || (MetatileBehavior_IsBridgeOverWater(metatileBehavior) == TRUE && FlagGet(FLAG_DOING_PLAYER_SWITCH) && gSaveBlock1Ptr->player2Elevation == ELEVATION_SURF))
        return PLAYER_AVATAR_FLAG_SURFING;
    else if (Overworld_IsBikingAllowed() != TRUE)
        return PLAYER_AVATAR_FLAG_ON_FOOT;
    else if (playerStruct->transitionFlags == PLAYER_AVATAR_FLAG_MACH_BIKE)
        return PLAYER_AVATAR_FLAG_MACH_BIKE;
    else if (playerStruct->transitionFlags != PLAYER_AVATAR_FLAG_ACRO_BIKE)
        return PLAYER_AVATAR_FLAG_ON_FOOT;
    else
        return PLAYER_AVATAR_FLAG_ACRO_BIKE;
}

bool8 MetatileBehavior_IsSurfableInSeafoamIslands(u16 metatileBehavior)
{
    if (MetatileBehavior_IsSurfableWaterOrUnderwater(metatileBehavior) != TRUE)
        return FALSE;
    if ((gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_SEAFOAM_ISLANDS_B3F)
          && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_SEAFOAM_ISLANDS_B3F))
     || (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_SEAFOAM_ISLANDS_B4F)
          && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_SEAFOAM_ISLANDS_B4F)))
    {
        return TRUE;
    }

    return FALSE;
}

static enum Direction GetAdjustedInitialDirection(struct InitialPlayerAvatarState *playerStruct, u8 transitionFlags, u16 metatileBehavior, enum MapType mapType)
{
    if (gPlayerFacingDirection != DIR_NONE)
    {
        enum Direction dir = gPlayerFacingDirection;
        gPlayerFacingDirection = DIR_NONE;
        return dir;
    }
    if (FlagGet(FLAG_DOING_PLAYER_SWITCH))
        return gSaveBlock2Ptr->player2FacingDirection;
    else if (FlagGet(FLAG_SYS_CRUISE_MODE) && mapType == MAP_TYPE_OCEAN_ROUTE)
        return DIR_EAST;
    else if (MetatileBehavior_IsDeepSouthWarp(metatileBehavior) == TRUE)
        return DIR_NORTH;
    else if (MetatileBehavior_IsNonAnimDoor(metatileBehavior) == TRUE || MetatileBehavior_IsDoor(metatileBehavior) == TRUE)
        return DIR_SOUTH;
    else if (MetatileBehavior_IsSouthArrowWarp(metatileBehavior) == TRUE)
        return DIR_NORTH;
    else if (MetatileBehavior_IsNorthArrowWarp(metatileBehavior) == TRUE)
        return DIR_SOUTH;
    else if (MetatileBehavior_IsWestArrowWarp(metatileBehavior) == TRUE)
        return DIR_EAST;
    else if (MetatileBehavior_IsEastArrowWarp(metatileBehavior) == TRUE)
        return DIR_WEST;
    else if (MetatileBehavior_IsDirectionalUpRightStairWarp(metatileBehavior) == TRUE || MetatileBehavior_IsDirectionalDownRightStairWarp(metatileBehavior) == TRUE)
        return DIR_WEST;
    else if (MetatileBehavior_IsDirectionalUpLeftStairWarp(metatileBehavior) == TRUE || MetatileBehavior_IsDirectionalDownLeftStairWarp(metatileBehavior) == TRUE)
        return DIR_EAST;
    else if ((playerStruct->transitionFlags == PLAYER_AVATAR_FLAG_UNDERWATER  && transitionFlags == PLAYER_AVATAR_FLAG_SURFING)
          || (playerStruct->transitionFlags == PLAYER_AVATAR_FLAG_SURFING && transitionFlags == PLAYER_AVATAR_FLAG_UNDERWATER))
        return playerStruct->direction;
    else if (MetatileBehavior_IsLadder(metatileBehavior) == TRUE)
        return playerStruct->direction;
    else
        return DIR_SOUTH;
}

static u16 GetCenterScreenMetatileBehavior(void)
{
    return MapGridGetMetatileBehaviorAt(gSaveBlock1Ptr->pos.x + MAP_OFFSET, gSaveBlock1Ptr->pos.y + MAP_OFFSET);
}

bool32 Overworld_IsBikingAllowed(void)
{
    if (!gMapHeader.allowCycling)
        return FALSE;
    else
        return TRUE;
}

// Flash level of 0 is fully bright
// Flash level of 1 is the largest flash radius
// Flash level of 7 is the smallest flash radius
// Flash level of 8 is fully black
void SetDefaultFlashLevel(void)
{
    if (!gMapHeader.cave)
        gSaveBlock1Ptr->flashLevel = 0;
    else if (FlagGet(FLAG_SYS_USE_FLASH))
        gSaveBlock1Ptr->flashLevel = 1;
    else
        gSaveBlock1Ptr->flashLevel = gMaxFlashLevel - 1;
}

void SetFlashLevel(s32 flashLevel)
{
    if (flashLevel < 0 || flashLevel > gMaxFlashLevel)
        flashLevel = 0;
    gSaveBlock1Ptr->flashLevel = flashLevel;
}

u8 GetFlashLevel(void)
{
    return gSaveBlock1Ptr->flashLevel;
}

void SetCurrentMapLayout(u16 mapLayoutId)
{
    gSaveBlock1Ptr->mapLayoutId = mapLayoutId;
    gMapHeader.mapLayout = GetMapLayout(mapLayoutId);
}

void SetObjectEventLoadFlag(u8 flag)
{
    sObjectEventLoadFlag = flag;
}

static bool16 ShouldLegendaryMusicPlayAtLocation(struct WarpData *warp)
{
    if (!FlagGet(FLAG_SYS_WEATHER_CTRL))
        return FALSE;
    if (warp->mapGroup == 0)
    {
        switch (warp->mapNum)
        {
        case MAP_NUM(MAP_LILYCOVE_CITY):
        case MAP_NUM(MAP_MOSSDEEP_CITY):
        case MAP_NUM(MAP_SOOTOPOLIS_CITY):
        case MAP_NUM(MAP_EVER_GRANDE_CITY):
        case MAP_NUM(MAP_ROUTE124):
        case MAP_NUM(MAP_ROUTE125):
        case MAP_NUM(MAP_ROUTE126):
        case MAP_NUM(MAP_ROUTE127):
        case MAP_NUM(MAP_ROUTE128):
            return TRUE;
        default:
            if (VarGet(VAR_SOOTOPOLIS_CITY_STATE) < 4)
                return FALSE;
            switch (warp->mapNum)
            {
            case MAP_NUM(MAP_ROUTE129):
            case MAP_NUM(MAP_ROUTE130):
            case MAP_NUM(MAP_ROUTE131):
                return TRUE;
            }
        }
    }
    return FALSE;
}

static bool16 NoMusicInSootopolisWithLegendaries(struct WarpData *warp)
{
    if (VarGet(VAR_SKY_PILLAR_STATE) != 1)
        return FALSE;
    else if (warp->mapGroup != MAP_GROUP(MAP_SOOTOPOLIS_CITY))
        return FALSE;
    else if (warp->mapNum == MAP_NUM(MAP_SOOTOPOLIS_CITY))
        return TRUE;
    else
        return FALSE;
}

static bool16 IsInfiltratedWeatherInstitute(struct WarpData *warp)
{
    if (VarGet(VAR_WEATHER_INSTITUTE_STATE))
        return FALSE;
    else if (warp->mapGroup != MAP_GROUP(MAP_ROUTE119_WEATHER_INSTITUTE_1F))
        return FALSE;
    else if (warp->mapNum == MAP_NUM(MAP_ROUTE119_WEATHER_INSTITUTE_1F)
     || warp->mapNum == MAP_NUM(MAP_ROUTE119_WEATHER_INSTITUTE_2F))
        return TRUE;
    else
        return FALSE;
}

static bool16 IsInfiltratedSpaceCenter(struct WarpData *warp)
{
    if (VarGet(VAR_MOSSDEEP_CITY_STATE) == 0)
        return FALSE;
    else if (VarGet(VAR_MOSSDEEP_CITY_STATE) > 2)
        return FALSE;
    else if (warp->mapGroup != MAP_GROUP(MAP_MOSSDEEP_CITY_SPACE_CENTER_1F))
        return FALSE;
    else if (warp->mapNum == MAP_NUM(MAP_MOSSDEEP_CITY_SPACE_CENTER_1F)
     || warp->mapNum == MAP_NUM(MAP_MOSSDEEP_CITY_SPACE_CENTER_2F))
        return TRUE;
    return FALSE;
}

static const u16 sNightMusicTable[END_MUS - START_MUS] =
{
    // example usage: [MUS_SOOTOPOLIS - START_MUS] = MUS_LITTLEROOT,
};

static u16 GetNightMusicFromTrack(u16 track)
{
    if (GetTimeOfDay() != TIME_NIGHT)
        return track;
    if (sNightMusicTable[track - START_MUS] >= START_MUS && sNightMusicTable[track - START_MUS] <= END_MUS)
        return sNightMusicTable[track - START_MUS];
    return track;
}

u16 GetLocationMusic(struct WarpData *warp)
{
    if (warp->mapGroup == MAP_GROUP(MAP_VOLCANION_CAVE_3F) && warp->mapNum == MAP_NUM(MAP_VOLCANION_CAVE_3F) && VarGet(VAR_VOLCANION_CAVE_3F_STATE) <= 1)
        return MUS_VOLCANION_CAVE_2F;
    if (NoMusicInSootopolisWithLegendaries(warp) == TRUE)
        return MUS_NONE;
    else if (ShouldLegendaryMusicPlayAtLocation(warp) == TRUE)
        return MUS_ABNORMAL_WEATHER;
    else if (IsInfiltratedSpaceCenter(warp) == TRUE)
        return MUS_ENCOUNTER_MAGMA;
    else if (IsInfiltratedWeatherInstitute(warp) == TRUE)
        return MUS_MT_CHIMNEY;

    const struct MapHeader *mapHeader = Overworld_GetMapHeaderByGroupAndId(warp->mapGroup, warp->mapNum);
    if (mapHeader->nightMusic != MUS_NONE && GetTimeOfDay() == TIME_NIGHT)
        return mapHeader->nightMusic;
    
    return mapHeader->music;
}

u16 GetCurrLocationDefaultMusic(void)
{
    u16 music;

    // Play the desert music only when the sandstorm is active on Route 111.
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_ROUTE111)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_ROUTE111)
     && GetSavedWeather() == WEATHER_SANDSTORM)
        return MUS_DESERT;

    music = GetLocationMusic(&gSaveBlock1Ptr->location);
    if (music != MUS_ROUTE118)
    {
        return music;
    }
    else
    {
        if (gSaveBlock1Ptr->pos.x < 24)
            return MUS_ROUTE110;
        else
            return MUS_ROUTE119;
    }
}

u16 GetWarpDestinationMusic(void)
{
    u16 music = GetLocationMusic(&sWarpDestination);
    if (music != MUS_ROUTE118)
    {
        return music;
    }
    else
    {
        if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_MAUVILLE_CITY)
         && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_MAUVILLE_CITY))
            return MUS_ROUTE110;
        else
            return MUS_ROUTE119;
    }
}

void Overworld_ResetMapMusic(void)
{
    ResetMapMusic();
}

void Overworld_PlaySpecialMapMusic(void)
{
    u16 music = GetCurrLocationDefaultMusic();

    if (gDisableMapMusicChangeOnMapLoad == MUSIC_DISABLE_STOP)
    {
        StopMapMusic();
        return;
    }
    if (gDisableMapMusicChangeOnMapLoad == MUSIC_DISABLE_KEEP)
        return;

    if (music != MUS_ABNORMAL_WEATHER && music != MUS_NONE)
    {
        if (gSaveBlock1Ptr->savedMusic)
            music = gSaveBlock1Ptr->savedMusic;
        else if (GetCurrentMapType() == MAP_TYPE_UNDERWATER)
            music = MUS_UNDERWATER;
        // else if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        //     music = (IS_FRLG ? MUS_RG_SURF : MUS_SURF);
    }

    music = GetNightMusicFromTrack(music);

    if (music != GetCurrentMapMusic())
        PlayNewMapMusic(music);
}

void Overworld_SetSavedMusic(u16 songNum)
{
    gSaveBlock1Ptr->savedMusic = songNum;
}

void Overworld_ClearSavedMusic(void)
{
    gSaveBlock1Ptr->savedMusic = MUS_DUMMY;
}

static void TransitionMapMusic(void)
{
    if (gDisableMapMusicChangeOnMapLoad == MUSIC_DISABLE_STOP)
    {
        StopMapMusic();
        return;
    }
    if (gDisableMapMusicChangeOnMapLoad == MUSIC_DISABLE_KEEP)
        return;

    if (FlagGet(FLAG_DONT_TRANSITION_MUSIC) != TRUE)
    {
        u16 newMusic = GetWarpDestinationMusic();
        u16 currentMusic = GetCurrentMapMusic();
        if (newMusic != MUS_ABNORMAL_WEATHER && newMusic != MUS_NONE)
        {
            if (currentMusic == MUS_UNDERWATER || currentMusic == (IS_FRLG ? MUS_RG_SURF : MUS_SURF))
                return;
            // if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
            //     newMusic = (IS_FRLG ? MUS_RG_SURF : MUS_SURF);
        }
        newMusic = GetNightMusicFromTrack(newMusic);
        if (newMusic != currentMusic)
        {
            if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_MACH_BIKE | PLAYER_AVATAR_FLAG_ACRO_BIKE))
                FadeOutAndFadeInNewMapMusic(newMusic, 4, 4);
            else
                FadeOutAndPlayNewMapMusic(newMusic, 8);
        }
    }
}

void Overworld_ChangeMusicToDefault(void)
{
    u16 currentMusic = GetCurrentMapMusic();
    if (currentMusic != GetCurrLocationDefaultMusic())
        FadeOutAndPlayNewMapMusic(GetCurrLocationDefaultMusic(), 8);
}

void Overworld_ChangeMusicTo(u16 newMusic)
{
    u16 currentMusic = GetCurrentMapMusic();
    if (currentMusic != newMusic && currentMusic != MUS_ABNORMAL_WEATHER)
        FadeOutAndPlayNewMapMusic(newMusic, 8);
}

u8 GetMapMusicFadeoutSpeed(void)
{
    const struct MapHeader *mapHeader = GetDestinationWarpMapHeader();
    if (IsMapTypeIndoors(mapHeader->mapType) == TRUE)
        return 2;
    else
        return 4;
}

void TryFadeOutOldMapMusic(void)
{
    u16 currentMusic = GetCurrentMapMusic();
    u16 warpMusic = GetNightMusicFromTrack(GetWarpDestinationMusic());
    if (FlagGet(FLAG_DONT_TRANSITION_MUSIC) != TRUE && warpMusic != GetCurrentMapMusic())
    {
        if (currentMusic == MUS_SURF
            && VarGet(VAR_SKY_PILLAR_STATE) == 2
            && gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_SOOTOPOLIS_CITY)
            && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_SOOTOPOLIS_CITY)
            && sWarpDestination.mapGroup == MAP_GROUP(MAP_SOOTOPOLIS_CITY)
            && sWarpDestination.mapNum == MAP_NUM(MAP_SOOTOPOLIS_CITY)
            && sWarpDestination.x == 29
            && sWarpDestination.y == 53)
            return;
        FadeOutMapMusic(GetMapMusicFadeoutSpeed());
    }
}

bool8 BGMusicStopped(void)
{
    return IsNotWaitingForBGMStop();
}

void Overworld_FadeOutMapMusic(void)
{
    FadeOutMapMusic(4);
}

static bool32 ShouldPlayVanillaAmbientCry(void)
{
    switch (OW_AMBIENT_CRIES)
    {
    case OW_AMBIENT_CRIES_VANILLA:
        return TRUE;
    case OW_AMBIENT_CRIES_OWE_PRIORITY:
        return !TryPlayAmbientCryOWE();
    case OW_AMBIENT_CRIES_OWE_ONLY:
        TryPlayAmbientCryOWE();
        return FALSE;
    case OW_AMBIENT_CRIES_NONE:
    default:
        return FALSE;
    }
}

static void PlayAmbientCry(void)
{
    if (!ShouldPlayVanillaAmbientCry())
        return;
    
    s16 x, y;
    s8 pan;
    s8 volume;

    PlayerGetDestCoords(&x, &y);
    if (sIsAmbientCryWaterMon == TRUE
     && !MetatileBehavior_IsSurfableWaterOrUnderwater(MapGridGetMetatileBehaviorAt(x, y)))
        return;
    pan = (Random() % 88) + 212;
    volume = (Random() % 30) + 50;

    if (gDisableMapMusicChangeOnMapLoad == MUSIC_DISABLE_STOP)
    {
        StopMapMusic();
        return;
    }
    if (gDisableMapMusicChangeOnMapLoad == MUSIC_DISABLE_KEEP)
        return;

    PlayCry_NormalNoDucking(sAmbientCrySpecies, pan, volume, CRY_PRIORITY_AMBIENT);
}

// States for UpdateAmbientCry
enum {
    AMB_CRY_INIT,
    AMB_CRY_FIRST,
    AMB_CRY_RESET,
    AMB_CRY_WAIT,
    AMB_CRY_IDLE,
};

void UpdateAmbientCry(s16 *state, u16 *delayCounter)
{
    u8 i, monsCount, divBy;

    switch (*state)
    {
    case AMB_CRY_INIT:
        // This state will be revisited whenever ResetFieldTasksArgs is called (which happens on map transition)
        if (sAmbientCrySpecies == SPECIES_NONE)
            *state = AMB_CRY_IDLE;
        else
            *state = AMB_CRY_FIRST;
        break;
    case AMB_CRY_FIRST:
        // It takes between 1200-3599 frames (~20-60 seconds) to play the first ambient cry after entering a map
        *delayCounter = (Random() % 2400) + 1200;
        *state = AMB_CRY_WAIT;
        break;
    case AMB_CRY_RESET:
        divBy = 1;
        monsCount = CalculatePlayerPartyCount();
        for (i = 0; i < monsCount; i++)
        {
            if (!GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SANITY_IS_EGG)
                && GetMonAbility(&gParties[B_TRAINER_PLAYER][0]) == ABILITY_SWARM)
            {
                divBy = 2;
                break;
            }
        }
        // Ambient cries after the first one take between 1200-2399 frames (~20-40 seconds)
        // If the player has a Pokémon with the ability Swarm in their party, the time is halved to 600-1199 frames (~10-20 seconds)
        *delayCounter = ((Random() % 1200) + 1200) / divBy;
        *state = AMB_CRY_WAIT;
        break;
    case AMB_CRY_WAIT:
        if (--(*delayCounter) == 0)
        {
            PlayAmbientCry();
            *state = AMB_CRY_RESET;
        }
        break;
    case AMB_CRY_IDLE:
        // No land/water Pokémon on this map
        break;
    }
}

static void ChooseAmbientCrySpecies(void)
{
    if ((gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_ROUTE130)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_ROUTE130))
     && !IsMirageIslandPresent())
    {
        // Only play water Pokémon cries on this route
        // when Mirage Island is not present
        sIsAmbientCryWaterMon = TRUE;
        sAmbientCrySpecies = GetLocalWaterMon();
    }
    else
    {
        sAmbientCrySpecies = GetLocalWildMon(&sIsAmbientCryWaterMon);
    }
}

enum MapType GetMapTypeByGroupAndId(s8 mapGroup, s8 mapNum)
{
    return Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum)->mapType;
}

enum MapType GetMapTypeByWarpData(struct WarpData *warp)
{
    return GetMapTypeByGroupAndId(warp->mapGroup, warp->mapNum);
}

enum MapType GetCurrentMapType(void)
{
    return GetMapTypeByWarpData(&gSaveBlock1Ptr->location);
}

enum MapType GetLastUsedWarpMapType(void)
{
    return GetMapTypeByWarpData(&gLastUsedWarp);
}

mapsec_u8_t GetLastUsedWarpMapSectionId(void)
{
    return Overworld_GetMapHeaderByGroupAndId(gLastUsedWarp.mapGroup, gLastUsedWarp.mapNum)->regionMapSectionId;
}

bool8 IsMapTypeOutdoors(enum MapType mapType)
{
    if (mapType == MAP_TYPE_ROUTE
     || mapType == MAP_TYPE_TOWN
     || mapType == MAP_TYPE_UNDERWATER
     || mapType == MAP_TYPE_CITY
     || mapType == MAP_TYPE_OCEAN_ROUTE)
        return TRUE;
    else
        return FALSE;
}

bool8 Overworld_MapTypeAllowsTeleportAndFly(enum MapType mapType)
{
    if (mapType == MAP_TYPE_ROUTE
     || mapType == MAP_TYPE_TOWN
     || mapType == MAP_TYPE_OCEAN_ROUTE
     || mapType == MAP_TYPE_CITY)
        return TRUE;
    else
        return FALSE;
}

bool8 IsMapTypeIndoors(enum MapType mapType)
{
    if (mapType == MAP_TYPE_INDOOR
     || mapType == MAP_TYPE_SECRET_BASE)
        return TRUE;
    else
        return FALSE;
}

mapsec_u8_t GetSavedWarpRegionMapSectionId(void)
{
    return Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->dynamicWarp.mapGroup, gSaveBlock1Ptr->dynamicWarp.mapNum)->regionMapSectionId;
}

mapsec_u8_t GetCurrentRegionMapSectionId(void)
{
    return Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum)->regionMapSectionId;
}

enum MapBattleScene GetCurrentMapBattleScene(void)
{
    return Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum)->battleType;
}

static void InitOverworldBgs(void)
{
    InitBgsFromTemplates(0, sOverworldBgTemplates, ARRAY_COUNT(sOverworldBgTemplates));
    SetBgAttribute(1, BG_ATTR_MOSAIC, 1);
    SetBgAttribute(2, BG_ATTR_MOSAIC, 1);
    SetBgAttribute(3, BG_ATTR_MOSAIC, 1);
    gOverworldTilemapBuffer_Bg1 = AllocZeroed(BG_SCREEN_SIZE);
    gOverworldTilemapBuffer_Bg2 = AllocZeroed(BG_SCREEN_SIZE);
    gOverworldTilemapBuffer_Bg3 = AllocZeroed(BG_SCREEN_SIZE);
    SetBgTilemapBuffer(1, gOverworldTilemapBuffer_Bg1);
    SetBgTilemapBuffer(2, gOverworldTilemapBuffer_Bg2);
    SetBgTilemapBuffer(3, gOverworldTilemapBuffer_Bg3);
    InitStandardTextBoxWindows();
}

static void InitOverworldBgs_NoResetHeap(void)
{
    ResetBgsAndClearDma3BusyFlags(FALSE);
    InitBgsFromTemplates(0, sOverworldBgTemplates, NELEMS(sOverworldBgTemplates));
    SetBgAttribute(1, BG_ATTR_MOSAIC, TRUE);
    SetBgAttribute(2, BG_ATTR_MOSAIC, TRUE);
    SetBgAttribute(3, BG_ATTR_MOSAIC, TRUE);
    gOverworldTilemapBuffer_Bg1 = AllocZeroed(BG_SCREEN_SIZE);
    gOverworldTilemapBuffer_Bg2 = AllocZeroed(BG_SCREEN_SIZE);
    gOverworldTilemapBuffer_Bg3 = AllocZeroed(BG_SCREEN_SIZE);
    SetBgTilemapBuffer(1, gOverworldTilemapBuffer_Bg1);
    SetBgTilemapBuffer(2, gOverworldTilemapBuffer_Bg2);
    SetBgTilemapBuffer(3, gOverworldTilemapBuffer_Bg3);
    InitStandardTextBoxWindows();
    InitTextBoxGfxAndPrinters();
    InitFieldMessageBox();
}

void CleanupOverworldWindowsAndTilemaps(void)
{
    ClearMirageTowerPulseBlendEffect();
    FreeAllOverworldWindowBuffers();
    TRY_FREE_AND_SET_NULL(gOverworldTilemapBuffer_Bg3);
    TRY_FREE_AND_SET_NULL(gOverworldTilemapBuffer_Bg2);
    TRY_FREE_AND_SET_NULL(gOverworldTilemapBuffer_Bg1);
}

static void ResetSafariZoneFlag_(void)
{
    ResetSafariZoneFlag();
}

bool32 IsOverworldLinkActive(void)
{
    if (gMain.callback1 == CB1_OverworldLink)
        return TRUE;
    else
        return FALSE;
}

bool32 IsTagTeamTrialsLinkActive(void)
{
    if (gMain.callback3 == CB1_OverworldLink)
        return TRUE;
    else
        return FALSE;
}

static void DoCB1_Overworld(u16 newKeys, u16 heldKeys)
{
    struct FieldInput inputStruct;

    UpdatePlayerAvatarTransitionState();
    FieldClearPlayerInput(&inputStruct);
    FieldGetPlayerInput(&inputStruct, newKeys, heldKeys);
    CancelSignPostMessageBox(&inputStruct);
    if (!ArePlayerFieldControlsLocked())
    {
        if (ProcessPlayerFieldInput(&inputStruct) == 1)
        {
            LockPlayerFieldControls();
            HideMapNamePopUpWindow();
        }
        else
        {
            PlayerStep(inputStruct.dpadDirection, newKeys, heldKeys);
        }

        // if (IsPlayerStandingStill())
        // {
        //     if (gStandingStillCounter > 0)
        //     {
        //         gStandingStillCounter--;
        //         if (gStandingStillCounter == 0)
        //             EnqueuePlayer2CommandToSend(P2_CMD_SYNC_POSITION, gSaveBlock1Ptr->pos.x, gSaveBlock1Ptr->pos.y, gObjectEvents[gPlayerAvatar.objectEventId].facingDirection);
        //     }
        // }
        // else
        //     gStandingStillCounter = 10;
        
    }
    // If stop running but keep holding B -> fix follower frame.
    if (PlayerHasFollowerNPC() && (gPlayerAvatar.flags & PLAYER_AVATAR_FLAG_ON_FOOT) && IsPlayerStandingStill())
        ObjectEventSetHeldMovement(&gObjectEvents[GetFollowerNPCObjectId()], GetFaceDirectionAnimNum(gObjectEvents[GetFollowerNPCObjectId()].facingDirection));
}

void CB1_Overworld(void)
{
    if (gMain.callback2 == CB2_Overworld)
        DoCB1_Overworld(gMain.newKeys, gMain.heldKeys);
}

#define TINT_NIGHT Q_8_8(0.456) | Q_8_8(0.456) << 8 | Q_8_8(0.615) << 16

const struct BlendSettings gTimeOfDayBlend[] =
{
    [TIME_MORNING] = {.coeff = 4,  .blendColor = 0xA8B0E0,   .isTint = TRUE},
    [TIME_DAY]     = {.coeff = 0,  .blendColor = 0,          .isTint = FALSE},
    [TIME_EVENING] = {.coeff = 4,  .blendColor = 0xA8B0E0,   .isTint = TRUE},
    [TIME_NIGHT]   = {.coeff = 10, .blendColor = TINT_NIGHT, .isTint = TRUE},
};

#define DEFAULT_WEIGHT 256
#define TIME_BLEND_WEIGHT(begin, end) (DEFAULT_WEIGHT - SAFE_DIV((DEFAULT_WEIGHT * ((hours - begin) * MINUTES_PER_HOUR + minutes)), ((end - begin) * MINUTES_PER_HOUR)))

#define MORNING_HOUR_MIDDLE (MORNING_HOUR_BEGIN + ((MORNING_HOUR_END - MORNING_HOUR_BEGIN) / 2))

void UpdateTimeOfDay(void)
{
    s32 hours, minutes;
    RtcCalcLocalTime();
    hours = sHoursOverride ? sHoursOverride : gLocalTime.hours;
    minutes = sHoursOverride ? 0 : gLocalTime.minutes;

    if (IsBetweenHours(hours, MORNING_HOUR_BEGIN, MORNING_HOUR_MIDDLE)) // night->morning
    {
        gTimeBlend.startBlend = gTimeOfDayBlend[TIME_NIGHT];
        gTimeBlend.endBlend = gTimeOfDayBlend[TIME_MORNING];
        gTimeBlend.weight = TIME_BLEND_WEIGHT(MORNING_HOUR_BEGIN, MORNING_HOUR_MIDDLE);
        gTimeBlend.altWeight = (DEFAULT_WEIGHT - gTimeBlend.weight) / 2;
        gTimeOfDay = TIME_MORNING;
    }
    else if (IsBetweenHours(hours, MORNING_HOUR_MIDDLE, MORNING_HOUR_END)) // morning->day
    {
        gTimeBlend.startBlend = gTimeOfDayBlend[TIME_MORNING];
        gTimeBlend.endBlend = gTimeOfDayBlend[TIME_DAY];
        gTimeBlend.weight = TIME_BLEND_WEIGHT(MORNING_HOUR_MIDDLE, MORNING_HOUR_END);
        gTimeBlend.altWeight = (DEFAULT_WEIGHT - gTimeBlend.weight) / 2 + (DEFAULT_WEIGHT / 2);
        gTimeOfDay = TIME_MORNING;
    }
    else if (IsBetweenHours(hours, EVENING_HOUR_BEGIN, EVENING_HOUR_END)) // evening
    {
        gTimeBlend.startBlend = gTimeOfDayBlend[TIME_DAY];
        gTimeBlend.endBlend = gTimeOfDayBlend[TIME_EVENING];
        gTimeBlend.weight = TIME_BLEND_WEIGHT(EVENING_HOUR_BEGIN, EVENING_HOUR_END);
        gTimeBlend.altWeight = gTimeBlend.weight / 2 + (DEFAULT_WEIGHT / 2);
        gTimeOfDay = TIME_EVENING;
    }
    else if (IsBetweenHours(hours, NIGHT_HOUR_BEGIN, NIGHT_HOUR_BEGIN + 1)) // evening->night
    {
        gTimeBlend.startBlend = gTimeOfDayBlend[TIME_EVENING];
        gTimeBlend.endBlend = gTimeOfDayBlend[TIME_NIGHT];
        gTimeBlend.weight = TIME_BLEND_WEIGHT(NIGHT_HOUR_BEGIN, NIGHT_HOUR_BEGIN + 1);
        gTimeBlend.altWeight = gTimeBlend.weight / 2;
        gTimeOfDay = TIME_NIGHT;
    }
    else if (IsBetweenHours(hours, NIGHT_HOUR_BEGIN, NIGHT_HOUR_END)) // night
    {
        gTimeBlend.weight = DEFAULT_WEIGHT;
        gTimeBlend.altWeight = 0;
        gTimeBlend.startBlend = gTimeBlend.endBlend = gTimeOfDayBlend[TIME_NIGHT];
        gTimeOfDay = TIME_NIGHT;
    }
    else // day
    {
        gTimeBlend.weight = gTimeBlend.altWeight = DEFAULT_WEIGHT;
        gTimeBlend.startBlend = gTimeBlend.endBlend = gTimeOfDayBlend[TIME_DAY];
        gTimeOfDay = TIME_DAY;
    }
}

#undef MORNING_HOUR_MIDDLE
#undef TIME_BLEND_WEIGHT
#undef DEFAULT_WEIGHT

// Whether a map type is naturally lit/outside
bool32 MapHasNaturalLight(enum MapType mapType)
{
    return (OW_ENABLE_DNS
         && (mapType == MAP_TYPE_TOWN
          || mapType == MAP_TYPE_CITY
          || mapType == MAP_TYPE_ROUTE
          || mapType == MAP_TYPE_OCEAN_ROUTE));
}

bool32 CurrentMapHasShadows(void)
{
    // Add all conditionals here for maps that shouldn't have shadows
    // By default only cave maps are excluded from having shadows under object events
    return (gMapHeader.mapType != MAP_TYPE_UNDERGROUND);
}

// Update & mix day / night bg palettes (into unfaded)
void UpdateAltBgPalettes(u16 palettes)
{
    const struct Tileset *primary = gMapHeader.mapLayout->primaryTileset;
    const struct Tileset *secondary = gMapHeader.mapLayout->secondaryTileset;
    u32 i = 1;
    if (!MapHasNaturalLight(gMapHeader.mapType))
        return;
    palettes &= ~((1 << GetNumPalsInPrimary(gMapHeader.mapLayout)) - 1) | primary->swapPalettes;
    palettes &= ((1 << GetNumPalsInPrimary(gMapHeader.mapLayout)) - 1) | (secondary->swapPalettes << GetNumPalsInPrimary(gMapHeader.mapLayout));
    palettes &= PALETTES_MAP ^ (1 << 0); // don't blend palette 0, [13,15]
    palettes >>= 1; // start at palette 1
    if (!palettes)
        return;
    while (palettes)
    {
        if (palettes & 1)
        {
            if (i < GetNumPalsInPrimary(gMapHeader.mapLayout))
                AvgPaletteWeighted(&((u16 *)primary->palettes)[i * 16], &((u16 *)primary->palettes)[((i + 9) % 16) * 16], gPlttBufferUnfaded + i * 16, gTimeBlend.altWeight);
            else
                AvgPaletteWeighted(&((u16 *)secondary->palettes)[i * 16], &((u16 *)secondary->palettes)[((i + 9) % 16) * 16], gPlttBufferUnfaded + i * 16, gTimeBlend.altWeight);
        }
        i++;
        palettes >>= 1;
    }
}

void UpdatePalettesWithTime(u32 palettes)
{
    if (!MapHasNaturalLight(gMapHeader.mapType))
        return;
    u32 i;
    u32 mask = 1 << 16;
    if (palettes >= (1 << 16))
        for (i = 0; i < 16; i++, mask <<= 1)
        {
            if (IS_BLEND_IMMUNE_TAG(GetSpritePaletteTagByPaletteNum(i)))
                palettes &= ~(mask);
        }

    palettes &= PALETTES_MAP | PALETTES_OBJECTS; // Don't blend UI pals
    if (!palettes)
        return;
    TimeMixPalettes(palettes, gPlttBufferUnfaded, gPlttBufferFaded, &gTimeBlend.startBlend, &gTimeBlend.endBlend, gTimeBlend.weight);
}

u8 UpdateSpritePaletteWithTime(u8 paletteNum)
{
    if (MapHasNaturalLight(gMapHeader.mapType)
     && !IS_BLEND_IMMUNE_TAG(GetSpritePaletteTagByPaletteNum(paletteNum)))
        TimeMixPalettes(1, &gPlttBufferUnfaded[OBJ_PLTT_ID(paletteNum)], &gPlttBufferFaded[OBJ_PLTT_ID(paletteNum)], &gTimeBlend.startBlend, &gTimeBlend.endBlend, gTimeBlend.weight);
    return paletteNum;
}

static void OverworldBasic(void)
{
    ScriptContext_RunScript();
    RunTasks();
    AnimateSprites();
    CameraUpdate();
    UpdateCameraPanning();
    BuildOamBuffer();
    UpdatePaletteFade();
    UpdateTilesetAnimations();
    DoScheduledBgTilemapCopiesToVram();
    // Every minute if no palette fade is active, update TOD blending as needed
    if (!gPaletteFade.active && --gTimeUpdateCounter <= 0)
    {
        struct TimeBlendSettings cachedBlend = gTimeBlend;
        u32 *bld0 = (u32*)&cachedBlend;
        u32 *bld1 = (u32*)&gTimeBlend;
        gTimeUpdateCounter = (SECONDS_PER_MINUTE * 60 / FakeRtc_GetSecondsRatio());
        UpdateTimeOfDay();
        FormChangeTimeUpdate();
        if (MapHasNaturalLight(gMapHeader.mapType) &&
           (bld0[0] != bld1[0]
         || bld0[1] != bld1[1]
         || bld0[2] != bld1[2]))
        {
            ApplyWeatherColorMapIfIdle(gWeatherPtr->colorMapIndex);
        }
    }
    UpdateOverworldWildEncounter();
}

// This CB2 is used when starting
void CB2_OverworldBasic(void)
{
    OverworldBasic();
}

void CB2_Overworld(void)
{
    bool32 fading = (gPaletteFade.active != 0);
    if (fading)
        SetVBlankCallback(NULL);
    OverworldBasic();
    if (fading)
    {
        SetFieldVBlankCallback();
        return;
    }
}

void SetMainCallback1(MainCallback cb)
{
    gMain.callback1 = cb;
}

void SetMainCallback3(MainCallback cb)
{
    gMain.callback3 = cb;
}

static bool8 RunFieldCallback(void)
{
    if (gFieldCallback2)
    {
        if (!gFieldCallback2())
        {
            return FALSE;
        }
        else
        {
            gFieldCallback2 = NULL;
            gFieldCallback = NULL;
        }
    }
    else
    {
        if (gFieldCallback)
            gFieldCallback();
        else
            FieldCB_DefaultWarpExit();

        gFieldCallback = NULL;
    }

    return TRUE;
}

void CB2_NewGame(void)
{
    FieldClearVBlankHBlankCallbacks();
    StopMapMusic();
    ResetSafariZoneFlag_();
    NewGameInitData();
    ResetInitialPlayerAvatarState();
    PlayTimeCounter_Start();
    ScriptContext_Init();
    UnlockPlayerFieldControls();
    gFieldCallback = FieldCB_WarpExitFadeFromBlack;
    gFieldCallback2 = NULL;
    DoMapLoadLoop(&gMain.state);
    SetFieldVBlankCallback();
    SetMainCallback1(CB1_Overworld);
    SetMainCallback2(CB2_Overworld);
#if OW_USE_FAKE_RTC
    // Wall clock now track local time so we set it to 10AM to match initial wall clock time
    RtcCalcLocalTimeOffset(0, 10, 0, 0);
#endif
}

void CB2_WhiteOut(void)
{
    u8 state;

    if (++gMain.state >= 120)
    {
        FieldClearVBlankHBlankCallbacks();
        StopMapMusic();
        ResetSafariZoneFlag_();
        DoWhiteOut();
        ResetInitialPlayerAvatarState();
        ScriptContext_Init();
        UnlockPlayerFieldControls();
        if (IsWhiteoutCutscene())
            gFieldCallback = FieldCB_RushInjuredPokemonToCenter;
        else
            gFieldCallback = FieldCB_WarpExitFadeFromBlack;
        state = 0;
        SetFollowerNPCData(FNPC_DATA_SURF_BLOB, FNPC_SURF_BLOB_NONE);
        DoMapLoadLoop(&state);
        SetFieldVBlankCallback();
        SetMainCallback1(CB1_Overworld);
        SetMainCallback2(CB2_Overworld);
    }
}

void CB2_LoadMap(void)
{
    FieldClearVBlankHBlankCallbacks();
    ScriptContext_Init();
    UnlockPlayerFieldControls();
    SetMainCallback1(NULL);
    SetMainCallback2(CB2_DoChangeMap);
    gMain.savedCallback = CB2_LoadMap2;
}

static void CB2_LoadMap2(void)
{
    DoMapLoadLoop(&gMain.state);
    SetFieldVBlankCallback();
    SetMainCallback1(CB1_Overworld);
    SetMainCallback2(CB2_Overworld);
}

void CB2_ReturnToFieldContestHall(void)
{
    if (!gMain.state)
    {
        FieldClearVBlankHBlankCallbacks();
        ScriptContext_Init();
        UnlockPlayerFieldControls();
        SetMainCallback1(NULL);
    }
    if (LoadMapInStepsLocal(&gMain.state, TRUE))
    {
        SetFieldVBlankCallback();
        SetMainCallback1(CB1_Overworld);
        SetMainCallback2(CB2_Overworld);
    }
}

void CB2_ReturnToFieldCableClub(void)
{
    FieldClearVBlankHBlankCallbacks();
    gFieldCallback = FieldCB_ReturnToFieldWirelessLink;
    SetMainCallback2(CB2_LoadMapOnReturnToFieldCableClub);
}

static void CB2_LoadMapOnReturnToFieldCableClub(void)
{
    if (LoadMapInStepsLink(&gMain.state))
    {
        SetFieldVBlankCallback();
        SetMainCallback3(CB1_OverworldLink);
        ResetAllMultiplayerState();
        SetMainCallback2(CB2_Overworld);
    }
}

void CB2_ReturnToField(void)
{
    if (IsTagTeamTrialsLinkActive() == TRUE)
    {
        SetMainCallback2(CB2_ReturnToFieldLink);
    }
    else
    {
        FieldClearVBlankHBlankCallbacks();
        SetMainCallback2(CB2_ReturnToFieldLocal);
    }
}

static void CB2_ReturnToFieldLocal(void)
{
    if (ReturnToFieldLocal(&gMain.state))
    {
        SetFieldVBlankCallback();
        SetMainCallback2(CB2_Overworld);
    }
}

void CB2_ReturnToFieldLink(void)
{
    StartSendingKeysToLink();
    SetMainCallback1(CB1_Overworld);
    SetMainCallback3(CB1_OverworldLink);
    if (!Overworld_IsRecvQueueAtMax() && ReturnToFieldLink(&gMain.state))
    {
        FlagClear(FLAG_RETURNING_TO_FIELD_LINK);
        SetMainCallback2(CB2_Overworld);
    }
}

void CB2_ReturnToFieldFromMultiplayer(void)
{
    FieldClearVBlankHBlankCallbacks();
    StopMapMusic();
    SetMainCallback1(CB1_OverworldLink);
    ResetAllMultiplayerState();

    if (gWirelessCommType != 0)
        gFieldCallback = FieldCB_ReturnToFieldWirelessLink;
    else
        gFieldCallback = FieldCB_ReturnToFieldCableLink;

    ScriptContext_Init();
    UnlockPlayerFieldControls();
    CB2_ReturnToField();
}

void CB2_ReturnToFieldWithOpenMenu(void)
{
    DebugPrintf("CB2_ReturnToFieldWithOpenMenu");
    FieldClearVBlankHBlankCallbacks();
    gFieldCallback2 = FieldCB_ReturnToFieldOpenStartMenu;
    CB2_ReturnToField();
}

void CB2_ReturnToFieldContinueScript(void)
{
    FieldClearVBlankHBlankCallbacks();
    gFieldCallback = FieldCB_ContinueScript;
    CB2_ReturnToField();
}

void CB2_ReturnToFieldContinueScriptPlayMapMusic(void)
{
    DebugPrintf("CB2_ReturnToFieldContinueScriptPlayMapMusic");
    FieldClearVBlankHBlankCallbacks();
    gFieldCallback = FieldCB_ContinueScriptHandleMusic;
    CB2_ReturnToField();
}

void CB2_ReturnToFieldFadeFromBlack(void)
{
    FieldClearVBlankHBlankCallbacks();
    gFieldCallback = FieldCB_WarpExitFadeFromBlack;
    CB2_ReturnToField();
}

static void FieldCB_FadeTryShowMapPopup(void)
{
    if (gMapHeader.showMapName == TRUE && SecretBaseMapPopupEnabled() == TRUE)
        ShowMapNamePopup();
    FieldCB_WarpExitFadeFromBlack();
}

void CB2_ContinueSavedGame(void)
{
    u8 trainerHillMapId;

    FieldClearVBlankHBlankCallbacks();
    StopMapMusic();
    ResetSafariZoneFlag_();
    if (gSaveFileStatus == SAVE_STATUS_ERROR)
        ResetWinStreaks();

    LoadSaveblockMapHeader();
    ClearDiveAndHoleWarps();
    trainerHillMapId = GetCurrentTrainerHillMapId();
    if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_FLOOR)
        LoadBattlePyramidFloorObjectEventScripts();
    else if (trainerHillMapId != 0 && trainerHillMapId != TRAINER_HILL_ENTRANCE)
        LoadTrainerHillFloorObjectEventScripts();
    else
        LoadSaveblockObjEventScripts();

    UnfreezeObjectEvents();
    DoTimeBasedEvents();
    UpdateMiscOverworldStates();
    if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_FLOOR)
        InitBattlePyramidMap(TRUE);
    else if (trainerHillMapId != 0)
        InitTrainerHillMap();
    else
        InitMapFromSavedGame();

    PlayTimeCounter_Start();
    ScriptContext_Init();
    UnlockPlayerFieldControls();
    gExitStairsMovementDisabled = TRUE;
    InitMatchCallCounters();
    if (UseContinueGameWarp() == TRUE)
    {
        ClearContinueGameWarpStatus();
        SetWarpDestinationToContinueGameWarp();
        WarpIntoMap();
        TryPutTodaysRivalTrainerOnAir();
        SetMainCallback2(CB2_LoadMap);
    }
    else
    {
        TryPutTodaysRivalTrainerOnAir();
        gFieldCallback = FieldCB_FadeTryShowMapPopup;
        SetMainCallback1(CB1_Overworld);
        CB2_ReturnToField();
    }
}

static void FieldClearVBlankHBlankCallbacks(void)
{
    if (UsedPokemonCenterWarp() == TRUE)
        CloseLink();

    if (gWirelessCommType != 0)
    {
        EnableInterrupts(INTR_FLAG_VBLANK | INTR_FLAG_VCOUNT | INTR_FLAG_TIMER3 | INTR_FLAG_SERIAL);
        DisableInterrupts(INTR_FLAG_HBLANK);
    }
    else
    {
        u16 savedIme = REG_IME;
        REG_IME = 0;
        REG_IE &= ~INTR_FLAG_HBLANK;
        REG_IE |= INTR_FLAG_VBLANK;
        REG_IME = savedIme;
    }

    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
}

static void SetFieldVBlankCallback(void)
{
    SetVBlankCallback(VBlankCB_Field);
}

static void VBlankCB_Field(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    ScanlineEffect_InitHBlankDmaTransfer();
    FieldUpdateBgTilemapScroll();
    TransferPlttBuffer();
    TransferTilesetAnimsBuffer();
}

static void InitCurrentFlashLevelScanlineEffect(void)
{
    u8 flashLevel;

    if (FlagGet(FLAG_DONT_FADE_IN_MAP))
    {
        SetFlashScanlineEffectWindowBoundary(&gScanlineEffectRegBuffers[0][0], DISPLAY_HEIGHT, 0, DISPLAY_WIDTH);
        ScanlineEffect_SetParams(sFlashEffectParams);
    }
    else if (InBattlePyramid())
    {
        WriteBattlePyramidViewScanlineEffectBuffer();
        ScanlineEffect_SetParams(sFlashEffectParams);
    }
    else if ((flashLevel = GetFlashLevel()))
    {
        WriteFlashScanlineEffectBuffer(flashLevel);
        ScanlineEffect_SetParams(sFlashEffectParams);
    }
}

static bool32 LoadMapInStepsLink(u8 *state)
{
    switch (*state)
    {
    case 0:
        struct LinkPlayer linkPlayer = gLinkPlayers[GetMultiplayerId() ^ 1];
        gSaveBlock2Ptr->player2Gender = linkPlayer.gender;
        SetPlayer2Pos(gSaveBlock1Ptr->location.mapGroup,
                    gSaveBlock1Ptr->location.mapNum,
                    linkPlayer.x,
                    linkPlayer.y,
                    linkPlayer.facingDirection,
                    3);

        InitOverworldBgs();
        ScriptContext_Init();
        UnlockPlayerFieldControls();
        ResetMirageTowerAndSaveBlockPtrs();
        ResetScreenForMapLoad();
        (*state)++;
        break;
    case 1:
        gExitStairsMovementDisabled = FALSE;
        LoadMapFromWarp(TRUE);
        (*state)++;
        break;
    case 2:
        ResumeMap(TRUE);
        (*state)++;
        break;
    case 3:
        // OffsetCameraFocusByLinkPlayerId();
        InitObjectEventsLocal();
        // SpawnLinkPlayers();
        // SetCameraToTrackGuestPlayer();
        SetCameraToTrackPlayer();
        (*state)++;
        break;
    case 4:
        InitCurrentFlashLevelScanlineEffect();
        InitOverworldGraphicsRegisters();
        InitTextBoxGfxAndPrinters();
        (*state)++;
        break;
    case 5:
        ResetFieldCamera();
        (*state)++;
        break;
    case 6:
        CopyPrimaryTilesetToVram(gMapHeader.mapLayout);
        (*state)++;
        break;
    case 7:
        CopySecondaryTilesetToVram(gMapHeader.mapLayout);
        (*state)++;
        break;
    case 8:
        if (FreeTempTileDataBuffersIfPossible() != TRUE)
        {
            LoadMapTilesetPalettes(gMapHeader.mapLayout);
            (*state)++;
        }
        break;
    case 9:
        DrawWholeMapView();
        (*state)++;
        break;
    case 10:
        InitTilesetAnimations();
        (*state)++;
        break;
    case 11:
        if (gWirelessCommType != 0)
        {
            LoadWirelessStatusIndicatorSpriteGfx();
            CreateWirelessStatusIndicatorSprite(0, 0);
        }
        (*state)++;
        break;
    case 12:
        if (RunFieldCallback())
            (*state)++;
        break;
    case 13:
        return TRUE;
    }

    return FALSE;
}

static bool32 LoadMapInStepsLocal(u8 *state, bool32 a2)
{
    switch (*state)
    {
    case 0:
        FieldClearVBlankHBlankCallbacks();
        LoadMapFromWarp(a2);
        (*state)++;
        break;
    case 1:
        ResetMirageTowerAndSaveBlockPtrs();
        ResetScreenForMapLoad();
        (*state)++;
        break;
    case 2:
        ResumeMap(a2);
        (*state)++;
        break;
    case 3:
        InitObjectEventsLocal();
        SetCameraToTrackPlayer();
        (*state)++;
        break;
    case 4:
        InitCurrentFlashLevelScanlineEffect();
        InitOverworldGraphicsRegisters();
        InitTextBoxGfxAndPrinters();
        (*state)++;
        break;
    case 5:
        ResetFieldCamera();
        (*state)++;
        break;
    case 6:
        CopyPrimaryTilesetToVram(gMapHeader.mapLayout);
        (*state)++;
        break;
    case 7:
        CopySecondaryTilesetToVram(gMapHeader.mapLayout);
        (*state)++;
        break;
    case 8:
        if (FreeTempTileDataBuffersIfPossible() != TRUE)
        {
            LoadMapTilesetPalettes(gMapHeader.mapLayout);
            (*state)++;
        }
        break;
    case 9:
        DrawWholeMapView();
        (*state)++;
        break;
    case 10:
        InitTilesetAnimations();
        (*state)++;
        break;
    case 11:
        if (ShouldRunMapPreview() && CurrentMapHasPreviewScreen(MPS_TYPE_FADE_IN) == TRUE)
        {
            MapPreview_LoadGfx(gMapHeader.regionMapSectionId);
            RunMapPreviewScreenFadeIn(gMapHeader.regionMapSectionId);
        }
        else if (gMapHeader.showMapName == TRUE && SecretBaseMapPopupEnabled() == TRUE)
            ShowMapNamePopup();
        (*state)++;
        break;
    case 12:
        if (RunFieldCallback())
            (*state)++;
        break;
    case 13:
        return TRUE;
    }

    return FALSE;
}

static u8 GetAnyObjectEventIdByLocalId(u8 localId)
{
    u8 i;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].localId == localId)
            return i;
    }

    return OBJECT_EVENTS_COUNT;
}

void SetOldRodBob(void)
{
    if (FlagGet(FLAG_DISABLE_OLD_ROD_BOB))
        return;
    u8 objId = GetAnyObjectEventIdByLocalId(gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_VOLCANION_CAVE_2F) ? LOCALID_2F_OLD_ROD : LOCALID_1F_OLD_ROD);
    if (objId == OBJECT_EVENTS_COUNT)
        return;
    gFieldEffectArguments[0] = VarGet(VAR_OLD_ROD_X);
    gFieldEffectArguments[1] = VarGet(VAR_OLD_ROD_Y);
    gFieldEffectArguments[2] = objId;
    u8 spriteId = FieldEffectStart(FLDEFF_SURF_BLOB);
    gObjectEvents[objId].fieldEffectSpriteId = spriteId;
    SetSurfBlob_BobState(spriteId, BOB_JUST_PLAYER);
}

void StopOldRodBob(void)
{
    FlagSet(FLAG_DISABLE_OLD_ROD_BOB);
    u8 objId = GetAnyObjectEventIdByLocalId(gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_VOLCANION_CAVE_2F) ? LOCALID_2F_OLD_ROD : LOCALID_1F_OLD_ROD);
    if (objId == OBJECT_EVENTS_COUNT)
        return;
    SetSurfBlob_BobState(gObjectEvents[objId].fieldEffectSpriteId, BOB_NONE);
    DestroySprite(&gSprites[gObjectEvents[objId].fieldEffectSpriteId]);
}

static bool32 ReturnToFieldLocal(u8 *state)
{
    switch (*state)
    {
    case 0:
        ResetMirageTowerAndSaveBlockPtrs();
        ResetScreenForMapLoad();
        ResumeMap(FALSE);
        InitObjectEventsReturnToField();
        if (gFieldCallback == FieldCallback_UseFly)
            RemoveFollowingPokemon();
        else
            UpdateFollowingPokemon();
        SetCameraToTrackPlayer();
        if (gSaveBlock1Ptr->location.mapNum == gSaveBlock2Ptr->player2Pos.mapNum
         && gSaveBlock1Ptr->location.mapGroup == gSaveBlock2Ptr->player2Pos.mapGroup
         && MetatileBehavior_IsSurfableWater(MapGridGetMetatileBehaviorAt(gSaveBlock2Ptr->player2Pos.x + MAP_OFFSET, gSaveBlock2Ptr->player2Pos.y + MAP_OFFSET)))
        {
            u8 objId = GetObjectEventIdByLocalId(OBJ_EVENT_ID_PLAYER_2);
            gFieldEffectArguments[0] = gObjectEvents[objId].currentCoords.x;
            gFieldEffectArguments[1] = gObjectEvents[objId].currentCoords.y;
            gFieldEffectArguments[2] = objId;
            u8 spriteId = FieldEffectStart(FLDEFF_SURF_BLOB);
            gObjectEvents[objId].fieldEffectSpriteId = spriteId;
            SetSurfBlob_BobState(spriteId, BOB_PLAYER_AND_MON);
        }
        if (FlagGet(FLAG_DROPPED_VOLCANION_CAVE_1F_OLD_ROD) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_VOLCANION_CAVE_1F))
            SetOldRodBob();
        if (FlagGet(FLAG_DROPPED_VOLCANION_CAVE_2F_OLD_ROD) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_VOLCANION_CAVE_2F))
            SetOldRodBob();
        if (IS_MULTIPLAYER)
            RemoveObjectEvent(&gObjectEvents[GetObjectEventIdByLocalId(OBJ_EVENT_ID_PLAYER_2)]);
        (*state)++;
        break;
    case 1:
        InitViewGraphics();
        TryLoadTrainerHillEReaderPalette();
        FollowerNPC_BindToSurfBlobOnReloadScreen();
        ResumeORASDowseFieldEffect();
        (*state)++;
        break;
    case 2:
        if (RunFieldCallback())
            (*state)++;
        break;
    case 3:
        return TRUE;
    }

    return FALSE;
}

static bool32 ReturnToFieldLink(u8 *state)
{
    DebugPrintf("ReturnToFieldLink state = %d", *state);
    switch (*state)
    {
    case 0:
        FieldClearVBlankHBlankCallbacks();
        ResetMirageTowerAndSaveBlockPtrs();
        ResetScreenForMapLoad();
        (*state)++;
        break;
    case 1:
        ResumeMap(TRUE);
        (*state)++;
        break;
    case 2:
        CreateLinkPlayerSprites();
        InitObjectEventsReturnToField();
        SetCameraToTrackGuestPlayer_2();
        (*state)++;
        break;
    case 3:
        memset(&gReceivedP2CommandsQueue, 0, sizeof(gReceivedP2CommandsQueue));
        EnqueuePlayer2CommandToSend(P2_CMD_REQUEST_POSITION, 0, 0, 0);
        InitCurrentFlashLevelScanlineEffect();
        InitOverworldGraphicsRegisters();
        InitTextBoxGfxAndPrinters();
        (*state)++;
        break;
    case 4:
        EnqueuePlayer2CommandToSend(P2_CMD_REQUEST_POSITION, 0, 0, 0);
        ResetFieldCamera();
        (*state)++;
        break;
    case 5:
        EnqueuePlayer2CommandToSend(P2_CMD_REQUEST_POSITION, 0, 0, 0);
        CopyPrimaryTilesetToVram(gMapHeader.mapLayout);
        (*state)++;
        break;
    case 6:
        CopySecondaryTilesetToVram(gMapHeader.mapLayout);
        (*state)++;
        break;
    case 7:
        if (FreeTempTileDataBuffersIfPossible() != TRUE)
        {
            LoadMapTilesetPalettes(gMapHeader.mapLayout);
            (*state)++;
        }
        break;
    case 8:
        DrawWholeMapView();
        (*state)++;
        break;
    case 9:
        InitTilesetAnimations();
        (*state)++;
        break;
    case 11:
        if (gWirelessCommType != 0)
        {
            LoadWirelessStatusIndicatorSpriteGfx();
            CreateWirelessStatusIndicatorSprite(0, 0);
        }
        (*state)++;
        break;
    case 12:
        if (RunFieldCallback())
            (*state)++;
        break;
    case 10:
        (*state)++;
        break;
    case 13:
        SetFieldVBlankCallback();
        (*state)++;
        return TRUE;
    }

    return FALSE;
}

static void DoMapLoadLoop(u8 *state)
{
    while (!LoadMapInStepsLocal(state, FALSE));
}

static void ResetMirageTowerAndSaveBlockPtrs(void)
{
    ClearMirageTowerPulseBlend();
    MoveSaveBlocks_ResetHeap();
}

static void ResetScreenForMapLoad(void)
{
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    ScanlineEffect_Stop();

    DmaClear16(3, PLTT + 2, PLTT_SIZE - 2);
    DmaFillLarge16(3, 0, (void *)VRAM, VRAM_SIZE, 0x1000);
    ResetOamRange(0, 128);
    LoadOam();
}

static void InitViewGraphics(void)
{
    InitCurrentFlashLevelScanlineEffect();
    InitOverworldGraphicsRegisters();
    InitTextBoxGfxAndPrinters();
    InitMapView();
}

static void InitOverworldGraphicsRegisters(void)
{
    ClearScheduledBgCopiesToVram();
    ResetTempTileDataBuffers();
    SetGpuReg(REG_OFFSET_MOSAIC, 0);
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN1_BG_ALL | WININ_WIN1_OBJ);
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 | WINOUT_WINOBJ_BG0);
    SetGpuReg(REG_OFFSET_WIN0H, 0xFF);
    SetGpuReg(REG_OFFSET_WIN0V, 0xFF);
    SetGpuReg(REG_OFFSET_WIN1H, 0xFFFF);
    SetGpuReg(REG_OFFSET_WIN1V, 0xFFFF);
    SetGpuReg(REG_OFFSET_BLDCNT, gOverworldBackgroundLayerFlags[1] | gOverworldBackgroundLayerFlags[2] | gOverworldBackgroundLayerFlags[3]
                               | BLDCNT_TGT2_OBJ | BLDCNT_EFFECT_BLEND);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(13, 7));
    InitOverworldBgs();
    ScheduleBgCopyTilemapToVram(1);
    ScheduleBgCopyTilemapToVram(2);
    ScheduleBgCopyTilemapToVram(3);
    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    ChangeBgX(1, 0, BG_COORD_SET);
    ChangeBgY(1, 0, BG_COORD_SET);
    ChangeBgX(2, 0, BG_COORD_SET);
    ChangeBgY(2, 0, BG_COORD_SET);
    ChangeBgX(3, 0, BG_COORD_SET);
    ChangeBgY(3, 0, BG_COORD_SET);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON
                                | DISPCNT_OBJ_1D_MAP | DISPCNT_HBLANK_INTERVAL);
    ShowBg(0);
    ShowBg(1);
    ShowBg(2);
    ShowBg(3);
    InitFieldMessageBox();
}

static void InitOverworldGraphicsRegistersCreditsFrlg(void)
{
    ClearScheduledBgCopiesToVram();
    ResetTempTileDataBuffers();
    SetGpuReg(REG_OFFSET_MOSAIC, 0);
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN1_BG_ALL | WININ_WIN1_OBJ);
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 | WINOUT_WINOBJ_BG0);
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0, 255));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(0, 255));
    SetGpuReg(REG_OFFSET_WIN1H, WIN_RANGE(255, 255));
    SetGpuReg(REG_OFFSET_WIN1V, WIN_RANGE(255, 255));
    SetGpuReg(REG_OFFSET_BLDCNT, gOverworldBackgroundLayerFlags[1] | gOverworldBackgroundLayerFlags[2] | gOverworldBackgroundLayerFlags[3]
                                 | BLDCNT_TGT2_OBJ | BLDCNT_EFFECT_BLEND);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(13, 7));
    ScheduleBgCopyTilemapToVram(1);
    ScheduleBgCopyTilemapToVram(2);
    ScheduleBgCopyTilemapToVram(3);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | 0x20 | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON);
    ShowBg(0);
    ShowBg(1);
    ShowBg(2);
    ShowBg(3);
    ChangeBgX(0, 0, 0);
    ChangeBgY(0, 0, 0);
    ChangeBgX(1, 0, 0);
    ChangeBgY(1, 0, 0);
    ChangeBgX(2, 0, 0);
    ChangeBgY(2, 0, 0);
    ChangeBgX(3, 0, 0);
    ChangeBgY(3, 0, 0);
}

static void ResumeMap(bool32 a1)
{
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    ScanlineEffect_Clear();
    ResetAllPicSprites();
    ResetCameraUpdateInfo();
    InstallCameraPanAheadCallback();
    FreeAllSpritePalettes();

    FieldEffectActiveListClear();
    StartWeather();
    ResumePausedWeather();
    if (!a1)
        SetUpFieldTasks();
    RunOnResumeMapScript();
    TryStartMirageTowerPulseBlendEffect();
}

// static void InitObjectEventsLink(void)
// {
//     gTotalCameraPixelOffsetX = 0;
//     gTotalCameraPixelOffsetY = 0;
//     ResetObjectEvents();
//     TrySpawnObjectEvents(0, 0);
//     TryRunOnWarpIntoMapScript();
// }

static void InitObjectEventsLocal(void)
{
    u16 x, y;
    struct InitialPlayerAvatarState *player;

    gTotalCameraPixelOffsetX = 0;
    gTotalCameraPixelOffsetY = 0;
    ResetObjectEvents();
    GetCameraFocusCoords(&x, &y);
    player = GetInitialPlayerAvatarState();
    InitPlayerAvatar(x, y, player->direction, gSaveBlock2Ptr->playerGender);
    SetPlayerAvatarTransitionFlags(player->transitionFlags);
    ResetInitialPlayerAvatarState();
    TrySpawnObjectEvents(0, 0);
    FollowerNPC_HandleSprite();
    UpdateFollowingPokemon();
    TryRunOnWarpIntoMapScript();
}

static void InitObjectEventsReturnToField(void)
{
    SpawnObjectEventsOnReturnToField(0, 0);
    RotatingGate_InitPuzzleAndGraphics();
    RunOnReturnToFieldMapScript();
}

static void SetCameraToTrackPlayer(void)
{
    gObjectEvents[gPlayerAvatar.objectEventId].trackedByCamera = TRUE;
    InitCameraUpdateCallback(gPlayerAvatar.spriteId);
}

// static void SetCameraToTrackGuestPlayer(void)
// {
//     InitCameraUpdateCallback(GetSpriteForLinkedPlayer(gLocalLinkPlayerId));
// }

// Duplicate function.
static void SetCameraToTrackGuestPlayer_2(void)
{
    InitCameraUpdateCallback(GetSpriteForLinkedPlayer(gLocalLinkPlayerId));
}

// static void OffsetCameraFocusByLinkPlayerId(void)
// {
//     u16 x, y;
//     GetCameraFocusCoords(&x, &y);

//     // This is a hack of some kind; it's undone in SpawnLinkPlayers, which is called
//     // soon after this function.
//     SetCameraFocusCoords(x + gLocalLinkPlayerId, y);
// }

// static void SpawnLinkPlayers(void)
// {
//     u16 i;
//     u16 x, y;

//     GetCameraFocusCoords(&x, &y);
//     x -= gLocalLinkPlayerId;

//     for (i = 0; i < gFieldLinkPlayerCount; i++)
//     {
//         SpawnLinkPlayerObjectEvent(i);
//         CreateLinkPlayerSprite(i, gLinkPlayers[i].version);
//     }

//     ClearAllPlayerKeys();
// }

static void CreateLinkPlayerSprites(void)
{
    u16 i;
    for (i = 0; i < gFieldLinkPlayerCount; i++)
        CreateLinkPlayerSprite(i, gLinkPlayers[i].version);
}


void CB1_OverworldLink(void)
{
    if (gWirelessCommType == 0 || !IsRfuRecvQueueEmpty() || !IsSendingKeysToLink())
    {
        u8 selfId = gLocalLinkPlayerId;
        UpdateAllLinkPlayers(gLinkPartnersHeldKeys, selfId);

        // Note: Because guestId is between 0 and 4, while the smallest key code is
        // LINK_KEY_CODE_EMPTY, this is functionally equivalent to `sPlayerKeyInterceptCallback(0)`.
        // It is expecting the callback to be KeyInterCB_SelfIdle, and that will
        // completely ignore any input parameters.
        //
        // UpdateHeldKeyCode performs a sanity check on its input; if
        // sPlayerKeyInterceptCallback echoes back the argument, which is selfId, then
        // it'll use LINK_KEY_CODE_EMPTY instead.
        //
        // Note 2: There are some key intercept callbacks that treat the key as a player
        // ID. It's so hacky.
        if (sPlayerKeyInterceptCallback == 0)
            return;

        UpdateHeldKeyCode(sPlayerKeyInterceptCallback(selfId));
        ClearAllPlayerKeys();
    }
}

void ResetAllMultiplayerState(void)
{
    ResetAllPlayerLinkStates();
    SetKeyInterceptCallback(KeyInterCB_SelfIdle);
}

static void ClearAllPlayerKeys(void)
{
    ResetPlayerHeldKeys(gLinkPartnersHeldKeys);
}

static void SetKeyInterceptCallback(u16 (*func)(u32))
{
    sRfuKeepAliveTimer = 0;
    sPlayerKeyInterceptCallback = func;
}

// Once every ~60 frames, if the link state hasn't changed (timer reset by calls
// to SetKeyInterceptCallback), it does a bunch of sanity checks on the connection.
// I'm not sure if sRfuKeepAliveTimer is reset in the process, though; rfu stuff is
// still undocumented.
static void CheckRfuKeepAliveTimer(void)
{
    if (gWirelessCommType != 0 && ++sRfuKeepAliveTimer > 60)
        LinkRfu_FatalError();
}

static void ResetAllPlayerLinkStates(void)
{
    s32 i;
    for (i = 0; i < MAX_LINK_PLAYERS; i++)
        sPlayerLinkStates[i] = PLAYER_LINK_STATE_IDLE;
}

// Returns true if all connected players are in state.
static bool32 AreAllPlayersInLinkState(u16 state)
{
    s32 i;
    s32 count = gFieldLinkPlayerCount;

    for (i = 0; i < count; i++)
        if (sPlayerLinkStates[i] != state)
            return FALSE;
    return TRUE;
}

static bool32 IsAnyPlayerInLinkState(u16 state)
{
    s32 i;
    s32 count = gFieldLinkPlayerCount;

    for (i = 0; i < count; i++)
        if (sPlayerLinkStates[i] == state)
            return TRUE;
    return FALSE;
}

// static void HandleLinkPlayerKeyInput(u32 playerId, u16 key, struct CableClubPlayer *trainer, u16 *forceFacing)
// {
//     const u8 *script;

//     if (sPlayerLinkStates[playerId] == PLAYER_LINK_STATE_IDLE)
//     {
//         script = TryGetTileEventScript(trainer);
//         if (script)
//         {
//             *forceFacing = GetDirectionForEventScript(script);
//             sPlayerLinkStates[playerId] = PLAYER_LINK_STATE_BUSY;
//             if (trainer->isLocalPlayer)
//             {
//                 SetKeyInterceptCallback(KeyInterCB_DeferToEventScript);
//                 RunInteractLocalPlayerScript(script);
//             }
//             return;
//         }
//         if (IsAnyPlayerInLinkState(PLAYER_LINK_STATE_EXITING_ROOM) == TRUE)
//         {
//             sPlayerLinkStates[playerId] = PLAYER_LINK_STATE_BUSY;
//             if (trainer->isLocalPlayer)
//             {
//                 SetKeyInterceptCallback(KeyInterCB_DeferToEventScript);
//                 RunTerminateLinkScript();
//             }
//             return;
//         }

//         switch (key)
//         {
//         case LINK_KEY_CODE_START_BUTTON:
//             if (CanCableClubPlayerPressStart(trainer))
//             {
//                 sPlayerLinkStates[playerId] = PLAYER_LINK_STATE_BUSY;
//                 if (trainer->isLocalPlayer)
//                 {
//                     SetKeyInterceptCallback(KeyInterCB_DeferToEventScript);
//                     InitLinkRoomStartMenuScript();
//                 }
//             }
//             break;
//         case LINK_KEY_CODE_DPAD_DOWN:
//             if (PlayerIsAtSouthExit(trainer) == TRUE)
//             {
//                 sPlayerLinkStates[playerId] = PLAYER_LINK_STATE_BUSY;
//                 if (trainer->isLocalPlayer)
//                 {
//                     SetKeyInterceptCallback(KeyInterCB_DeferToEventScript);
//                     RunConfirmLeaveCableClubScript();
//                 }
//             }
//             break;
//         case LINK_KEY_CODE_A_BUTTON:
//             script = TryInteractWithPlayer(trainer);
//             if (script)
//             {
//                 sPlayerLinkStates[playerId] = PLAYER_LINK_STATE_BUSY;
//                 if (trainer->isLocalPlayer)
//                 {
//                     SetKeyInterceptCallback(KeyInterCB_DeferToEventScript);
//                     InitMenuBasedScript(script);
//                 }
//             }
//             break;
//         case LINK_KEY_CODE_HANDLE_RECV_QUEUE:
//             if (IsCableClubPlayerUnfrozen(trainer))
//             {
//                 sPlayerLinkStates[playerId] = PLAYER_LINK_STATE_BUSY;
//                 if (trainer->isLocalPlayer)
//                 {
//                     SetKeyInterceptCallback(KeyInterCB_DeferToRecvQueue);
//                     InitLinkPlayerQueueScript();
//                 }
//             }
//             break;
//         case LINK_KEY_CODE_HANDLE_SEND_QUEUE:
//             if (IsCableClubPlayerUnfrozen(trainer))
//             {
//                 sPlayerLinkStates[playerId] = PLAYER_LINK_STATE_BUSY;
//                 if (trainer->isLocalPlayer)
//                 {
//                     SetKeyInterceptCallback(KeyInterCB_DeferToSendQueue);
//                     InitLinkPlayerQueueScript();
//                 }
//             }
//             break;
//         }
//     }

//     switch (key)
//     {
//     case LINK_KEY_CODE_EXIT_ROOM:
//         sPlayerLinkStates[playerId] = PLAYER_LINK_STATE_EXITING_ROOM;
//         break;
//     case LINK_KEY_CODE_READY:
//         sPlayerLinkStates[playerId] = PLAYER_LINK_STATE_READY;
//         break;
//     case LINK_KEY_CODE_IDLE:
//         sPlayerLinkStates[playerId] = PLAYER_LINK_STATE_IDLE;
//         if (trainer->isLocalPlayer)
//             SetKeyInterceptCallback(KeyInterCB_SelfIdle);
//         break;
//     case LINK_KEY_CODE_EXIT_SEAT:
//         if (sPlayerLinkStates[playerId] == PLAYER_LINK_STATE_READY)
//             sPlayerLinkStates[playerId] = PLAYER_LINK_STATE_BUSY;
//         break;
//     }
// }

void EnqueuePlayer2CommandToSend(enum Player2Command command, u16 arg1, u16 arg2, u16 arg3)
{
    DebugPrintf("enqueue to send %d", command);

    for (u8 i = 0; i < P2_CMD_QUEUE_SIZE; i++)
    {
        if (gP2CommandsToSendQueue[0][i] == P2_CMD_NONE)
        {
            gP2CommandsToSendQueue[0][i] = command;
            gP2CommandsToSendQueue[1][i] = arg1;
            gP2CommandsToSendQueue[2][i] = arg2;
            gP2CommandsToSendQueue[3][i] = arg3;
            return;
        }
    }
}

void TrySetPlayer2DirectionCommand(enum Player2Command command, enum Direction direction)
{
    if (direction < DIR_SOUTH || direction > DIR_EAST)
        return;

    EnqueuePlayer2CommandToSend(command, direction, LOCALID_PLAYER_2, gObjectEvents[gPlayerAvatar.objectEventId].disableAnim);
}

enum GemMetatile
{
    GEM_METATILE_BLUE_BUTTON,
    GEM_METATILE_BLUE_FLOOR_SMOOTH,
    GEM_METATILE_BLUE_FLOOR,
    GEM_METATILE_BLUE_MUD,
    GEM_METATILE_BLUE_WATER_EDGE,
    GEM_METATILE_RED_BUTTON,
    GEM_METATILE_RED_FLOOR_SMOOTH,
    GEM_METATILE_RED_FLOOR,
    GEM_METATILE_RED_MUD,
    GEM_METATILE_RED_WATER_EDGE,
    GEM_METATILES_COUNT,
};

struct GemMetatiles
{
    u16 metatileId;
    bool8 impassable;
};

static const struct GemMetatiles sBluePressedMetatiles[GEM_METATILES_COUNT] =
{
    [GEM_METATILE_BLUE_BUTTON] = {METATILE_Cave_CoolButton_Pressed, FALSE},
    [GEM_METATILE_BLUE_FLOOR_SMOOTH] = {METATILE_Cave_CoolGem_Blue_FloorSmooth_Empty, FALSE},
    [GEM_METATILE_BLUE_FLOOR] = {METATILE_Cave_CoolGem_Blue_Floor_Empty, FALSE},
    [GEM_METATILE_BLUE_MUD] = {METATILE_Cave_CoolGem_Blue_Mud_Empty, FALSE},
    [GEM_METATILE_BLUE_WATER_EDGE] = {METATILE_Cave_CoolGem_Blue_WaterEdge_Empty, FALSE},
    [GEM_METATILE_RED_BUTTON] = {METATILE_Cave_CoolButton_Red, FALSE},
    [GEM_METATILE_RED_FLOOR_SMOOTH] = {METATILE_Cave_CoolGem_Red_FloorSmooth_Full, TRUE},
    [GEM_METATILE_RED_FLOOR] = {METATILE_Cave_CoolGem_Red_Floor_Full, TRUE},
    [GEM_METATILE_RED_MUD] = {METATILE_Cave_CoolGem_Red_Mud_Full, TRUE},
    [GEM_METATILE_RED_WATER_EDGE] = {METATILE_Cave_CoolGem_Red_WaterEdge_Full, TRUE},
};

static const struct GemMetatiles sRedPressedMetatiles[GEM_METATILES_COUNT] =
{
    [GEM_METATILE_BLUE_BUTTON] = {METATILE_Cave_CoolButton_Blue, FALSE},
    [GEM_METATILE_BLUE_FLOOR_SMOOTH] = {METATILE_Cave_CoolGem_Blue_FloorSmooth_Full, TRUE},
    [GEM_METATILE_BLUE_FLOOR] = {METATILE_Cave_CoolGem_Blue_Floor_Full, TRUE},
    [GEM_METATILE_BLUE_MUD] = {METATILE_Cave_CoolGem_Blue_Mud_Full, TRUE},
    [GEM_METATILE_BLUE_WATER_EDGE] = {METATILE_Cave_CoolGem_Blue_WaterEdge_Full, TRUE},
    [GEM_METATILE_RED_BUTTON] = {METATILE_Cave_CoolButton_Pressed, FALSE},
    [GEM_METATILE_RED_FLOOR_SMOOTH] = {METATILE_Cave_CoolGem_Red_FloorSmooth_Empty, FALSE},
    [GEM_METATILE_RED_FLOOR] = {METATILE_Cave_CoolGem_Red_Floor_Empty, FALSE},
    [GEM_METATILE_RED_MUD] = {METATILE_Cave_CoolGem_Red_Mud_Empty, FALSE},
    [GEM_METATILE_RED_WATER_EDGE] = {METATILE_Cave_CoolGem_Red_WaterEdge_Empty, FALSE},
};

void SetGemMetatile(u16 x, u16 y, enum GemMetatile gemMetatile)
{
    bool8 isImpassable;
    u16 metatileId;
    x += MAP_OFFSET;
    y += MAP_OFFSET;

    if (VarGet(VAR_TEMP_F))
    {
        isImpassable = sBluePressedMetatiles[gemMetatile].impassable;
        metatileId = sBluePressedMetatiles[gemMetatile].metatileId;
    }
    else
    {
        isImpassable = sRedPressedMetatiles[gemMetatile].impassable;
        metatileId = sRedPressedMetatiles[gemMetatile].metatileId;
    }

    if (!isImpassable)
        MapGridSetMetatileIdAt(x, y, metatileId);
    else
        MapGridSetMetatileIdAt(x, y, metatileId | MAPGRID_IMPASSABLE);
}

void UpdateGemMetatiles(void)
{
    if (gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_VOLCANION_CAVE_2F))
    {
        // Room 2
        SetGemMetatile(7, 47, GEM_METATILE_BLUE_BUTTON);
        SetGemMetatile(17, 11, GEM_METATILE_BLUE_BUTTON);
        SetGemMetatile(11, 46, GEM_METATILE_RED_BUTTON);
        SetGemMetatile(9, 46, GEM_METATILE_BLUE_FLOOR_SMOOTH);
        SetGemMetatile(33, 58, GEM_METATILE_BLUE_MUD);
        SetGemMetatile(35, 50, GEM_METATILE_BLUE_MUD);
        SetGemMetatile(21, 11, GEM_METATILE_BLUE_FLOOR_SMOOTH);
        SetGemMetatile(8, 48, GEM_METATILE_RED_FLOOR_SMOOTH);
        SetGemMetatile(11, 47, GEM_METATILE_RED_FLOOR_SMOOTH);
        SetGemMetatile(17, 9, GEM_METATILE_RED_FLOOR_SMOOTH);
    }
    else
    {
        // Golem puzzle
        SetGemMetatile(25, 31, GEM_METATILE_BLUE_BUTTON);
        SetGemMetatile(30, 31, GEM_METATILE_BLUE_BUTTON);
        SetGemMetatile(24, 37, GEM_METATILE_BLUE_BUTTON);
        SetGemMetatile(28, 29, GEM_METATILE_RED_BUTTON);
        SetGemMetatile(24, 31, GEM_METATILE_RED_BUTTON);
        SetGemMetatile(27, 28, GEM_METATILE_BLUE_FLOOR);
        SetGemMetatile(24, 30, GEM_METATILE_BLUE_WATER_EDGE);
        SetGemMetatile(23, 33, GEM_METATILE_BLUE_MUD);
        SetGemMetatile(25, 33, GEM_METATILE_BLUE_FLOOR);
        SetGemMetatile(28, 33, GEM_METATILE_BLUE_FLOOR);
        SetGemMetatile(29, 34, GEM_METATILE_BLUE_FLOOR);
        SetGemMetatile(26, 36, GEM_METATILE_BLUE_FLOOR);
        SetGemMetatile(25, 28, GEM_METATILE_RED_FLOOR);
        SetGemMetatile(29, 31, GEM_METATILE_RED_FLOOR);
        SetGemMetatile(27, 34, GEM_METATILE_RED_WATER_EDGE);
        SetGemMetatile(24, 36, GEM_METATILE_RED_FLOOR);
        SetGemMetatile(27, 37, GEM_METATILE_RED_FLOOR);
        // Agent diggs puzzle
        SetGemMetatile(1, 10, GEM_METATILE_BLUE_BUTTON);
        SetGemMetatile(10, 1, GEM_METATILE_BLUE_BUTTON);
        SetGemMetatile(10, 18, GEM_METATILE_BLUE_BUTTON);
        SetGemMetatile(1, 9, GEM_METATILE_RED_BUTTON);
        SetGemMetatile(4, 18, GEM_METATILE_RED_BUTTON);
        SetGemMetatile(6, 19, GEM_METATILE_RED_BUTTON);
        SetGemMetatile(7, 1, GEM_METATILE_BLUE_FLOOR_SMOOTH);
        SetGemMetatile(1, 8, GEM_METATILE_BLUE_FLOOR_SMOOTH);
        SetGemMetatile(5, 8, GEM_METATILE_BLUE_FLOOR_SMOOTH);
        SetGemMetatile(9, 1, GEM_METATILE_RED_FLOOR_SMOOTH);
        SetGemMetatile(9, 10, GEM_METATILE_RED_FLOOR);
    }
    DrawWholeMapView();
}

struct RockClimbRide
{
    u8 action;
    s8 dx;
    s8 dy;
    u8 jumpDir;
};
static const struct RockClimbRide sRockClimbMovement[] =
{
    [DIR_NONE] = {MOVEMENT_ACTION_WALK_FAST_DOWN, 0, 0, DIR_NONE},
    [DIR_SOUTH] = {MOVEMENT_ACTION_WALK_FAST_DOWN, 0, -1, DIR_SOUTH},
    [DIR_NORTH] = {MOVEMENT_ACTION_WALK_FAST_UP, 0, 1, DIR_NORTH},
    [DIR_WEST] = {MOVEMENT_ACTION_WALK_FAST_LEFT, 1, 1, DIR_WEST},
    [DIR_EAST] = {MOVEMENT_ACTION_WALK_FAST_RIGHT, -1, -1, DIR_EAST},
    [DIR_SOUTHWEST] = {MOVEMENT_ACTION_WALK_FAST_DIAGONAL_DOWN_LEFT, 1, -1, DIR_WEST},
    [DIR_SOUTHEAST] = {MOVEMENT_ACTION_WALK_FAST_DIAGONAL_DOWN_RIGHT, -1, -1, DIR_EAST},
    [DIR_NORTHWEST] = {MOVEMENT_ACTION_WALK_FAST_DIAGONAL_UP_LEFT, 1, 1, DIR_WEST},
    [DIR_NORTHEAST] = {MOVEMENT_ACTION_WALK_FAST_DIAGONAL_UP_RIGHT, -1, 1, DIR_EAST},
};

static const u8 *const sPlayer2CommandToMovement[][4] =
{
    [P2_CMD_NONE] = {Common_Movement_FaceDown, Common_Movement_FaceUp, Common_Movement_FaceLeft, Common_Movement_FaceRight},
    [P2_CMD_FACE_DIRECTION] = {Common_Movement_FaceDown, Common_Movement_FaceUp, Common_Movement_FaceLeft, Common_Movement_FaceRight},
    [P2_CMD_WALK_IN_PLACE] = {Common_Movement_WalkInPlaceDown, Common_Movement_WalkInPlaceUp, Common_Movement_WalkInPlaceLeft, Common_Movement_WalkInPlaceRight},
    [P2_CMD_WALK_IN_PLACE_FAST] = {Common_Movement_WalkInPlaceFastDown, Common_Movement_WalkInPlaceFastUp, Common_Movement_WalkInPlaceFastLeft, Common_Movement_WalkInPlaceFastRight},
    [P2_CMD_WALK_IN_PLACE_FASTER] = {Common_Movement_WalkInPlaceFasterDown, Common_Movement_WalkInPlaceFasterUp, Common_Movement_WalkInPlaceFasterLeft, Common_Movement_WalkInPlaceFasterRight},
    [P2_CMD_WALK_SLOW] = {Common_Movement_WalkDownSlow, Common_Movement_WalkUpSlow, Common_Movement_WalkLeftSlow, Common_Movement_WalkRightSlow},
    [P2_CMD_WALK_NORMAL] = {Common_Movement_WalkDown, Common_Movement_WalkUp, Common_Movement_WalkLeft, Common_Movement_WalkRight},
    [P2_CMD_WALK_FAST] = {Common_Movement_WalkDownFast, Common_Movement_WalkUpFast, Common_Movement_WalkLeftFast, Common_Movement_WalkRightFast},
    [P2_CMD_RUN] = {Common_Movement_RunDown, Common_Movement_RunUp, Common_Movement_RunLeft, Common_Movement_RunRight},
    [P2_CMD_JUMP] = {Common_Movement_JumpDown, Common_Movement_JumpUp, Common_Movement_JumpLeft, Common_Movement_JumpRight},
    [P2_CMD_JUMP_2] = {Common_Movement_Jump2Down, Common_Movement_Jump2Up, Common_Movement_Jump2Left, Common_Movement_Jump2Right},
    [P2_CMD_RIDE_WATER_CURRENT] = {Common_Movement_RideWaterCurrentDown, Common_Movement_RideWaterCurrentUp, Common_Movement_RideWaterCurrentLeft, Common_Movement_RideWaterCurrentRight},
    [P2_CMD_STOP_SURFING] = {Common_Movement_JumpSpecialDown, Common_Movement_JumpSpecialUp, Common_Movement_JumpSpecialLeft, Common_Movement_JumpSpecialRight},
};

static const u8 *const sPlayer2MovementIdToScript[] =
{
    [P2_MOVEMENT_FACE_PLAYER_2] = Common_Movement_FacePlayer2,
    [P2_MOVEMENT_LEVITATE] = Common_Movement_Levitate,
    [P2_MOVEMENT_STOP_LEVITATE] = Common_Movement_StopLevitate,
    // room 1
    [P2_MOVEMENT_DIGLETT_DIG_DOWN] = VolcanionCave_1F_Movement_DiglettDigDown,
    [P2_MOVEMENT_MAGMA_GRUNT_M_CONFUSED] = VolcanionCave_1F_Movement_MagmaGruntMConfused,
    [P2_MOVEMENT_DIGLETT_DIG_UP] = VolcanionCave_1F_Movement_DiglettDigUp,
    [P2_MOVEMENT_MAGMA_GRUNT_M_SURPRISED] = VolcanionCave_1F_Movement_MagmaGruntMSurprised,
    [P2_MOVEMENT_MAGMA_GRUNT_M_WATCH_BADGE_FALL_DOWN] = VolcanionCave_1F_Movement_MagmaGruntMWatchBadgeFallDown,
    [P2_MOVEMENT_HEAT_BADGE_FALL_DOWN] = VolcanionCave_1F_Movement_BadgeFallDown,
    [P2_MOVEMENT_DIGLETT_ASK_NUMBER] = VolcanionCave_1F_Movement_DiglettAskNumber,
    // room 2
    [P2_MOVEMENT_EXCLAMATION_MARK] = Common_Movement_ExclamationMark,
    [P2_MOVEMENT_CORSOLA_NOTICE_PLAYER] = VolcanionCave_2F_Movement_CorsolaNoticePlayer2,
    [P2_MOVEMENT_CORSOLA_FLEE_MAGMA] = VolcanionCave_2F_Movement_CorsolaFleeMagma,
    [P2_MOVEMENT_CORSOLA_FLEE_UP] = VolcanionCave_2F_Movement_CorsolaFleeUp,
    [P2_MOVEMENT_CORSOLA_FLEE_DOWN] = VolcanionCave_2F_Movement_CorsolaFleeDown,
    [P2_MOVEMENT_CORSOLA_FLEE_LEFT_3] = VolcanionCave_2F_Movement_CorsolaFleeLeft3,
    [P2_MOVEMENT_CORSOLA_FLEE_LEFT_4] = VolcanionCave_2F_Movement_CorsolaFleeLeft4,
    [P2_MOVEMENT_CORSOLA_FLEE_RIGHT_3] = VolcanionCave_2F_Movement_CorsolaFleeRight3,
    [P2_MOVEMENT_CORSOLA_FLEE_RIGHT_4] = VolcanionCave_2F_Movement_CorsolaFleeRight4,
    [P2_MOVEMENT_OLD_ROD_FLOAT_Y24] = VolcanionCave_2F_Movement_OldRodFloatY24,
    [P2_MOVEMENT_OLD_ROD_JUMP_Y24] = VolcanionCave_2F_Movement_OldRodJumpY24,
    [P2_MOVEMENT_OLD_ROD_FLOAT_Y26] = VolcanionCave_2F_Movement_OldRodFloatY26,
    [P2_MOVEMENT_OLD_ROD_JUMP_Y26] = VolcanionCave_2F_Movement_OldRodJumpY26,
    [P2_MOVEMENT_OLD_ROD_FLOAT_Y27] = VolcanionCave_2F_Movement_OldRodFloatY27,
    [P2_MOVEMENT_GOLDEEN_GRUNT_JUMP] = VolcanionCave_2F_Movement_GoldeenGruntWalkInPlaceJumpRight,
    [P2_MOVEMENT_BOULDER_SLIDE_DOWN] = VolcanionCave_2F_Movement_BoulderSlideDown,
    [P2_MOVEMENT_EXIT_HOLE_SOUTH] = VolcanionCave_2F_Movement_ExitHoleSouth,
    [P2_MOVEMENT_EXIT_HOLE_NORTH] = VolcanionCave_2F_Movement_ExitHoleNorth,
    [P2_MOVEMENT_EXIT_HOLE_EAST] = VolcanionCave_2F_Movement_ExitHoleEast,
    [P2_MOVEMENT_EXIT_HOLE_WEST] = VolcanionCave_2F_Movement_ExitHoleWest,
    // room 3
    [P2_MOVEMENT_PLAYER_NOTICE_ROCK_SLIDE] = VolcanionCave_3F_Movement_PlayerNoticeRockSlide,
    [P2_MOVEMENT_PLAYER_DODGE_ROCK_SLIDE_LEFT_DOWN] = VolcanionCave_3F_Movement_PlayerDodgeRockSlideLeftDown,
    [P2_MOVEMENT_PLAYER_DODGE_ROCK_SLIDE_UP] = VolcanionCave_3F_Movement_PlayerDodgeRockSlideUp,
    [P2_MOVEMENT_ROCK_1_FALL_DOWN] = VolcanionCave_3F_Movement_Rock1FallDown,
    [P2_MOVEMENT_ROCK_2_FALL_DOWN] = VolcanionCave_3F_Movement_Rock2FallDown,
    [P2_MOVEMENT_ROCK_3_FALL_DOWN] = VolcanionCave_3F_Movement_Rock3FallDown,
    [P2_MOVEMENT_PLAYER_FLICKER] = VolcanionCave_3F_Movement_PlayerFlicker,
    [P2_MOVEMENT_VOLCANION_FLICKER] = VolcanionCave_3F_Movement_VolcanionFlicker,
    [P2_MOVEMENT_VOLCANION_SET_INVISIBLE] = VolcanionCave_3F_Movement_VolcanionSetVisible,
};

static void StartPlayer2Movement(const u8 *movementScript)
{
    ScriptMovement_StartObjectMovementScript(LOCALID_PLAYER_2, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, movementScript);
}

static void EnqueueReceivedPlayer2Command(enum Player2Command command, u16 arg1, u16 arg2, u16 arg3)
{
    DebugPrintf("enqueue %d", command);

    for (u8 i = 0; i < P2_CMD_QUEUE_SIZE; i++)
    {
        if (gReceivedP2CommandsQueue[0][i] == P2_CMD_NONE)
        {
            gReceivedP2CommandsQueue[0][i] = command;
            gReceivedP2CommandsQueue[1][i] = arg1;
            gReceivedP2CommandsQueue[2][i] = arg2;
            gReceivedP2CommandsQueue[3][i] = arg3;
            return;
        }
    }
}

static void PopReceivedPlayer2Command(enum Player2Command *command, u16 *arg1, u16 *arg2, u16 *arg3)
{
    *command = gReceivedP2CommandsQueue[0][0];
    *arg1 = gReceivedP2CommandsQueue[1][0];
    *arg2 = gReceivedP2CommandsQueue[2][0];
    *arg3 = gReceivedP2CommandsQueue[3][0];

    if (*command != 0)
        DebugPrintf("pop %d", *command);

    for (u8 i = 0; i < P2_CMD_QUEUE_SIZE - 1; i++)
    {
        gReceivedP2CommandsQueue[0][i] = gReceivedP2CommandsQueue[0][i + 1];
        gReceivedP2CommandsQueue[1][i] = gReceivedP2CommandsQueue[1][i + 1];
        gReceivedP2CommandsQueue[2][i] = gReceivedP2CommandsQueue[2][i + 1];
        gReceivedP2CommandsQueue[3][i] = gReceivedP2CommandsQueue[3][i + 1];
    }

    gReceivedP2CommandsQueue[0][P2_CMD_QUEUE_SIZE - 1] = P2_CMD_NONE;
    gReceivedP2CommandsQueue[1][P2_CMD_QUEUE_SIZE - 1] = 0;
    gReceivedP2CommandsQueue[2][P2_CMD_QUEUE_SIZE - 1] = 0;;
    gReceivedP2CommandsQueue[3][P2_CMD_QUEUE_SIZE - 1] = 0;
}

static void UpdateAllLinkPlayers(u16 *keys, s32 selfId)
{
    u8 linkPartnerId = GetMultiplayerId() ^ 1;
    u8 objId = GetObjectEventIdByLocalId(OBJ_EVENT_ID_PLAYER_2);
    struct ObjectEvent *objEvent = &gObjectEvents[objId];
    enum Player2Command command = gReceivedP2CommandIds[linkPartnerId];
    u16 arg1 = gReceivedP2CommandArg1s[linkPartnerId];
    u16 arg2 = gReceivedP2CommandArg2s[linkPartnerId];
    u16 arg3 = gReceivedP2CommandArg3s[linkPartnerId];
    s16 x, y;
    u16 metatileBehavior;

    for (u8 i = 0; i < MAX_LINK_PLAYERS; i++)
    {
        u8 key = keys[i];

        switch (key)
        {
        case LINK_KEY_CODE_EXIT_ROOM:
            sPlayerLinkStates[i] = PLAYER_LINK_STATE_EXITING_ROOM;
            break;
        case LINK_KEY_CODE_READY:
            sPlayerLinkStates[i] = PLAYER_LINK_STATE_READY;
            break;
        case LINK_KEY_CODE_IDLE:
            sPlayerLinkStates[i] = PLAYER_LINK_STATE_IDLE;
            break;
        case LINK_KEY_CODE_EXIT_SEAT:
            if (sPlayerLinkStates[i] == PLAYER_LINK_STATE_READY)
                sPlayerLinkStates[i] = PLAYER_LINK_STATE_BUSY;
            break;
        }
    }

    if (!gHasReceivedPlayer2Input)
    {
        if (keys[linkPartnerId] == LINK_KEY_CODE_NULL || keys[linkPartnerId] == LINK_KEY_CODE_EMPTY)
            return;
        gHasReceivedPlayer2Input = TRUE;
    }

    // directly execute commands that can be instantly executed at any time (even while in scripts or menus)
    if (command >= P2_CMD_INSTANT_COMMANDS_START)
    {
        DebugPrintf("instant execute %d", command);
        switch (command)
        {
        case P2_CMD_REQUEST_POSITION:
            EnqueuePlayer2CommandToSend(P2_CMD_UPDATE_POSITION, gSaveBlock1Ptr->pos.x, gSaveBlock1Ptr->pos.y, gObjectEvents[gPlayerAvatar.objectEventId].facingDirection);
            break;
        case P2_CMD_UPDATE_POSITION:
            DebugPrintf("P2_CMD_UPDATE_POSITION 1");
            if (!FlagGet(FLAG_WAIT_FOR_UPDATE_POSITION))
                FlagSet(FLAG_RETURNING_TO_FIELD_LINK);

            memset(&gReceivedP2CommandsQueue, 0, sizeof(gReceivedP2CommandsQueue));

            TryMoveObjectEventToMapCoords(OBJ_EVENT_ID_PLAYER_2, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, arg1, arg2);
            ObjectEventTurn(objEvent, arg3);

            metatileBehavior = MapGridGetMetatileBehaviorAt(arg1 + MAP_OFFSET, arg2 + MAP_OFFSET);

            if (MetatileBehavior_IsSurfableWater(metatileBehavior) == TRUE
            || (MetatileBehavior_IsBridgeOverWater(metatileBehavior) == TRUE && !IS_PLAYER_ONE))
            {
                ObjectEventSetGraphicsId(objEvent, GetPlayer2AvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_SURFING, gSaveBlock2Ptr->player2Gender));
                gFieldEffectArguments[0] = arg1;
                gFieldEffectArguments[1] = arg2;
                gFieldEffectArguments[2] = objId;
                if (objEvent->fieldEffectSpriteId)
                    DestroySprite(&gSprites[objEvent->fieldEffectSpriteId]);
                objEvent->fieldEffectSpriteId = FieldEffectStart(FLDEFF_SURF_BLOB);
                SetSurfBlob_BobState(objEvent->fieldEffectSpriteId, BOB_PLAYER_AND_MON);
            }
            else
                ObjectEventSetGraphicsId(objEvent, GetPlayer2AvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, gSaveBlock2Ptr->player2Gender));

            DebugPrintf("P2_CMD_UPDATE_POSITION 2");
            ObjectEventClearHeldMovement(objEvent);
            FlagClear(FLAG_WAIT_FOR_UPDATE_POSITION);
            FlagSet(FLAG_OVERWRITE_WAIT_MOVEMENT_FOR_COMMAND);
            DebugPrintf("P2_CMD_UPDATE_POSITION 3");
            break;
        case P2_CMD_CONTROL_FLAG:
            if (arg2)
                FlagSet(arg1);
            else
                FlagClear(arg1);
            break;
        case P2_CMD_SET_VAR:
            VarSet(arg1, arg2);
            break;
        case P2_CMD_INTERACT:
            if (gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked())
            {
                EnqueuePlayer2CommandToSend(P2_CMD_SET_VAR, VAR_P2_INTERACTION_STATE, 1, 0);
                ScriptContext_SetupScript(EventScript_Player2_GotInteractedWith);
            }
            else
                EnqueuePlayer2CommandToSend(P2_CMD_SET_VAR, VAR_P2_INTERACTION_STATE, 5, 0);
            break;
        case P2_CMD_REMOVE_OBJECT:
            RemoveAnyObjectEventByLocalIdAndMap(arg1, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
            break;
        case P2_CMD_MOVE_OBJECT:
            struct ObjectEventTemplate *objectEventTemplate = GetObjectEventTemplate(arg1);

            SetObjEventTemplateCoords(arg1, arg2, arg3);
            TrySpawnObjectEvent(arg1, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
            TryMoveObjectEventToMapCoords(arg1, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, arg2, arg3);

            if (objectEventTemplate->graphicsId == OBJ_EVENT_GFX_PUSHABLE_BOULDER || objectEventTemplate->graphicsId == OBJ_EVENT_GFX_SPECIES(PIKACHU))
            {
                HandleBoulderActivateVictoryRoadSwitch(objectEventTemplate->graphicsId, arg2 + MAP_OFFSET, arg3 + MAP_OFFSET);
                struct BoulderPos *pos = &gSaveBlock1Ptr->boulderPos[gSaveBlock1Ptr->location.mapNum][arg1];
                pos->x = arg2;
                pos->y = arg3;
            }
            break;
        case P2_CMD_MOVE_PLAYER:
            TryMoveObjectEventToMapCoords(LOCALID_PLAYER_2, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, arg1, arg2);
            break;
        case P2_CMD_HIDE_OBJECT:
            SetObjectInvisibility(arg1, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, TRUE);
            break;
        case P2_CMD_CLEAR_MOVEMENT:
            ObjectEventClearHeldMovement(objEvent);
            break;
        case P2_CMD_CONTROL_PLAYER_DIRECTION_LOCKED:
            objEvent->facingDirectionLocked = arg1;
            break;
        case P2_CMD_END_DROP_HEAT_BADGE:
            FlagSet(FLAG_VOLCANION_CAVE_1F_GRUNT_DROPPED_BADGE);
            FlagSet(FLAG_VOLCANION_CAVE_1F_DIGLETT_LEFT_SPOT);
            FlagClear(FLAG_HIDE_VOLCANION_CAVE_1F_HEAT_BADGE);
            SetObjEventTemplateCoords(LOCALID_1F_DIGLETT, 34, 17);
            TryMoveObjectEventToMapCoords(LOCALID_1F_DIGLETT, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, 34, 17);
            SetObjEventTemplateCoords(LOCALID_1F_HEAT_BADGE, 32, 20);
            TrySpawnObjectEvent(LOCALID_1F_HEAT_BADGE, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
            TryMoveObjectEventToMapCoords(LOCALID_1F_HEAT_BADGE, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, 32, 20);
            break;
        case P2_CMD_END_DROP_OLD_ROD:
            VarSet(VAR_OLD_ROD_X, arg1);
            VarSet(VAR_OLD_ROD_Y, arg2);
            SetObjEventTemplateCoords(LOCALID_2F_OLD_ROD, arg1, arg2);
            TrySpawnObjectEvent(LOCALID_2F_OLD_ROD, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
            TryMoveObjectEventToMapCoords(LOCALID_2F_OLD_ROD, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, arg1, arg2);
            break;
        case P2_CMD_PRESS_GEMS_BUTTON:
            VarSet(VAR_TEMP_F, arg1);
            UpdateGemMetatiles();
            break;
        case P2_CMD_SET_ROCK_SLIDE_BLOCKADE:
            if (arg1)
            {
                MapGridSetMetatileIdAt(5 + MAP_OFFSET, 25 + MAP_OFFSET, METATILE_Cave_Rock_1 | MAPGRID_IMPASSABLE);
                MapGridSetMetatileIdAt(6 + MAP_OFFSET, 26 + MAP_OFFSET, METATILE_Cave_Rock_2 | MAPGRID_IMPASSABLE);
                MapGridSetMetatileIdAt(26 + MAP_OFFSET, 24 + MAP_OFFSET, METATILE_Cave_Rock_2 | MAPGRID_IMPASSABLE);
                MapGridSetMetatileIdAt(27 + MAP_OFFSET, 25 + MAP_OFFSET, METATILE_Cave_Rock_1 | MAPGRID_IMPASSABLE);
                MapGridSetMetatileIdAt(28 + MAP_OFFSET, 26 + MAP_OFFSET, METATILE_Cave_Rock_2 | MAPGRID_IMPASSABLE);
                MapGridSetMetatileIdAt(16 + MAP_OFFSET, 33 + MAP_OFFSET, METATILE_Cave_Rock_2 | MAPGRID_IMPASSABLE);
            }
            else
            {
                MapGridSetMetatileIdAt(5 + MAP_OFFSET, 25 + MAP_OFFSET, METATILE_Cave_FloorSmooth);
                MapGridSetMetatileIdAt(6 + MAP_OFFSET, 26 + MAP_OFFSET, METATILE_Cave_FloorSmooth);
                MapGridSetMetatileIdAt(26 + MAP_OFFSET, 24 + MAP_OFFSET, METATILE_Cave_FloorSmooth);
                MapGridSetMetatileIdAt(27 + MAP_OFFSET, 25 + MAP_OFFSET, METATILE_Cave_FloorSmooth);
                MapGridSetMetatileIdAt(28 + MAP_OFFSET, 26 + MAP_OFFSET, METATILE_Cave_FloorSmooth);
                MapGridSetMetatileIdAt(16 + MAP_OFFSET, 33 + MAP_OFFSET, METATILE_Cave_FloorSmooth);
            }
            DrawWholeMapView();
            break;
        case P2_CMD_PLAY_SE:
            PlaySE(arg1);
            break;
        case P2_CMD_PLAY_BGM:
            PlayNewMapMusic(arg1);
            break;
        case P2_CMD_FADE_DEFAULT_BGM:
            Overworld_ChangeMusicToDefault();
            break;
        case P2_CMD_SHAKE_SCREEN:
            gSpecialVar_0x8004 = 0;
            gSpecialVar_0x8005 = arg1;
            gSpecialVar_0x8006 = arg2;
            gSpecialVar_0x8007 = arg3;
            ShakeScreen();
            break;
        case P2_CMD_SYNC_POSITION:
            TryMoveObjectEventToMapCoords(OBJ_EVENT_ID_PLAYER_2, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, arg1, arg2);
            ObjectEventTurn(objEvent, arg3);

            metatileBehavior = MapGridGetMetatileBehaviorAt(arg1 + MAP_OFFSET, arg2 + MAP_OFFSET);

            if (MetatileBehavior_IsSurfableWater(metatileBehavior) == TRUE
            || (MetatileBehavior_IsBridgeOverWater(metatileBehavior) == TRUE && !IS_PLAYER_ONE))
            {
                ObjectEventSetGraphicsId(objEvent, GetPlayer2AvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_SURFING, gSaveBlock2Ptr->player2Gender));
                gFieldEffectArguments[0] = arg1;
                gFieldEffectArguments[1] = arg2;
                gFieldEffectArguments[2] = objId;
                if (objEvent->fieldEffectSpriteId)
                    DestroySprite(&gSprites[objEvent->fieldEffectSpriteId]);
                objEvent->fieldEffectSpriteId = FieldEffectStart(FLDEFF_SURF_BLOB);
                SetSurfBlob_BobState(objEvent->fieldEffectSpriteId, BOB_PLAYER_AND_MON);
            }
            else
                ObjectEventSetGraphicsId(objEvent, GetPlayer2AvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, gSaveBlock2Ptr->player2Gender));

            ObjectEventClearHeldMovementIfActive(objEvent);
            break;
        default:
            break;
        }

        return;
    }

    // don't accept movement-based commands while in a menu
    if (gMain.callback2 != CB2_Overworld && !FlagGet(FLAG_RETURNING_TO_FIELD_LINK))
        return;

    // try to enqueue the received command
    if (gReceivedP2CommandIds[linkPartnerId] != P2_CMD_NONE)
        EnqueueReceivedPlayer2Command(gReceivedP2CommandIds[linkPartnerId], gReceivedP2CommandArg1s[linkPartnerId], gReceivedP2CommandArg2s[linkPartnerId], gReceivedP2CommandArg3s[linkPartnerId]);

    // don't start new movement-based command if player 2 is still moving
    if (ObjectEventIsHeldMovementActive(objEvent) && !FlagGet(FLAG_OVERWRITE_WAIT_MOVEMENT_FOR_COMMAND))
        return;

    // pop the next command in the queue
    PopReceivedPlayer2Command(&command, &arg1, &arg2, &arg3);

    if (command == P2_CMD_NONE)
    {
        // fix player standing still in running or jumping position
        if (gPreviousP2Command == P2_CMD_RUN || gPreviousP2Command == P2_CMD_END_USE_SURF || gPreviousP2Command == P2_CMD_END_USE_ROCK_CLIMB || objEvent->disableAnim)
            StartPlayer2Movement(sPlayer2CommandToMovement[P2_CMD_FACE_DIRECTION][objEvent->facingDirection - 1]);
        return;
    }

    FlagClear(FLAG_OVERWRITE_WAIT_MOVEMENT_FOR_COMMAND);
    gPreviousP2Command = command;

    // execute popped command
    switch (command)
    {
    case P2_CMD_FACE_DIRECTION:
    case P2_CMD_WALK_IN_PLACE:
    case P2_CMD_WALK_IN_PLACE_FAST:
    case P2_CMD_WALK_IN_PLACE_FASTER:
    case P2_CMD_WALK_SLOW:
    case P2_CMD_WALK_NORMAL:
    case P2_CMD_WALK_FAST:
    case P2_CMD_RUN:
    case P2_CMD_JUMP:
    case P2_CMD_JUMP_2:
    case P2_CMD_RIDE_WATER_CURRENT:
        objEvent->disableAnim = arg3;
        ScriptMovement_StartObjectMovementScript(arg2, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, sPlayer2CommandToMovement[command][arg1 - 1]);
        break;
    case P2_CMD_USE_FIELD_MOVE:
        if (!ObjectEventIsMovementOverridden(objEvent) || ObjectEventClearHeldMovementIfFinished(objEvent))
        {
            ObjectEventSetGraphicsId(objEvent, GetPlayer2AvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_FIELD_MOVE, gSaveBlock2Ptr->player2Gender));
            StartSpriteAnim(&gSprites[objEvent->spriteId], ANIM_FIELD_MOVE);
            ObjectEventSetHeldMovement(objEvent, MOVEMENT_ACTION_START_ANIM_IN_DIRECTION);
        }
        break;
    case P2_CMD_END_FIELD_MOVE:
        ObjectEventSetGraphicsId(objEvent, GetPlayer2AvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, gSaveBlock2Ptr->player2Gender));
        StartSpriteAnim(&gSprites[objEvent->spriteId], arg1);
        break;
    case P2_CMD_PUSH_BOULDER:
        if (GetObjectEventIdByLocalId(arg1) != OBJECT_EVENTS_COUNT)
            StartStrengthAnim(GetObjectEventIdByLocalId(arg1), arg2);
        break;
    case P2_CMD_USE_ROCK_SMASH:
        ScriptMovement_StartObjectMovementScript(arg1, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, Common_Movement_RockSmashBreak);
        break;
    case P2_CMD_USE_SURF:
        ObjectEventSetGraphicsId(objEvent, GetPlayer2AvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_SURFING, gSaveBlock2Ptr->player2Gender));
        ObjectEventClearHeldMovementIfFinished(objEvent);
        ObjectEventSetHeldMovement(objEvent, GetJumpSpecialMovementAction(arg1));

        x = objEvent->currentCoords.x;
        y = objEvent->currentCoords.y;
        MoveCoords(arg1, &x, &y);
    
        gFieldEffectArguments[0] = x;
        gFieldEffectArguments[1] = y;
        gFieldEffectArguments[2] = objId;
        objEvent->fieldEffectSpriteId = FieldEffectStart(FLDEFF_SURF_BLOB);
        break;
    case P2_CMD_END_USE_SURF:
        SetSurfBlob_BobState(objEvent->fieldEffectSpriteId, BOB_PLAYER_AND_MON);
        break;
    case P2_CMD_STOP_SURFING:
        SetSurfBlob_BobState(objEvent->fieldEffectSpriteId, BOB_JUST_MON);
        StartPlayer2Movement(sPlayer2CommandToMovement[P2_CMD_STOP_SURFING][arg1 - 1]);
        break;
    case P2_CMD_END_STOP_SURFING:
    case P2_CMD_END_USE_ROCK_CLIMB:
        ObjectEventSetGraphicsId(objEvent, GetPlayer2AvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, gSaveBlock2Ptr->player2Gender));
        StartPlayer2Movement(sPlayer2CommandToMovement[P2_CMD_FACE_DIRECTION][arg1 - 1]);
        DestroySprite(&gSprites[objEvent->fieldEffectSpriteId]);
        break;
    case P2_CMD_USE_ROCK_CLIMB:
        ObjectEventSetGraphicsId(objEvent, GetPlayer2AvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_SURFING, gSaveBlock2Ptr->player2Gender));
        ObjectEventClearHeldMovementIfFinished(objEvent);
        ObjectEventSetHeldMovement(objEvent, GetJumpSpecialMovementAction(arg1));
        x = objEvent->currentCoords.x;
        y = objEvent->currentCoords.y;
        MoveCoords(arg1, &x, &y);
    
        gFieldEffectArguments[0] = x;
        gFieldEffectArguments[1] = y;
        gFieldEffectArguments[2] = objId;
        objEvent->fieldEffectSpriteId = CreateRockClimbBlob();
        break;
    case P2_CMD_BOB_ROCK_CLIMB:
        SetSurfBlob_BobState(objEvent->fieldEffectSpriteId, BOB_PLAYER_AND_MON);
        break;
    case P2_CMD_RIDE_ROCK_CLIMB:
        ObjectEventSetHeldMovement(objEvent, sRockClimbMovement[arg1].action);
        PlaySE(SE_M_ROCK_THROW);
        RockClimbDust(objEvent, arg1);
        break;
    case P2_CMD_JUMP_AFTER_ROCK_CLIMB:
        ObjectEventSetHeldMovement(objEvent, GetJumpSpecialMovementAction(sRockClimbMovement[arg1].jumpDir));
        SetSurfBlob_BobState(objEvent->fieldEffectSpriteId, BOB_NONE);
        break;
    case P2_CMD_ADD_OBJECT:
        TrySpawnObjectEvent(arg1, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
        if (arg2 != 0 && arg3 != 0)
        {
            TryMoveObjectEventToMapCoords(arg1, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, arg2, arg3);
            SetObjEventTemplateCoords(arg1, arg2, arg3);
        }
        break;
    case P2_CMD_TURN_OBJECT:
        ObjectEventTurnByLocalIdAndMap(arg1, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, arg2);
        break;
    case P2_CMD_APPLY_MOVEMENT:
        ScriptMovement_StartObjectMovementScript(arg1, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, sPlayer2MovementIdToScript[arg2]);
        break;
    default:
        break;
    }
}

static void UpdateHeldKeyCode(u16 key)
{
    if (key >= LINK_KEY_CODE_EMPTY && key < LINK_KEY_CODE_UNK_8)
        gHeldKeyCodeToSend = key;
    else
        gHeldKeyCodeToSend = LINK_KEY_CODE_EMPTY;

    if (gWirelessCommType != 0
        && GetLinkSendQueueLength() > 1
        && IsTagTeamTrialsLinkActive() == TRUE
        && IsSendingKeysToLink() == TRUE)
    {
        switch (key)
        {
        case LINK_KEY_CODE_EMPTY:
        case LINK_KEY_CODE_DPAD_DOWN:
        case LINK_KEY_CODE_DPAD_UP:
        case LINK_KEY_CODE_DPAD_LEFT:
        case LINK_KEY_CODE_DPAD_RIGHT:
        case LINK_KEY_CODE_START_BUTTON:
        case LINK_KEY_CODE_A_BUTTON:
            gHeldKeyCodeToSend = LINK_KEY_CODE_NULL;
            break;
        }
    }
}

static u16 KeyInterCB_ReadButtons(u32 key)
{
    if (JOY_HELD(DPAD_UP))
        return LINK_KEY_CODE_DPAD_UP;
    if (JOY_HELD(DPAD_DOWN))
        return LINK_KEY_CODE_DPAD_DOWN;
    if (JOY_HELD(DPAD_LEFT))
        return LINK_KEY_CODE_DPAD_LEFT;
    if (JOY_HELD(DPAD_RIGHT))
        return LINK_KEY_CODE_DPAD_RIGHT;
    if (JOY_NEW(START_BUTTON))
        return LINK_KEY_CODE_START_BUTTON;
    if (JOY_NEW(A_BUTTON))
        return LINK_KEY_CODE_A_BUTTON;
    return LINK_KEY_CODE_EMPTY;
}

// static u16 GetDirectionForDpadKey(u16 key)
// {
//     switch (key)
//     {
//     case LINK_KEY_CODE_DPAD_RIGHT:
//         return FACING_RIGHT;
//     case LINK_KEY_CODE_DPAD_LEFT:
//         return FACING_LEFT;
//     case LINK_KEY_CODE_DPAD_UP:
//         return FACING_UP;
//     case LINK_KEY_CODE_DPAD_DOWN:
//         return FACING_DOWN;
//     default:
//         return FACING_NONE;
//     }
// }

// Overwrites the keys with 0x11
static void ResetPlayerHeldKeys(u16 *keys)
{
    s32 i;
    for (i = 0; i < 4; i++)
        keys[i] = LINK_KEY_CODE_EMPTY;
}


static u16 KeyInterCB_SelfIdle(u32 key)
{
    if (ArePlayerFieldControlsLocked() == TRUE)
        return LINK_KEY_CODE_IDLE;
    if (GetLinkRecvQueueLength() > 4)
        return LINK_KEY_CODE_HANDLE_RECV_QUEUE;
    if (GetLinkSendQueueLength() <= 4)
        return KeyInterCB_ReadButtons(key);
    return LINK_KEY_CODE_HANDLE_SEND_QUEUE;
}

static u16 KeyInterCB_Idle(u32 key)
{
    CheckRfuKeepAliveTimer();
    return LINK_KEY_CODE_EMPTY;
}

// Ignore the player's inputs as long as there is an event script being executed.
static u16 KeyInterCB_DeferToEventScript(u32 key)
{
    u16 retVal;
    if (ArePlayerFieldControlsLocked() == TRUE)
    {
        retVal = LINK_KEY_CODE_EMPTY;
    }
    else
    {
        retVal = LINK_KEY_CODE_IDLE;
        SetKeyInterceptCallback(KeyInterCB_Idle);
    }
    return retVal;
}

// Ignore the player's inputs as long as there are events being recived.
static u16 KeyInterCB_DeferToRecvQueue(u32 key)
{
    u16 retVal;
    if (GetLinkRecvQueueLength() >= OVERWORLD_RECV_QUEUE_MAX)
    {
        retVal = LINK_KEY_CODE_EMPTY;
    }
    else
    {
        retVal = LINK_KEY_CODE_IDLE;
        UnlockPlayerFieldControls();
        SetKeyInterceptCallback(KeyInterCB_Idle);
    }
    return retVal;
}

// Ignore the player's inputs as long as there are events being sent.
static u16 KeyInterCB_DeferToSendQueue(u32 key)
{
    u16 retVal;
    if (GetLinkSendQueueLength() > 2)
    {
        retVal = LINK_KEY_CODE_EMPTY;
    }
    else
    {
        retVal = LINK_KEY_CODE_IDLE;
        UnlockPlayerFieldControls();
        SetKeyInterceptCallback(KeyInterCB_Idle);
    }
    return retVal;
}

static u16 KeyInterCB_ExitingSeat(u32 key)
{
    CheckRfuKeepAliveTimer();
    return LINK_KEY_CODE_EMPTY;
}

static u16 KeyInterCB_Ready(u32 keyOrPlayerId)
{
    if (sPlayerLinkStates[keyOrPlayerId] == PLAYER_LINK_STATE_READY)
    {
        if (JOY_NEW(B_BUTTON))
        {
            SetKeyInterceptCallback(KeyInterCB_ExitingSeat);
            return LINK_KEY_CODE_EXIT_SEAT;
        }
        else
        {
            return LINK_KEY_CODE_EMPTY;
        }
    }
    else
    {
        CheckRfuKeepAliveTimer();
        return LINK_KEY_CODE_EMPTY;
    }
}

static u16 KeyInterCB_SetReady(u32 key)
{
    SetKeyInterceptCallback(KeyInterCB_Ready);
    return LINK_KEY_CODE_READY;
}

static u16 KeyInterCB_SendNothing(u32 key)
{
    return LINK_KEY_CODE_EMPTY;
}

static u16 KeyInterCB_WaitForPlayersToExit(u32 keyOrPlayerId)
{
    // keyOrPlayerId could be any keycode. This callback does no sanity checking
    // on the size of the key. It's assuming that it is being called from
    // CB1_OverworldLink.
    if (sPlayerLinkStates[keyOrPlayerId] != PLAYER_LINK_STATE_EXITING_ROOM)
        CheckRfuKeepAliveTimer();
    if (AreAllPlayersInLinkState(PLAYER_LINK_STATE_EXITING_ROOM) == TRUE)
    {
        ScriptContext_SetupScript(EventScript_DoLinkRoomExit);
        SetKeyInterceptCallback(KeyInterCB_SendNothing);
    }
    return LINK_KEY_CODE_EMPTY;
}

static u16 KeyInterCB_SendExitRoomKey(u32 key)
{
    SetKeyInterceptCallback(KeyInterCB_WaitForPlayersToExit);
    return LINK_KEY_CODE_EXIT_ROOM;
}

// Identical to KeyInterCB_SendNothing
static u16 KeyInterCB_InLinkActivity(u32 key)
{
    return LINK_KEY_CODE_EMPTY;
}

u32 GetCableClubPartnersReady(void)
{
    if (IsAnyPlayerInLinkState(PLAYER_LINK_STATE_EXITING_ROOM) == TRUE)
        return CABLE_SEAT_FAILED;
    if (sPlayerKeyInterceptCallback == KeyInterCB_Ready && sPlayerLinkStates[gLocalLinkPlayerId] != PLAYER_LINK_STATE_READY)
        return CABLE_SEAT_WAITING;
    if (sPlayerKeyInterceptCallback == KeyInterCB_ExitingSeat && sPlayerLinkStates[gLocalLinkPlayerId] == PLAYER_LINK_STATE_BUSY)
        return CABLE_SEAT_FAILED;
    if (AreAllPlayersInLinkState(PLAYER_LINK_STATE_READY))
        return CABLE_SEAT_SUCCESS;
    return CABLE_SEAT_WAITING;
}

static bool32 UNUSED IsAnyPlayerExitingCableClub(void)
{
    return IsAnyPlayerInLinkState(PLAYER_LINK_STATE_EXITING_ROOM);
}

u16 SetInCableClubSeat(void)
{
    SetKeyInterceptCallback(KeyInterCB_SetReady);
    return 0;
}

u16 SetLinkWaitingForScript(void)
{
    SetKeyInterceptCallback(KeyInterCB_DeferToEventScript);
    return 0;
}

// The exit room key will be sent at the next opportunity.
// The return value is meaningless.
u16 QueueExitLinkRoomKey(void)
{
    SetKeyInterceptCallback(KeyInterCB_SendExitRoomKey);
    return 0;
}

u16 SetStartedCableClubActivity(void)
{
    SetKeyInterceptCallback(KeyInterCB_InLinkActivity);
    return 0;
}

// static void LoadCableClubPlayer(s32 linkPlayerId, s32 myPlayerId, struct CableClubPlayer *trainer)
// {
//     s16 x, y;

//     trainer->playerId = linkPlayerId;
//     trainer->isLocalPlayer = (linkPlayerId == myPlayerId) ? 1 : 0;
//     trainer->movementMode = gLinkPlayerObjectEvents[linkPlayerId].movementMode;
//     trainer->facing = GetLinkPlayerFacingDirection(linkPlayerId);
//     GetLinkPlayerCoords(linkPlayerId, &x, &y);
//     trainer->pos.x = x;
//     trainer->pos.y = y;
//     trainer->pos.elevation = GetLinkPlayerElevation(linkPlayerId);
//     trainer->metatileBehavior = MapGridGetMetatileBehaviorAt(x, y);
// }

// static bool32 IsCableClubPlayerUnfrozen(struct CableClubPlayer *player)
// {
//     u8 mode = player->movementMode;
//     if (mode == MOVEMENT_MODE_SCRIPTED || mode == MOVEMENT_MODE_FREE)
//         return TRUE;
//     else
//         return FALSE;
// }

// // Identical to IsCableClubPlayerUnfrozen
// static bool32 CanCableClubPlayerPressStart(struct CableClubPlayer *player)
// {
//     u8 mode = player->movementMode;
//     if (mode == MOVEMENT_MODE_SCRIPTED || mode == MOVEMENT_MODE_FREE)
//         return TRUE;
//     else
//         return FALSE;
// }

// static const u8 *TryGetTileEventScript(struct CableClubPlayer *player)
// {
//     if (player->movementMode != MOVEMENT_MODE_SCRIPTED)
//         return FACING_NONE;
//     return GetCoordEventScriptAtMapPosition(&player->pos);
// }

// static bool32 PlayerIsAtSouthExit(struct CableClubPlayer *player)
// {
//     if (player->movementMode != MOVEMENT_MODE_SCRIPTED && player->movementMode != MOVEMENT_MODE_FREE)
//         return FALSE;
//     else if (!MetatileBehavior_IsSouthArrowWarp(player->metatileBehavior))
//         return FALSE;
//     else if (player->facing != DIR_SOUTH)
//         return FALSE;
//     else
//         return TRUE;
// }

// static const u8 *TryInteractWithPlayer(struct CableClubPlayer *player)
// {
//     struct MapPosition otherPlayerPos;
//     u8 linkPlayerId;

//     if (player->movementMode != MOVEMENT_MODE_FREE && player->movementMode != MOVEMENT_MODE_SCRIPTED)
//         return FACING_NONE;

//     otherPlayerPos = player->pos;
//     otherPlayerPos.x += gDirectionToVectors[player->facing].x;
//     otherPlayerPos.y += gDirectionToVectors[player->facing].y;
//     otherPlayerPos.elevation = ELEVATION_TRANSITION;
//     linkPlayerId = GetLinkPlayerIdAt(otherPlayerPos.x, otherPlayerPos.y);

//     if (linkPlayerId != MAX_LINK_PLAYERS)
//     {
//         // if (!player->isLocalPlayer)
//         //     return CableClub_EventScript_TooBusyToNotice;
//         // else if (sPlayerLinkStates[linkPlayerId] != PLAYER_LINK_STATE_IDLE)
//         //     return CableClub_EventScript_TooBusyToNotice;
//         // else
//             return EventScript_Player2_Multiplayer;
//     }

//     return GetInteractedLinkPlayerScript(&otherPlayerPos, player->metatileBehavior, player->facing);
// }

// This returns which direction to force the player to look when one of
// these event scripts runs.
// static u16 GetDirectionForEventScript(const u8 *script)
// {
//     if (script == EventScript_BattleColosseum_4P_PlayerSpot0)
//         return FACING_FORCED_RIGHT;
//     else if (script == EventScript_BattleColosseum_4P_PlayerSpot1)
//         return FACING_FORCED_LEFT;
//     else if (script == EventScript_BattleColosseum_4P_PlayerSpot2)
//         return FACING_FORCED_RIGHT;
//     else if (script == EventScript_BattleColosseum_4P_PlayerSpot3)
//         return FACING_FORCED_LEFT;
//     else if (script == EventScript_RecordCenter_Spot0)
//         return FACING_FORCED_RIGHT;
//     else if (script == EventScript_RecordCenter_Spot1)
//         return FACING_FORCED_LEFT;
//     else if (script == EventScript_RecordCenter_Spot2)
//         return FACING_FORCED_RIGHT;
//     else if (script == EventScript_RecordCenter_Spot3)
//         return FACING_FORCED_LEFT;
//     else if (script == EventScript_BattleColosseum_2P_PlayerSpot0)
//         return FACING_FORCED_RIGHT;
//     else if (script == EventScript_BattleColosseum_2P_PlayerSpot1)
//         return FACING_FORCED_LEFT;
//     else if (script == EventScript_TradeCenter_Chair0)
//         return FACING_FORCED_RIGHT;
//     else if (script == EventScript_TradeCenter_Chair1)
//         return FACING_FORCED_LEFT;
//     else
//         return FACING_NONE;
// }

// static void InitLinkPlayerQueueScript(void)
// {
//     LockPlayerFieldControls();
// }

// static void InitLinkRoomStartMenuScript(void)
// {
//     PlaySE(SE_WIN_OPEN);
//     ShowStartMenu();
//     LockPlayerFieldControls();
// }

// static void RunInteractLocalPlayerScript(const u8 *script)
// {
//     PlaySE(SE_SELECT);
//     ScriptContext_SetupScript(script);
//     LockPlayerFieldControls();
// }

// static void RunConfirmLeaveCableClubScript(void)
// {
//     PlaySE(SE_WIN_OPEN);
//     ScriptContext_SetupScript(EventScript_ConfirmLeaveCableClubRoom);
//     LockPlayerFieldControls();
// }

// static void InitMenuBasedScript(const u8 *script)
// {
//     PlaySE(SE_SELECT);
//     ScriptContext_SetupScript(script);
//     LockPlayerFieldControls();
// }

// static void RunTerminateLinkScript(void)
// {
//     ScriptContext_SetupScript(EventScript_TerminateLink);
//     LockPlayerFieldControls();
// }

bool32 Overworld_IsRecvQueueAtMax(void)
{
    if (!IsTagTeamTrialsLinkActive())
        return FALSE;
    if (GetLinkRecvQueueLength() >= OVERWORLD_RECV_QUEUE_MAX)
    {
        gLink.recvQueue.count--;
        sReceivingFromLink = TRUE;
    }
    else
        sReceivingFromLink = FALSE;
    return sReceivingFromLink;
}

bool32 Overworld_RecvKeysFromLinkIsRunning(void)
{
    u8 temp;

    if (GetLinkRecvQueueLength() < OVERWORLD_RECV_QUEUE_MAX - 1)
        return FALSE;
    else if (IsTagTeamTrialsLinkActive() != TRUE)
        return FALSE;
    else if (IsSendingKeysToLink() != TRUE)
        return FALSE;
    else if (sPlayerKeyInterceptCallback == KeyInterCB_DeferToRecvQueue)
        return TRUE;
    else if (sPlayerKeyInterceptCallback != KeyInterCB_DeferToEventScript)
        return FALSE;

    temp = sReceivingFromLink;
    sReceivingFromLink = FALSE;

    if (temp == TRUE)
        return TRUE;
    else if (gPaletteFade.active && gPaletteFade.softwareFadeFinishing)
        return TRUE;
    else
        return FALSE;
}

bool32 Overworld_SendKeysToLinkIsRunning(void)
{
    if (GetLinkSendQueueLength() < 2)
        return FALSE;
    else if (IsTagTeamTrialsLinkActive() != TRUE)
        return FALSE;
    else if (IsSendingKeysToLink() != TRUE)
        return FALSE;
    else if (sPlayerKeyInterceptCallback == KeyInterCB_DeferToSendQueue)
        return TRUE;
    else
        return FALSE;
}

bool32 IsSendingKeysOverCable(void)
{
    if (gWirelessCommType != 0)
        return FALSE;
    else if (!IsSendingKeysToLink())
        return FALSE;
    else
        return TRUE;
}

static u32 GetLinkSendQueueLength(void)
{
    if (gWirelessCommType != 0)
        return gRfu.sendQueue.count;
    else
        return gLink.sendQueue.count;
}

// static void ZeroLinkPlayerObjectEvent(struct LinkPlayerObjectEvent *linkPlayerObjEvent)
// {
//     memset(linkPlayerObjEvent, 0, sizeof(struct LinkPlayerObjectEvent));
// }

void ClearLinkPlayerObjectEvents(void)
{
    memset(gLinkPlayerObjectEvents, 0, sizeof(gLinkPlayerObjectEvents));
}

// static void ZeroObjectEvent(struct ObjectEvent *objEvent)
// {
//     memset(objEvent, 0, sizeof(struct ObjectEvent));
// }

// Note: Emerald reuses the direction and range variables during Link mode
// as special gender and direction values. The types and placement
// conflict with the usual Event Object struct, thus the definitions.
#define linkGender(obj) obj->singleMovementActive
// not even one can reference *byte* aligned bitfield members...
#define linkDirection(obj) ((u8 *)obj)[offsetof(typeof(*obj), range)] // -> rangeX

// static void SpawnLinkPlayerObjectEvent(u8 linkPlayerId)
// {
//     u8 objEventId = GetFirstInactiveObjectEventId();
//     struct LinkPlayerObjectEvent *linkPlayerObjEvent = &gLinkPlayerObjectEvents[linkPlayerId];
//     struct ObjectEvent *objEvent = &gObjectEvents[objEventId];

//     ZeroLinkPlayerObjectEvent(linkPlayerObjEvent);
//     ZeroObjectEvent(objEvent);

//     linkPlayerObjEvent->active = TRUE;
//     linkPlayerObjEvent->linkPlayerId = linkPlayerId;
//     linkPlayerObjEvent->objEventId = objEventId;
//     linkPlayerObjEvent->movementMode = MOVEMENT_MODE_FREE;

//     objEvent->active = TRUE;
//     linkGender(objEvent) = gLinkPlayers[linkPlayerId].gender;
//     linkDirection(objEvent) = gLinkPlayers[linkPlayerId].facingDirection;
//     objEvent->spriteId = MAX_SPRITES;

//     InitLinkPlayerObjectEventPos(objEvent, gLinkPlayers[linkPlayerId].x + MAP_OFFSET, gLinkPlayers[linkPlayerId].y + MAP_OFFSET);
// }

// static void InitLinkPlayerObjectEventPos(struct ObjectEvent *objEvent, s16 x, s16 y)
// {
//     objEvent->currentCoords.x = x;
//     objEvent->currentCoords.y = y;
//     objEvent->previousCoords.x = x;
//     objEvent->previousCoords.y = y;
//     SetSpritePosToMapCoords(x, y, &objEvent->initialCoords.x, &objEvent->initialCoords.y);
//     objEvent->initialCoords.x += 8;
//     ObjectEventUpdateElevation(objEvent, NULL);
// }

static void UNUSED SetLinkPlayerObjectRange(u8 linkPlayerId, enum Direction dir)
{
    if (gLinkPlayerObjectEvents[linkPlayerId].active)
    {
        u8 objEventId = gLinkPlayerObjectEvents[linkPlayerId].objEventId;
        struct ObjectEvent *objEvent = &gObjectEvents[objEventId];
        linkDirection(objEvent) = dir;
    }
}

static void UNUSED DestroyLinkPlayerObject(u8 linkPlayerId)
{
    struct LinkPlayerObjectEvent *linkPlayerObjEvent = &gLinkPlayerObjectEvents[linkPlayerId];
    u8 objEventId = linkPlayerObjEvent->objEventId;
    struct ObjectEvent *objEvent = &gObjectEvents[objEventId];
    if (objEvent->spriteId != MAX_SPRITES)
        DestroySprite(&gSprites[objEvent->spriteId]);
    linkPlayerObjEvent->active = 0;
    objEvent->active = 0;
}

// Returns the spriteId corresponding to this player.
static u8 GetSpriteForLinkedPlayer(u8 linkPlayerId)
{
    u8 objEventId = gLinkPlayerObjectEvents[linkPlayerId].objEventId;
    struct ObjectEvent *objEvent = &gObjectEvents[objEventId];
    return objEvent->spriteId;
}

// static void GetLinkPlayerCoords(u8 linkPlayerId, s16 *x, s16 *y)
// {
//     u8 objEventId = gLinkPlayerObjectEvents[linkPlayerId].objEventId;
//     struct ObjectEvent *objEvent = &gObjectEvents[objEventId];
//     *x = objEvent->currentCoords.x;
//     *y = objEvent->currentCoords.y;
// }

// static u8 GetLinkPlayerFacingDirection(u8 linkPlayerId)
// {
//     u8 objEventId = gLinkPlayerObjectEvents[linkPlayerId].objEventId;
//     struct ObjectEvent *objEvent = &gObjectEvents[objEventId];
//     return linkDirection(objEvent);
// }

// static u8 GetLinkPlayerElevation(u8 linkPlayerId)
// {
//     u8 objEventId = gLinkPlayerObjectEvents[linkPlayerId].objEventId;
//     struct ObjectEvent *objEvent = &gObjectEvents[objEventId];
//     return objEvent->currentElevation;
// }

static s32 UNUSED GetLinkPlayerObjectStepTimer(u8 linkPlayerId)
{
    u8 objEventId = gLinkPlayerObjectEvents[linkPlayerId].objEventId;
    struct ObjectEvent *objEvent = &gObjectEvents[objEventId];
    return 16 - (s8)objEvent->directionSequenceIndex;
}

// static u8 GetLinkPlayerIdAt(s16 x, s16 y)
// {
//     u8 i;
//     for (i = 0; i < MAX_LINK_PLAYERS; i++)
//     {
//         if (gLinkPlayerObjectEvents[i].active
//          && (gLinkPlayerObjectEvents[i].movementMode == 0 || gLinkPlayerObjectEvents[i].movementMode == 2))
//         {
//             struct ObjectEvent *objEvent = &gObjectEvents[gLinkPlayerObjectEvents[i].objEventId];
//             if (objEvent->currentCoords.x == x && objEvent->currentCoords.y == y)
//                 return i;
//         }
//     }
//     return 4;
// }

// static void SetPlayerFacingDirection(u8 linkPlayerId, u8 facing)
// {
//     struct LinkPlayerObjectEvent *linkPlayerObjEvent = &gLinkPlayerObjectEvents[linkPlayerId];
//     u8 objEventId = linkPlayerObjEvent->objEventId;
//     struct ObjectEvent *objEvent = &gObjectEvents[objEventId];

//     if (linkPlayerObjEvent->active)
//     {
//         if (facing > FACING_FORCED_RIGHT)
//         {
//             objEvent->triggerGroundEffectsOnMove = TRUE;
//         }
//         else
//         {
//             // This is a hack to split this code onto two separate lines, without declaring a local variable.
//             // C++ style inline variables would be nice here.
//             #define TEMP sLinkPlayerMovementModes[linkPlayerObjEvent->movementMode](linkPlayerObjEvent, objEvent, facing)

//             sMovementStatusHandler[TEMP](linkPlayerObjEvent, objEvent);

//             // Clean up the hack.
//             #undef TEMP
//         }
//     }
// }


static u8 MovementEventModeCB_Normal(struct LinkPlayerObjectEvent *linkPlayerObjEvent, struct ObjectEvent *objEvent, enum Direction dir)
{
    return sLinkPlayerFacingHandlers[dir](linkPlayerObjEvent, objEvent, dir);
}

static u8 MovementEventModeCB_Ignored(struct LinkPlayerObjectEvent *linkPlayerObjEvent, struct ObjectEvent *objEvent, enum Direction dir)
{
    return FACING_UP;
}

// Identical to MovementEventModeCB_Normal
static u8 MovementEventModeCB_Scripted(struct LinkPlayerObjectEvent *linkPlayerObjEvent, struct ObjectEvent *objEvent, enum Direction dir)
{
    return sLinkPlayerFacingHandlers[dir](linkPlayerObjEvent, objEvent, dir);
}

static bool8 FacingHandler_DoNothing(struct LinkPlayerObjectEvent *linkPlayerObjEvent, struct ObjectEvent *objEvent, enum Direction dir)
{
    return FALSE;
}

static bool8 FacingHandler_DpadMovement(struct LinkPlayerObjectEvent *linkPlayerObjEvent, struct ObjectEvent *objEvent, enum Direction dir)
{
    s16 x, y;

    linkDirection(objEvent) = FlipVerticalAndClearForced(dir, linkDirection(objEvent));
    ObjectEventMoveDestCoords(objEvent, linkDirection(objEvent), &x, &y);

    if (LinkPlayerGetCollision(linkPlayerObjEvent->objEventId, linkDirection(objEvent), x, y))
    {
        return FALSE;
    }
    else
    {
        objEvent->directionSequenceIndex = 16;
        ShiftObjectEventCoords(objEvent, x, y);
        ObjectEventUpdateElevation(objEvent, NULL);
        return TRUE;
    }
}

static bool8 FacingHandler_ForcedFacingChange(struct LinkPlayerObjectEvent *linkPlayerObjEvent, struct ObjectEvent *objEvent, enum Direction dir)
{
    linkDirection(objEvent) = FlipVerticalAndClearForced(dir, linkDirection(objEvent));
    return FALSE;
}

// This is called every time a free movement happens. Most of the time it's a No-Op.
static void MovementStatusHandler_EnterFreeMode(struct LinkPlayerObjectEvent *linkPlayerObjEvent, struct ObjectEvent *objEvent)
{
    linkPlayerObjEvent->movementMode = MOVEMENT_MODE_FREE;
}

static void MovementStatusHandler_TryAdvanceScript(struct LinkPlayerObjectEvent *linkPlayerObjEvent, struct ObjectEvent *objEvent)
{
    objEvent->directionSequenceIndex--;
    linkPlayerObjEvent->movementMode = MOVEMENT_MODE_FROZEN;
    MoveCoords(linkDirection(objEvent), &objEvent->initialCoords.x, &objEvent->initialCoords.y);
    if (!objEvent->directionSequenceIndex)
    {
        ShiftStillObjectEventCoords(objEvent);
        linkPlayerObjEvent->movementMode = MOVEMENT_MODE_SCRIPTED;
    }
}

// Flip Up/Down facing codes. If newFacing doesn't specify a direction, default
// to oldFacing. Note that this clears also the "FORCED" part of the facing code,
// even for Left/Right codes.
static enum Direction FlipVerticalAndClearForced(u8 newFacing, u8 oldFacing)
{
    switch (newFacing)
    {
    case FACING_UP:
    case FACING_FORCED_UP:
        return DIR_NORTH;
    case FACING_DOWN:
    case FACING_FORCED_DOWN:
        return DIR_SOUTH;
    case FACING_LEFT:
    case FACING_FORCED_LEFT:
        return DIR_WEST;
    case FACING_RIGHT:
    case FACING_FORCED_RIGHT:
        return DIR_EAST;
    }
    return oldFacing;
}

static u8 LinkPlayerGetCollision(u8 selfObjEventId, enum Direction direction, s16 x, s16 y)
{
    u8 i;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (i != selfObjEventId)
        {
            if ((gObjectEvents[i].currentCoords.x == x && gObjectEvents[i].currentCoords.y == y)
             || (gObjectEvents[i].previousCoords.x == x && gObjectEvents[i].previousCoords.y == y))
            {
                return 1;
            }
        }
    }
    return MapGridGetCollisionAt(x, y);
}

static void CreateLinkPlayerSprite(u8 linkPlayerId, enum GameVersion gameVersion)
{
    struct LinkPlayerObjectEvent *linkPlayerObjEvent = &gLinkPlayerObjectEvents[linkPlayerId];
    u8 objEventId = linkPlayerObjEvent->objEventId;
    struct ObjectEvent *objEvent = &gObjectEvents[objEventId];
    struct Sprite *sprite;

    if (linkPlayerObjEvent->active)
    {   
        u16 graphicsId;

        if (linkPlayerId == 0)
            graphicsId = linkGender(objEvent) == MALE ? OBJ_EVENT_GFX_PLAYER_M_NORMAL : OBJ_EVENT_GFX_PLAYER_F_NORMAL;
        else
            graphicsId = linkGender(objEvent) == MALE ? OBJ_EVENT_GFX_PLAYER_2_M_NORMAL : OBJ_EVENT_GFX_PLAYER_2_F_NORMAL;

        objEvent->spriteId = CreateObjectGraphicsSprite(graphicsId, SpriteCB_LinkPlayer, 0, 0, 0);

        // switch (gameVersion)
        // {
        // case VERSION_FIRE_RED:
        // case VERSION_LEAF_GREEN:
        //     objEvent->spriteId = CreateObjectGraphicsSprite(GetFRLGAvatarGraphicsIdByGender(linkGender(objEvent)), SpriteCB_LinkPlayer, 0, 0, 0);
        //     break;
        // case VERSION_RUBY:
        // case VERSION_SAPPHIRE:
        //     objEvent->spriteId = CreateObjectGraphicsSprite(GetRSAvatarGraphicsIdByGender(linkGender(objEvent)), SpriteCB_LinkPlayer, 0, 0, 0);
        //     break;
        // case VERSION_EMERALD:
        //     objEvent->spriteId = CreateObjectGraphicsSprite(GetRivalAvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, linkGender(objEvent)), SpriteCB_LinkPlayer, 0, 0, 0);
        //     break;
        // default:
        //     break;
        // }

        sprite = &gSprites[objEvent->spriteId];
        sprite->coordOffsetEnabled = TRUE;
        sprite->data[0] = linkPlayerId;
        objEvent->triggerGroundEffectsOnMove = FALSE;
        objEvent->localId = OBJ_EVENT_ID_DYNAMIC_BASE + linkPlayerId;
        SetUpShadow(objEvent);
    }
}

static void SpriteCB_LinkPlayer(struct Sprite *sprite)
{
    struct LinkPlayerObjectEvent *linkPlayerObjEvent = &gLinkPlayerObjectEvents[sprite->data[0]];
    struct ObjectEvent *objEvent = &gObjectEvents[linkPlayerObjEvent->objEventId];
    sprite->x = objEvent->initialCoords.x;
    sprite->y = objEvent->initialCoords.y;
    SetObjectSubpriorityByElevation(objEvent->previousElevation, sprite, 1);
    sprite->oam.priority = ElevationToPriority(objEvent->previousElevation);

    if (linkPlayerObjEvent->movementMode == MOVEMENT_MODE_FREE)
        StartSpriteAnim(sprite, GetFaceDirectionAnimNum(linkDirection(objEvent)));
    else
        StartSpriteAnimIfDifferent(sprite, GetMoveDirectionAnimNum(linkDirection(objEvent)));

    UpdateObjectEventSpriteInvisibility(sprite, FALSE);
    if (objEvent->triggerGroundEffectsOnMove)
    {
        sprite->invisible = ((sprite->data[7] & 4) >> 2);
        sprite->data[7]++;
    }
}

// ----------------
// Item Header Descriptions
// Item Description Header

#define ITEM_ICON_X     26
#define ITEM_ICON_Y     24
#define ITEM_TAG        0x2722 //same as money label

bool8 GetSetItemObtained(enum Item item, enum ItemObtainFlags caseId)
{
#if OW_SHOW_ITEM_DESCRIPTIONS == OW_ITEM_DESCRIPTIONS_FIRST_TIME
    u8 index = item / 8;
    u8 bit = item % 8;
    u8 mask = 1 << bit;
    switch (caseId)
    {
    case FLAG_GET_ITEM_OBTAINED:
        return gSaveBlock3Ptr->itemFlags[index] & mask;
    case FLAG_SET_ITEM_OBTAINED:
        gSaveBlock3Ptr->itemFlags[index] |= mask;
        return TRUE;
    }
#endif
    return FALSE;
}

EWRAM_DATA static u8 sHeaderBoxWindowId = 0;
EWRAM_DATA u8 sItemIconSpriteId = 0;
EWRAM_DATA u8 sItemIconSpriteId2 = 0;

static void ShowItemIconSprite(enum Item item, bool8 firstTime, bool8 flash);
static void DestroyItemIconSprite(void);

static u8 ReformatItemDescription(enum Item item, u8 *dest)
{
    u8 count = 0;
    u8 numLines = 1;
    u8 maxChars = 32;
    u8 *desc = (u8 *)GetItemDescription(item);

    while (*desc != EOS)
    {
        if (count >= maxChars)
        {
            while (*desc != CHAR_SPACE && *desc != CHAR_NEWLINE)
            {
                *dest = *desc;  //finish word
                dest++;
                desc++;
            }

            *dest = CHAR_NEWLINE;
            count = 0;
            numLines++;
            dest++;
            desc++;
            continue;
        }

        *dest = *desc;
        if (*desc == CHAR_NEWLINE)
        {
            *dest = CHAR_SPACE;
        }

        dest++;
        desc++;
        count++;
    }

    // finish string
    *dest = EOS;
    return numLines;
}

void ScriptShowItemDescription(struct ScriptContext *ctx)
{
    if (OW_SHOW_ITEM_DESCRIPTIONS == OW_ITEM_DESCRIPTIONS_OFF)
    {
        (void) ScriptReadByte(ctx);
        return;
    }

    u8 headerType = ScriptReadByte(ctx);

    Script_RequestEffects(SCREFF_V1 | SCREFF_HARDWARE);

    struct WindowTemplate template;
    enum Item item = gSpecialVar_0x8006;
    u8 textY;
    u8 *dst;
    bool8 handleFlash = FALSE;

    if (GetFlashLevel() > 0 || InBattlePyramid())
        handleFlash = TRUE;

    if (headerType == 1) // berry
        dst = gStringVar3;
    else
        dst = gStringVar1;

    if (GetSetItemObtained(item, FLAG_GET_ITEM_OBTAINED))
    {
        ShowItemIconSprite(item, FALSE, handleFlash);
        return; //no box if item obtained previously
    }

    SetWindowTemplateFields(&template, 0, 1, 1, 28, 3, 15, 8);
    sHeaderBoxWindowId = AddWindow(&template);
    FillWindowPixelBuffer(sHeaderBoxWindowId, PIXEL_FILL(0));
    PutWindowTilemap(sHeaderBoxWindowId);
    CopyWindowToVram(sHeaderBoxWindowId, 3);
    SetStandardWindowBorderStyle(sHeaderBoxWindowId, FALSE);
    DrawStdFrameWithCustomTileAndPalette(sHeaderBoxWindowId, FALSE, 0x214, 14);

    if (ReformatItemDescription(item, dst) == 1)
        textY = 4;
    else
        textY = 0;

    ShowItemIconSprite(item, TRUE, handleFlash);
    AddTextPrinterParameterized(sHeaderBoxWindowId, 0, dst, ITEM_ICON_X + 2, textY, 0, NULL);
}

void ScriptHideItemDescription(struct ScriptContext *ctx)
{
    if (OW_SHOW_ITEM_DESCRIPTIONS == OW_ITEM_DESCRIPTIONS_OFF)
        return;

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE | SCREFF_HARDWARE);

    DestroyItemIconSprite();

    if (!GetSetItemObtained(gSpecialVar_0x8006, FLAG_GET_ITEM_OBTAINED))
    {
        //header box only exists if haven't seen item before
        GetSetItemObtained(gSpecialVar_0x8006, FLAG_SET_ITEM_OBTAINED);
        ClearStdWindowAndFrameToTransparent(sHeaderBoxWindowId, FALSE);
        CopyWindowToVram(sHeaderBoxWindowId, 3);
        RemoveWindow(sHeaderBoxWindowId);
    }
}

static void ShowItemIconSprite(enum Item item, bool8 firstTime, bool8 flash)
{
    s16 x = 0, y = 0;
    u8 iconSpriteId;
    u8 spriteId2 = MAX_SPRITES;

    if (flash)
    {
        SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJWIN_ON);
        SetGpuRegBits(REG_OFFSET_WINOUT, WINOUT_WINOBJ_OBJ);
    }

    iconSpriteId = AddItemIconSprite(ITEM_TAG, ITEM_TAG, item);
    if (flash)
        spriteId2 = AddItemIconSprite(ITEM_TAG, ITEM_TAG, item);
    if (iconSpriteId != MAX_SPRITES)
    {
        if (!firstTime)
        {
            //show in message box
            x = 213;
            y = 140;
        }
        else
        {
            // show in header box
            x = ITEM_ICON_X;
            y = ITEM_ICON_Y;
        }

        gSprites[iconSpriteId].x2 = x;
        gSprites[iconSpriteId].y2 = y;
        gSprites[iconSpriteId].oam.priority = 0;
    }

    if (spriteId2 != MAX_SPRITES)
    {
        gSprites[spriteId2].x2 = x;
        gSprites[spriteId2].y2 = y;
        gSprites[spriteId2].oam.priority = 0;
        gSprites[spriteId2].oam.objMode = ST_OAM_OBJ_WINDOW;
        sItemIconSpriteId2 = spriteId2;
    }

    sItemIconSpriteId = iconSpriteId;
}

static void DestroyItemIconSprite(void)
{
    FreeSpriteTilesByTag(ITEM_TAG);
    FreeSpritePaletteByTag(ITEM_TAG);
    FreeSpriteOamMatrix(&gSprites[sItemIconSpriteId]);
    DestroySprite(&gSprites[sItemIconSpriteId]);

    if ((GetFlashLevel() > 0 || InBattlePyramid()) && sItemIconSpriteId2 != MAX_SPRITES)
    {
        FreeSpriteOamMatrix(&gSprites[sItemIconSpriteId2]);
        DestroySprite(&gSprites[sItemIconSpriteId2]);
    }
}

// returns old sHoursOverride
u16 SetTimeOfDay(u16 hours)
{
    u16 oldHours = sHoursOverride;
    sHoursOverride = hours;
    gTimeUpdateCounter = 0;
    return oldHours;
}

// Credits

void Overworld_CreditsMainCB(void)
{
    bool8 fading = !!gPaletteFade.active;
    if (fading)
        SetVBlankCallback(NULL);
    RunTasks();
    AnimateSprites();
    CameraUpdateNoObjectRefresh();
    UpdateCameraPanning();
    BuildOamBuffer();
    UpdatePaletteFade();
    UpdateTilesetAnimations();
    DoScheduledBgTilemapCopiesToVram();
    if (fading)
        SetFieldVBlankCallback();
}

static bool8 FieldCB2_Credits_WaitFade(void)
{
    if (gPaletteFade.active)
        return TRUE;
    else
        return FALSE;
}

bool32 Overworld_DoScrollSceneForCredits(u8 *state_p, const struct CreditsOverworldCmd * script)
{
    sCreditsOverworld_Script = script;
    return SetUpScrollSceneForCredits(state_p, 0);
}

static bool32 SetUpScrollSceneForCredits(u8 *state, u8 unused)
{
    struct WarpData warp;
    switch (*state)
    {
    case 0:
        sCreditsOverworld_CmdIndex = 0;
        sCreditsOverworld_CmdLength = 0;
        (*state)++;
        return FALSE;
    case 1:
        warp.mapGroup = sCreditsOverworld_Script[sCreditsOverworld_CmdIndex].unk_2;
        warp.mapNum = sCreditsOverworld_Script[sCreditsOverworld_CmdIndex].unk_4;
        warp.warpId = -1;
        sCreditsOverworld_CmdIndex++;
        warp.x = sCreditsOverworld_Script[sCreditsOverworld_CmdIndex].unk_0;
        warp.y = sCreditsOverworld_Script[sCreditsOverworld_CmdIndex].unk_2;
        sWarpDestination = warp;
        sCreditsOverworld_CmdLength = sCreditsOverworld_Script[sCreditsOverworld_CmdIndex].unk_4;
        WarpIntoMap();
        gPaletteFade.bufferTransferDisabled = TRUE;
        ScriptContext_Init();
        UnlockPlayerFieldControls();
        SetMainCallback1(NULL);
        gFieldCallback2 = FieldCB2_Credits_WaitFade;
        gMain.state = 0;
        (*state)++;
        return FALSE;
    case 2:
        if (MapLdr_Credits())
        {
            (*state)++;
            return FALSE;
        }
        break;
    case 3:
        gFieldCamera.callback = CameraCB_CreditsPan;
        SetFieldVBlankCallback();
        *state = 0;
        return TRUE;
    }
    return FALSE;
}

static bool8 MapLdr_Credits(void)
{
    u8 *state = &gMain.state;
    switch (*state)
    {
    case 0:
        InitOverworldBgs_NoResetHeap();
        LoadMapFromWarp(FALSE);
        (*state)++;
        break;
    case 1:
        ScanlineEffect_Clear();
        ResetAllPicSprites();
        ResetCameraUpdateInfo();
        InstallCameraPanAheadCallback();
        FieldEffectActiveListClear();
        StartWeather();
        ResumePausedWeather();
        SetUpFieldTasks();
        RunOnResumeMapScript();
        (*state)++;
        break;
    case 2:
        InitCurrentFlashLevelScanlineEffect();
        InitOverworldGraphicsRegistersCreditsFrlg();
        (*state)++;
        break;
    case 3:
        ResetFieldCamera();
        (*state)++;
        break;
    case 4:
        CopyPrimaryTilesetToVram(gMapHeader.mapLayout);
        (*state)++;
        break;
    case 5:
        CopySecondaryTilesetToVram(gMapHeader.mapLayout);
        (*state)++;
        break;
    case 6:
        if (FreeTempTileDataBuffersIfPossible() != TRUE)
        {
            LoadMapTilesetPalettes(gMapHeader.mapLayout);
            (*state)++;
        }
        break;
    case 7:
        DrawWholeMapView();
        (*state)++;
        break;
    case 8:
        InitTilesetAnimations();
        gPaletteFade.bufferTransferDisabled = FALSE;
        FadeSelectedPals(FADE_FROM_BLACK, 0, 0x3FFFFFFF);
        (*state)++;
        break;
    default:
        return TRUE;
    }
    return FALSE;
}

static void CameraCB_CreditsPan(struct CameraObject * camera)
{
    if (sCreditsOverworld_CmdLength == 0)
    {
        sCreditsOverworld_CmdIndex++;
        switch (sCreditsOverworld_Script[sCreditsOverworld_CmdIndex].unk_0)
        {
        case CREDITSOVWLDCMD_FC:
        case CREDITSOVWLDCMD_LOADMAP:
            return;
        case CREDITSOVWLDCMD_FF:
            camera->movementSpeedX = 0;
            camera->movementSpeedY = 0;
            camera->callback = NULL;
            CreateTask(Task_OvwldCredits_FadeOut, 0);
            return;
        case CREDITSOVWLDCMD_FB:
            camera->movementSpeedX = 0;
            camera->movementSpeedY = 0;
            camera->callback = NULL;
            break;
        case CREDITSOVWLDCMD_END:
            camera->movementSpeedX = 0;
            camera->movementSpeedY = 0;
            camera->callback = NULL;
            return;
        default:
            sCreditsOverworld_CmdLength = sCreditsOverworld_Script[sCreditsOverworld_CmdIndex].unk_4;
            camera->movementSpeedX = sCreditsOverworld_Script[sCreditsOverworld_CmdIndex].unk_0;
            camera->movementSpeedY = sCreditsOverworld_Script[sCreditsOverworld_CmdIndex].unk_2;
            break;
        }
    }
    if (sCreditsOverworld_Script[sCreditsOverworld_CmdIndex].unk_0 == 0xFF)
    {
        camera->movementSpeedX = 0;
        camera->movementSpeedY = 0;
    }
    else
        sCreditsOverworld_CmdLength--;
}

static void Task_OvwldCredits_FadeOut(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_OvwldCredits_WaitFade;
}

static void Task_OvwldCredits_WaitFade(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        CleanupOverworldWindowsAndTilemaps();
        SetMainCallback2(CB2_LoadMap);
        DestroyTask(taskId);
    }
}
