#include "global.h"
#include "gflib.h"
#include "hood_scene.h"
#include "decompress.h"
#include "overworld.h"
#include "palette.h"
#include "quest_log.h"
#include "scanline_effect.h"
#include "script.h"
#include "task.h"
#include "constants/songs.h"

// Cutscene of Monte Bilpopo: the hooded trainer uncovers his face.
// One 128x128 texture holds six pictures of 64x42, shown four times larger.

#define T_HANDS    100
#define T_GRIP     150
#define T_PULL     220
#define T_FLASH    285
#define T_SMILE    430
#define T_FADE_OUT 560
#define T_END      595

struct HoodScene
{
    u16 timer;
    u16 scale; // 8.8, texture pixels per screen pixel
    u8 picture;
    s8 shake;
    bool8 skipping;
};

static EWRAM_DATA struct HoodScene *sHood = NULL;

static const u32 sHood_Tiles[] = INCBIN_U32("graphics/hood_scene/tiles.bin.lz");
static const u16 sHood_Pal[] = INCBIN_U16("graphics/hood_scene/pal.bin");

static void CB2_InitHoodScene(void);
static void CB2_HoodScene(void);

void DoHoodScene(void)
{
    QuestLog_CutRecording();
    LockPlayerFieldControls();
    SetMainCallback2(CB2_InitHoodScene);
}

static void VBlankCB_HoodScene(void)
{
    s32 texX = (sHood->picture % 2) * 64 + 32;
    s32 texY = (sHood->picture / 2) * 42 + 20;

    SetGpuReg(REG_OFFSET_BG2PA, sHood->scale);
    SetGpuReg(REG_OFFSET_BG2PB, 0);
    SetGpuReg(REG_OFFSET_BG2PC, 0);
    SetGpuReg(REG_OFFSET_BG2PD, sHood->scale);
    REG_BG2X = (texX << 8) - (s32)sHood->scale * (120 + sHood->shake);
    REG_BG2Y = (texY << 8) - (s32)sHood->scale * 80;
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_InitHoodScene(void)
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
        sHood = AllocZeroed(sizeof(*sHood));
        gMain.state++;
        break;
    case 1:
        LZ77UnCompVram(sHood_Tiles, (void *)BG_CHAR_ADDR(0));
        for (i = 0; i < 128; i++) // 16x16 affine map, two 8-bit tiles per write
            ((vu16 *)BG_SCREEN_ADDR(26))[i] = (i * 2) | ((i * 2 + 1) << 8);
        LoadPalette(sHood_Pal, 0, sizeof(sHood_Pal));
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        gMain.state++;
        break;
    case 2:
        sHood->scale = 64;
        SetGpuReg(REG_OFFSET_WININ, 0);
        SetGpuReg(REG_OFFSET_WINOUT, 0);
        SetGpuReg(REG_OFFSET_MOSAIC, 0);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDY, 0);
        SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(26) | BGCNT_256COLOR | BGCNT_AFF128x128);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG2_ON);
        EnableInterrupts(INTR_FLAG_VBLANK);
        SetVBlankCallback(VBlankCB_HoodScene);
        gMain.state = 0;
        SetMainCallback2(CB2_HoodScene);
        break;
    }
}

static u8 Clamp16(s32 value)
{
    if (value < 0)
        return 0;
    if (value > 16)
        return 16;
    return value;
}

static void EndHoodScene(void)
{
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    ResetSpriteData();
    FreeAllSpritePalettes();
    FREE_AND_SET_NULL(sHood);
    SetMainCallback2(CB2_ReturnToFieldContinueScript);
}

static void CB2_HoodScene(void)
{
    u16 t = sHood->timer;

    sHood->shake = 0;
    if (t < T_FLASH)
    {
        // The camera closes in on the hood until the flash
        sHood->scale = 64 - t / 20;
        if (t < T_HANDS)
            sHood->picture = 0;
        else if (t < T_GRIP)
            sHood->picture = 1;
        else if (t < T_PULL)
            sHood->picture = 2;
        else
            sHood->picture = 3;
        if (t == T_HANDS || t == T_GRIP)
            PlaySE(SE_M_SWIFT);
        if (t == T_PULL)
            PlaySE(SE_M_GUST);
        if (t >= T_PULL && t < T_PULL + 16)
            sHood->shake = (t & 2) ? 2 : -2;
        if (t < 34)
            BlendPalettes(PALETTES_ALL, Clamp16(16 - t / 2), RGB_BLACK);
        else
            BlendPalettes(PALETTES_ALL, Clamp16((t - (T_FLASH - 16))), RGB_WHITEALPHA);
    }
    else
    {
        if (t == T_FLASH)
        {
            PlaySE(SE_M_EXPLOSION);
            PlayNewMapMusic(MUS_OAK);
        }
        sHood->picture = t < T_SMILE ? 4 : 5;
        sHood->scale = 58 + Clamp16((t - T_FLASH) / 10) * 6 / 16;
        if (t < T_FADE_OUT)
            BlendPalettes(PALETTES_ALL, Clamp16(16 - (t - T_FLASH) / 3), RGB_WHITEALPHA);
        else
            BlendPalettes(PALETTES_ALL, Clamp16((t - T_FADE_OUT) / 2), RGB_BLACK);
    }

    RunTasks();
    AnimateSprites();
    BuildOamBuffer();

    if (t >= T_END)
        EndHoodScene();
    else
        sHood->timer++;
}
