#include "global.h"
#include "gflib.h"
#include "boat_scene.h"
#include "decompress.h"
#include "event_object_movement.h"
#include "field_fadetransition.h"
#include "field_player_avatar.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "quest_log.h"
#include "scanline_effect.h"
#include "script.h"
#include "task.h"
#include "trig.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/maps.h"
#include "constants/songs.h"

// The trip to Sunrise: the player and the whole party on the deck, at sunset.

#define T_FADE_IN    48
#define T_ISLAND     300 // the island shows up in the horizon
#define T_ARRIVE     780
#define T_FADE_OUT   840
#define T_END        900

#define ISLAND_TRAVEL 190

struct BoatScene
{
    u16 timer;
    u16 waves;
    u16 island;
    s16 bob;
    u8 bldY;
    u8 count;
    u8 playerSpriteId;
    u8 monSpriteIds[PARTY_SIZE];
};

static EWRAM_DATA struct BoatScene *sBoat = NULL;

static const u32 sBoat_Tiles[] = INCBIN_U32("graphics/boat_scene/tiles.bin.lz");
static const u32 sBoat_Maps[] = INCBIN_U32("graphics/boat_scene/maps.bin.lz");
static const u16 sBoat_Pal[] = INCBIN_U16("graphics/boat_scene/pal.bin");

#define PLAYER_X 192
#define PLAYER_Y 84

// The first Pokémon stands next to the player, the last two enjoy the view from the roof
static const s16 sMonCoords[PARTY_SIZE][2] =
{
    {167, 83},
    {145, 82},
    {123, 83},
    {102, 82},
    {72, 43},
    {46, 43},
};

static void CB2_InitBoatScene(void);
static void CB2_BoatScene(void);

void DoBoatScene(void)
{
    QuestLog_CutRecording();
    LockPlayerFieldControls();
    SetMainCallback2(CB2_InitBoatScene);
}

static void VBlankCB_BoatScene(void)
{
    SetGpuReg(REG_OFFSET_BG0HOFS, sBoat->waves);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    SetGpuReg(REG_OFFSET_BG1HOFS, 0);
    SetGpuReg(REG_OFFSET_BG1VOFS, -sBoat->bob);
    SetGpuReg(REG_OFFSET_BG2HOFS, sBoat->island);
    SetGpuReg(REG_OFFSET_BG2VOFS, 0);
    SetGpuReg(REG_OFFSET_BG3HOFS, 0);
    SetGpuReg(REG_OFFSET_BG3VOFS, 0);
    SetGpuReg(REG_OFFSET_BLDY, sBoat->bldY);
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CreatePassengers(void)
{
    u32 i;
    u16 species;
    struct Sprite *sprite;

    sBoat->playerSpriteId = CreateObjectGraphicsSprite(GetPlayerAvatarGraphicsIdByStateId(PLAYER_AVATAR_GFX_NORMAL), SpriteCallbackDummy, PLAYER_X, PLAYER_Y, 0);
    if (sBoat->playerSpriteId != MAX_SPRITES)
    {
        gSprites[sBoat->playerSpriteId].oam.priority = 2;
        StartSpriteAnim(&gSprites[sBoat->playerSpriteId], ANIM_STD_FACE_EAST);
    }

    LoadMonIconPalettes();
    for (i = 0; i < PARTY_SIZE; i++)
    {
        sBoat->monSpriteIds[i] = MAX_SPRITES;
        species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);
        if (species == SPECIES_NONE)
            continue;
        sBoat->monSpriteIds[i] = CreateMonIcon(species, SpriteCB_MonIcon, sMonCoords[i][0], sMonCoords[i][1], i + 1, GetMonData(&gPlayerParty[i], MON_DATA_PERSONALITY), TRUE);
        if (sBoat->monSpriteIds[i] != MAX_SPRITES)
        {
            sprite = &gSprites[sBoat->monSpriteIds[i]];
            sprite->oam.priority = 2;
        }
    }
}

static void CB2_InitBoatScene(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        SetHBlankCallback(NULL);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        ScanlineEffect_Stop();
        DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
        DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
        ResetTasks();
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetPaletteFade();
        sBoat = AllocZeroed(sizeof(*sBoat));
        gMain.state++;
        break;
    case 1:
        LZ77UnCompVram(sBoat_Tiles, (void *)BG_CHAR_ADDR(0));
        LZ77UnCompVram(sBoat_Maps, (void *)BG_SCREEN_ADDR(27));
        LoadPalette(sBoat_Pal, 0, sizeof(sBoat_Pal));
        gMain.state++;
        break;
    case 2:
        CreatePassengers();
        sBoat->bldY = 16;
        SetGpuReg(REG_OFFSET_WININ, 0);
        SetGpuReg(REG_OFFSET_WINOUT, 0);
        SetGpuReg(REG_OFFSET_MOSAIC, 0);
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG2 | BLDCNT_TGT1_BG3 | BLDCNT_TGT1_OBJ | BLDCNT_TGT1_BD | BLDCNT_EFFECT_DARKEN);
        SetGpuReg(REG_OFFSET_BLDY, 16);
        SetGpuReg(REG_OFFSET_BG0CNT, BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(27) | BGCNT_16COLOR | BGCNT_TXT256x256);
        SetGpuReg(REG_OFFSET_BG1CNT, BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(28) | BGCNT_16COLOR | BGCNT_TXT256x256);
        SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(29) | BGCNT_16COLOR | BGCNT_TXT512x256);
        SetGpuReg(REG_OFFSET_BG3CNT, BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(31) | BGCNT_16COLOR | BGCNT_TXT256x256);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON);
        EnableInterrupts(INTR_FLAG_VBLANK);
        SetVBlankCallback(VBlankCB_BoatScene);
        PlaySE(SE_SHIP);
        PlayNewMapMusic(MUS_SLOW_PALLET);
        gMain.state = 0;
        SetMainCallback2(CB2_BoatScene);
        break;
    }
}

static void EndBoatScene(void)
{
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    ResetSpriteData();
    FreeAllSpritePalettes();
    FREE_AND_SET_NULL(sBoat);
    SetWarpDestination(MAP_GROUP(MAP_SUNRISE_ISLAND), MAP_NUM(MAP_SUNRISE_ISLAND), WARP_ID_NONE, SUNRISE_DOCK_X, SUNRISE_DOCK_Y);
    PlaySE(SE_EXIT);
    gFieldCallback = FieldCB_DefaultWarpExit;
    WarpIntoMap();
    SetMainCallback2(CB2_LoadMap);
    ResetInitialPlayerAvatarState();
}

static void CB2_BoatScene(void)
{
    u32 i;
    u16 t = sBoat->timer;
    s16 hop;

    if (JOY_NEW(START_BUTTON | B_BUTTON) && t > T_FADE_IN && t < T_FADE_OUT)
        t = sBoat->timer = T_FADE_OUT;

    if (t < T_FADE_IN)
        sBoat->bldY = 16 - t / 3;
    else if (t >= T_FADE_OUT)
        sBoat->bldY = min(16, (t - T_FADE_OUT) / 3);
    else
        sBoat->bldY = 0;

    sBoat->waves = t / 2;
    if (t >= T_ISLAND)
        sBoat->island = min(ISLAND_TRAVEL, (t - T_ISLAND) * ISLAND_TRAVEL / (T_ARRIVE - T_ISLAND));
    sBoat->bob = Sin((t * 2) & 0xFF, 2);

    // The light goes from gold to dusk little by little
    if (t >= T_FADE_IN && t % 16 == 0)
        BlendPalettes(0xB, min(5, t / 160), RGB(19, 5, 9));

    if (sBoat->playerSpriteId != MAX_SPRITES)
        gSprites[sBoat->playerSpriteId].y2 = sBoat->bob;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (sBoat->monSpriteIds[i] == MAX_SPRITES)
            continue;
        // From time to time one of them jumps for joy
        hop = (t + i * 70) % 420;
        hop = hop < 32 ? Sin((hop * 8) & 0x7F, 7) : 0;
        gSprites[sBoat->monSpriteIds[i]].y2 = sBoat->bob - hop;
    }

    RunTasks();
    AnimateSprites();
    BuildOamBuffer();

    if (t >= T_END)
        EndBoatScene();
    else
        sBoat->timer++;
}
