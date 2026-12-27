#include "global.h"
#include "gflib.h"
#include "champion_scene.h"
#include "decompress.h"
#include "m4a.h"
#include "overworld.h"
#include "palette.h"
#include "quest_log.h"
#include "random.h"
#include "scanline_effect.h"
#include "script.h"
#include "task.h"
#include "util.h"
#include "constants/songs.h"

// Cutscene played before the final battle against the rival:
//  1. the empty hall, with the steel door shut
//  2. the door slowly rises while the camera follows it (feet, legs, torso)
//  3. close-up of the rival's face, on the climax of MUS_CHAMPION_GATE
// All the timings are in frames and follow the song (120 BPM, 1 bar = 119.5 frames).

#define T_RUMBLE     130
#define T_DOOR       239
#define T_HOLD       780
#define T_FACE       956
#define T_FADE_OUT  1150
#define T_END       1180

#define LETTERBOX     16
#define DOOR_HOLD    118 // how far the door goes before stopping at the rival's neck

#define FX_TAG 0x1000

#define PAL_HALL   0   // BG palettes 0-2
#define PAL_RIVAL  48
#define PAL_LIGHT  64

struct ChampionScene
{
    u16 timer;
    u16 frameCounter;
    s16 camY;
    s16 doorY;
    s16 shakeX;
    s16 shakeY;
    u8 shot;
    u8 letterbox;
    u8 skipFade;
    bool8 skipping;
    u16 zoom; // 8.8, texture pixels per screen pixel
};

static EWRAM_DATA struct ChampionScene *sScene = NULL;

static const u32 sHall_Tiles[] = INCBIN_U32("graphics/champion_scene/hall_tiles.bin.lz");
static const u32 sHall_Map[] = INCBIN_U32("graphics/champion_scene/hall_map.bin.lz");
static const u32 sFrame_Tiles[] = INCBIN_U32("graphics/champion_scene/frame_tiles.bin.lz");
static const u32 sFrame_Map[] = INCBIN_U32("graphics/champion_scene/frame_map.bin.lz");
static const u32 sDoor_Tiles[] = INCBIN_U32("graphics/champion_scene/door_tiles.bin.lz");
static const u32 sDoor_Map[] = INCBIN_U32("graphics/champion_scene/door_map.bin.lz");
static const u32 sRival_Tiles[] = INCBIN_U32("graphics/champion_scene/rival_tiles.bin.lz");
static const u16 sBg_Pal[] = INCBIN_U16("graphics/champion_scene/bg_pal.bin");
static const u16 sCloseUp_Pal[] = INCBIN_U16("graphics/champion_scene/close_pal.bin");
static const u32 sFx_Tiles[] = INCBIN_U32("graphics/champion_scene/fx_tiles.bin.lz");
static const u16 sFx_Pal[] = INCBIN_U16("graphics/champion_scene/fx_pal.bin");

static const struct CompressedSpriteSheet sFxSheet = {sFx_Tiles, (16 * 3 + 1) * TILE_SIZE_4BPP, FX_TAG};
static const struct SpritePalette sFxPalette = {sFx_Pal, FX_TAG};

static const struct OamData sOam_Steam = {
    .objMode = ST_OAM_OBJ_BLEND,
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .priority = 0,
};

static const struct OamData sOam_Dust = {
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 0,
};

static const union AnimCmd sAnim_Steam[] = {
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(16, 14),
    ANIMCMD_FRAME(32, 20),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_Dust[] = {
    ANIMCMD_FRAME(48, 1),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_Steam[] = {sAnim_Steam};
static const union AnimCmd *const sAnims_Dust[] = {sAnim_Dust};

static void SpriteCB_Steam(struct Sprite *sprite);
static void SpriteCB_Dust(struct Sprite *sprite);

static const struct SpriteTemplate sTemplate_Steam = {
    .tileTag = FX_TAG,
    .paletteTag = FX_TAG,
    .oam = &sOam_Steam,
    .anims = sAnims_Steam,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Steam,
};

static const struct SpriteTemplate sTemplate_Dust = {
    .tileTag = FX_TAG,
    .paletteTag = FX_TAG,
    .oam = &sOam_Dust,
    .anims = sAnims_Dust,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Dust,
};

static void CB2_InitScene(void);
static void CB2_Scene(void);

void DoChampionGateScene(void)
{
    QuestLog_CutRecording();
    LockPlayerFieldControls();
    SetMainCallback2(CB2_InitScene);
}

static void SpriteCB_Steam(struct Sprite *sprite)
{
    sprite->data[2] += sprite->data[0];
    sprite->data[3] += sprite->data[1];
    sprite->x2 = sprite->data[2] >> 4;
    sprite->y2 = sprite->data[3] >> 4;
    if (sprite->animEnded || sScene->shot != 1)
        DestroySprite(sprite);
}

static void SpriteCB_Dust(struct Sprite *sprite)
{
    sprite->data[1] += 2;
    sprite->data[3] += sprite->data[1];
    sprite->y2 = sprite->data[3] >> 4;
    if (sprite->y + sprite->y2 > 144 || sprite->data[5] != sScene->shot)
        DestroySprite(sprite);
}

static void AddSteam(s16 x, s16 y, s16 dx)
{
    u8 id = CreateSprite(&sTemplate_Steam, x, y, 0);

    if (id != MAX_SPRITES)
    {
        gSprites[id].data[0] = dx + (Random() % 9) - 4;
        gSprites[id].data[1] = -(s16)(Random() % 14) - 4;
    }
}

static void AddDust(s16 y)
{
    u8 id = CreateSprite(&sTemplate_Dust, 52 + Random() % 136, y, 0);

    if (id != MAX_SPRITES)
        gSprites[id].data[5] = sScene->shot;
}

static void SetAffine(s16 texX, s16 texY, s16 dispX, s16 dispY, u16 scale)
{
    SetGpuReg(REG_OFFSET_BG2PA, scale);
    SetGpuReg(REG_OFFSET_BG2PB, 0);
    SetGpuReg(REG_OFFSET_BG2PC, 0);
    SetGpuReg(REG_OFFSET_BG2PD, scale);
    REG_BG2X = ((s32)texX << 8) - (s32)scale * dispX;
    REG_BG2Y = ((s32)texY << 8) - (s32)scale * dispY;
}

static void VBlankCB_Scene(void)
{
    s16 x = sScene->shakeX;
    s16 y = sScene->shakeY;

    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(sScene->letterbox, 160 - sScene->letterbox));
    SetGpuReg(REG_OFFSET_BG0HOFS, x);
    switch (sScene->shot)
    {
    case 0:
        SetGpuReg(REG_OFFSET_BG0VOFS, y);
        break;
    case 1:
        SetGpuReg(REG_OFFSET_BG0VOFS, sScene->camY + y);
        SetGpuReg(REG_OFFSET_BG1HOFS, x);
        SetGpuReg(REG_OFFSET_BG1VOFS, sScene->camY + y + sScene->doorY);
        SetAffine(64, 64, 120 - x, 128 - sScene->camY - y, sScene->zoom);
        break;
    case 2:
        SetAffine(64, 36, 120 - x, 84 - y, sScene->zoom);
        break;
    }
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void LoadShot(u8 shot)
{
    sScene->shot = shot;
    sScene->shakeX = 0;
    sScene->shakeY = 0;
    switch (shot)
    {
    case 0:
        LZ77UnCompVram(sHall_Tiles, (void *)BG_CHAR_ADDR(0));
        LZ77UnCompVram(sHall_Map, (void *)BG_SCREEN_ADDR(30));
        SetGpuReg(REG_OFFSET_BG0CNT, BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(30) | BGCNT_16COLOR | BGCNT_TXT256x256);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON);
        break;
    case 1:
        LZ77UnCompVram(sFrame_Tiles, (void *)BG_CHAR_ADDR(0));
        LZ77UnCompVram(sFrame_Map, (void *)BG_SCREEN_ADDR(30));
        sScene->camY = 96;
        sScene->doorY = 0;
        sScene->zoom = 171;
        SetGpuReg(REG_OFFSET_BG0CNT, BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(30) | BGCNT_16COLOR | BGCNT_TXT256x256);
        SetGpuReg(REG_OFFSET_BG1CNT, BGCNT_PRIORITY(1) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(28) | BGCNT_16COLOR | BGCNT_TXT256x512);
        SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(26) | BGCNT_256COLOR | BGCNT_AFF128x128);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON);
        break;
    case 2:
        sScene->zoom = 134;
        LoadPalette(sCloseUp_Pal, PAL_LIGHT, sizeof(sCloseUp_Pal));
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG2_ON | DISPCNT_WIN0_ON);
        break;
    }
}

static void CB2_InitScene(void)
{
    u32 i;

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
        sScene = AllocZeroed(sizeof(*sScene));
        gMain.state++;
        break;
    case 1:
        LZ77UnCompVram(sDoor_Tiles, (void *)BG_CHAR_ADDR(1));
        LZ77UnCompVram(sDoor_Map, (void *)BG_SCREEN_ADDR(28));
        LZ77UnCompVram(sRival_Tiles, (void *)BG_CHAR_ADDR(2));
        for (i = 0; i < 128; i++) // 16x16 affine map, two 8-bit tiles per write
            ((vu16 *)BG_SCREEN_ADDR(26))[i] = (i * 2) | ((i * 2 + 1) << 8);
        LoadCompressedSpriteSheet(&sFxSheet);
        LoadSpritePalette(&sFxPalette);
        LoadPalette(sBg_Pal, 0, sizeof(sBg_Pal));
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        gMain.state++;
        break;
    case 2:
        SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0, 240));
        SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(0, 160));
        SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN0_CLR);
        SetGpuReg(REG_OFFSET_WINOUT, 0);
        SetGpuReg(REG_OFFSET_MOSAIC, 0);
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_BG_ALL | BLDCNT_EFFECT_BLEND);
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(7, 12));
        SetGpuReg(REG_OFFSET_BLDY, 0);
        LoadShot(0);
        EnableInterrupts(INTR_FLAG_VBLANK);
        SetVBlankCallback(VBlankCB_Scene);
        PlayBGM(MUS_CHAMPION_GATE);
        gMain.state = 0;
        SetMainCallback2(CB2_Scene);
        break;
    }
}

static void Shake(u8 power)
{
    if (sScene->timer & 1)
        return;
    sScene->shakeX = (Random() % (power * 2 + 1)) - power;
    sScene->shakeY = (Random() % (power * 2 + 1)) - power;
}

static void NoShake(void)
{
    sScene->shakeX = 0;
    sScene->shakeY = 0;
}

static u8 Clamp16(s32 value)
{
    if (value < 0)
        return 0;
    if (value > 16)
        return 16;
    return value;
}

static void Shot_Hall(u16 t)
{
    u8 dark = Clamp16(16 - t / 5);

    if (t < 64)
        sScene->letterbox = t / 4;
    else
        sScene->letterbox = LETTERBOX;

    if (t >= T_RUMBLE)
    {
        if (t == T_RUMBLE)
            PlaySE(SE_M_EARTHQUAKE);
        Shake(t < 190 ? 1 : 2);
        if (t % 5 == 0)
            AddDust(24 + Random() % 20);
        // cut to black right before the next shot
        if (t > T_DOOR - 8)
            dark = Clamp16((t - (T_DOOR - 8)) * 2);
    }
    BlendPalette(PAL_HALL, 32, dark, RGB_BLACK);
    BlendPalette(OBJ_PLTT_OFFSET, 16, dark, RGB_BLACK);
}

static void Shot_Door(u16 t)
{
    u16 f = t - T_DOOR;
    s32 bottom;
    s32 cam;

    // First a strip of light, then a slow rise; the door stops at the neck and trembles
    if (f < 40)
        sScene->doorY = f / 10;
    else if (t < T_HOLD)
        sScene->doorY = 4 + (s32)(f - 40) * (DOOR_HOLD - 4) / (T_HOLD - T_DOOR - 40);
    else
        sScene->doorY = DOOR_HOLD + ((t >> 1) & 1);

    bottom = 224 - sScene->doorY;
    cam = bottom - 78;
    if (cam > 96)
        cam = 96;
    if (cam < 0)
        cam = 0;
    if (sScene->camY > cam)
        sScene->camY = cam;

    if (f == 0)
        PlaySE(SE_M_STRENGTH);
    if (t == T_HOLD)
        PlaySE(SE_M_EARTHQUAKE);

    if (t >= T_HOLD + 60)
        Shake(2);
    else if ((f % 60) < 10)
        Shake(1);
    else
        NoShake();

    if (f < 150 && f % 6 == 0)
    {
        s16 y = bottom - sScene->camY;
        AddSteam(56, y, -10);
        AddSteam(184, y, 10);
        if (f % 12 == 0)
            AddSteam(72 + Random() % 96, y + 4, 0);
    }
    if (t % 9 == 0 || (t >= T_HOLD && t % 3 == 0))
        AddDust(LETTERBOX);

    // The hall gets brighter as the light comes in, the rival is only a dim figure
    BlendPalette(PAL_HALL, 32, Clamp16(10 - sScene->doorY / 14) + (f < 8 ? Clamp16(6 - f) : 0), RGB_BLACK);
    BlendPalette(PAL_RIVAL, 16, 8, RGB(1, 1, 4));
    BlendPalette(PAL_LIGHT, 48, Clamp16(8 - f / 20), RGB_WHITEALPHA);
    BlendPalette(OBJ_PLTT_OFFSET, 16, 0, RGB_BLACK);
}

static void Shot_Face(u16 t)
{
    u16 f = t - T_FACE;
    u8 white = Clamp16(16 - f / 2);

    if (f == 0)
        PlaySE(SE_M_EXPLOSION);
    sScene->zoom = 134 - f / 6;
    // the song hits again on beats 2 and 4
    if (f < 24 || (f >= 60 && f < 72) || (f >= 119 && f < 137) || (f >= 179 && f < 191))
        Shake(f < 24 ? 3 : 2);
    else
        NoShake();
    if (f >= 119 && f < 131)
        white = 12 - (f - 119);

    if (t < T_FADE_OUT)
        BlendPalette(PAL_RIVAL, 16 + 48, white, RGB_WHITEALPHA);
    else
        BlendPalette(PAL_RIVAL, 16 + 48, Clamp16((t - T_FADE_OUT) * 2 / 3), RGB_BLACK);
}

static void EndScene(void)
{
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    ResetSpriteData();
    FreeAllSpritePalettes();
    FREE_AND_SET_NULL(sScene);
    SetMainCallback2(CB2_ReturnToFieldContinueScript);
}

static void CB2_Scene(void)
{
    u16 t = sScene->timer;

    if (t == T_DOOR)
        LoadShot(1);
    else if (t == T_FACE)
        LoadShot(2);

    if (t < T_DOOR)
        Shot_Hall(t);
    else if (t < T_FACE)
        Shot_Door(t);
    else
        Shot_Face(t);

    // START skips the scene
    if (JOY_NEW(START_BUTTON) && t > 30 && t < T_FADE_OUT)
        sScene->skipping = TRUE;
    if (sScene->skipping)
    {
        sScene->skipFade++;
        BlendPalettes(PALETTES_ALL, Clamp16(sScene->skipFade), RGB_BLACK);
    }

    RunTasks();
    AnimateSprites();
    BuildOamBuffer();

    if (sScene->skipFade > 18 || t >= T_END)
        EndScene();
    else
        sScene->timer++;
}
