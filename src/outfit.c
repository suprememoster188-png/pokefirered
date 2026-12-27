#include "global.h"
#include "gflib.h"
#include "cable_club.h"
#include "data.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "global.fieldmap.h"
#include "link.h"
#include "outfit.h"
#include "string_util.h"
#include "trainer_pokemon_sprites.h"
#include "constants/trainers.h"

// Hats and Pokémon shirts sold in Cogilys City.
// VAR_OUTFIT holds what the player wears: hat in the low byte, shirt in the high byte, 0 for the usual clothes.
// VAR_OUTFIT_OWNED has one bit for each thing bought: hats first, then shirts.

#define TRAINER_PIC_SIZE 0x800 // 64x64, 4bpp
#define NUM_HATS 6
#define NUM_SHIRTS 10
#define FACE_WIDTH 8
#define FACE_HEIGHT 7

struct Hat
{
    const u8 *name;
    u16 colors[2]; // Light, dark
};

struct Shirt
{
    const u8 *name;
    u16 colors[3]; // Light, dark, detail of the face
};

static const u8 sText_Hat0[] = _("CHAPÉU AZUL");
static const u8 sText_Hat1[] = _("CHAPÉU VERDE");
static const u8 sText_Hat2[] = _("CHAPÉU AMARELO");
static const u8 sText_Hat3[] = _("CHAPÉU ROSA");
static const u8 sText_Hat4[] = _("CHAPÉU PRETO");
static const u8 sText_Hat5[] = _("CHAPÉU ROXO");
static const u8 sText_Shirt0[] = _("ORVALHINY");
static const u8 sText_Shirt1[] = _("TALUCO");
static const u8 sText_Shirt2[] = _("UÇAMUD");
static const u8 sText_Shirt3[] = _("GRECASH");
static const u8 sText_Shirt4[] = _("MASHIKD");
static const u8 sText_Shirt5[] = _("A CLOUD");
static const u8 sText_Shirt6[] = _("PEAA01");
static const u8 sText_Shirt7[] = _("BERNEBTH");
static const u8 sText_Shirt8[] = _("PAVONÉO");
static const u8 sText_Shirt9[] = _("KENEDY");

static const struct Hat sHats[NUM_HATS] =
{
    {sText_Hat0, {RGB(11, 18, 31), RGB(5, 11, 23)}},
    {sText_Hat1, {RGB(11, 25, 13), RGB(5, 16, 8)}},
    {sText_Hat2, {RGB(31, 26, 10), RGB(25, 18, 5)}},
    {sText_Hat3, {RGB(31, 17, 23), RGB(25, 10, 17)}},
    {sText_Hat4, {RGB(11, 11, 13), RGB(6, 6, 7)}},
    {sText_Hat5, {RGB(21, 15, 28), RGB(13, 8, 21)}},
};

static const struct Shirt sShirts[NUM_SHIRTS] =
{
    {sText_Shirt0, {RGB(14, 25, 11), RGB(6, 17, 13), RGB(28, 18, 20)}},
    {sText_Shirt1, {RGB(30, 14, 8), RGB(23, 7, 5), RGB(31, 25, 9)}},
    {sText_Shirt2, {RGB(10, 14, 25), RGB(7, 10, 18), RGB(17, 27, 25)}},
    {sText_Shirt3, {RGB(13, 12, 14), RGB(9, 8, 9), RGB(26, 5, 8)}},
    {sText_Shirt4, {RGB(29, 29, 30), RGB(22, 22, 25), RGB(20, 20, 22)}},
    {sText_Shirt5, {RGB(27, 28, 30), RGB(20, 21, 26), RGB(7, 20, 29)}},
    {sText_Shirt6, {RGB(27, 26, 16), RGB(20, 19, 10), RGB(28, 19, 13)}},
    {sText_Shirt7, {RGB(30, 24, 13), RGB(23, 14, 6), RGB(31, 29, 21)}},
    {sText_Shirt8, {RGB(9, 18, 27), RGB(4, 12, 23), RGB(30, 25, 7)}},
    {sText_Shirt9, {RGB(10, 16, 27), RGB(5, 7, 16), RGB(25, 27, 31)}},
};

// Palette slots of the trainer card picture: 15 black, 14 white, 2 detail
static const u8 sShirtFaces[NUM_SHIRTS][FACE_HEIGHT][FACE_WIDTH] =
{
    {
        {0, 15, 0, 0, 0, 0, 15, 0},
        {0, 15, 14, 0, 0, 14, 15, 0},
        {0, 15, 15, 0, 0, 15, 15, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 15, 15, 15, 15, 0, 0},
        {0, 14, 0, 0, 0, 0, 14, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
    },
    {
        {15, 0, 0, 0, 0, 0, 0, 15},
        {15, 15, 0, 0, 0, 0, 15, 15},
        {0, 14, 15, 0, 0, 15, 14, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 14, 0, 0, 0, 0, 14, 0},
        {0, 14, 14, 14, 14, 14, 14, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
    },
    {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {15, 15, 0, 0, 0, 0, 15, 15},
        {0, 15, 15, 0, 0, 15, 15, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 15, 15, 15, 15, 15, 15, 0},
        {0, 0, 15, 0, 0, 15, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
    },
    {
        {0, 2, 0, 0, 0, 0, 2, 0},
        {0, 15, 2, 0, 0, 2, 15, 0},
        {0, 15, 15, 0, 0, 15, 15, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 15, 15, 15, 15, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
    },
    {
        {14, 0, 15, 15, 15, 15, 0, 14},
        {0, 14, 15, 0, 0, 15, 14, 0},
        {0, 15, 15, 0, 0, 15, 15, 0},
        {0, 0, 0, 14, 14, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
    },
    {
        {0, 0, 14, 14, 14, 14, 0, 0},
        {0, 14, 2, 2, 2, 2, 14, 0},
        {14, 2, 2, 15, 15, 2, 2, 14},
        {14, 2, 2, 15, 15, 2, 2, 14},
        {0, 14, 2, 2, 2, 2, 14, 0},
        {0, 0, 14, 14, 14, 14, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
    },
    {
        {0, 2, 2, 2, 2, 2, 2, 0},
        {0, 2, 14, 2, 2, 14, 2, 0},
        {0, 2, 14, 2, 2, 14, 2, 0},
        {0, 2, 2, 2, 2, 2, 2, 0},
        {0, 0, 0, 2, 2, 0, 0, 0},
        {0, 0, 15, 0, 0, 15, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
    },
    {
        {15, 0, 0, 0, 0, 0, 0, 15},
        {15, 15, 0, 0, 0, 0, 15, 15},
        {0, 15, 0, 0, 0, 0, 15, 0},
        {0, 15, 14, 0, 0, 14, 15, 0},
        {0, 15, 15, 0, 0, 15, 15, 0},
        {0, 0, 0, 15, 15, 0, 0, 0},
        {0, 0, 15, 0, 0, 15, 0, 0},
    },
    {
        {2, 2, 0, 0, 0, 0, 2, 2},
        {2, 14, 15, 0, 0, 15, 14, 2},
        {2, 15, 15, 0, 0, 15, 15, 2},
        {2, 2, 0, 0, 0, 0, 2, 2},
        {0, 0, 0, 14, 14, 0, 0, 0},
        {0, 0, 14, 0, 0, 14, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
    },
    {
        {15, 0, 0, 0, 0, 0, 0, 15},
        {15, 15, 14, 14, 14, 14, 15, 15},
        {0, 14, 2, 2, 2, 2, 14, 0},
        {0, 14, 2, 15, 15, 2, 14, 0},
        {0, 14, 2, 2, 2, 2, 14, 0},
        {0, 0, 14, 14, 14, 14, 0, 0},
        {0, 15, 0, 15, 15, 0, 15, 0},
    },
};

static const u8 sFrontPicPlain_Red[] = INCBIN_U8("graphics/cogilys_outfits/red_front_plain.bin");
static const u8 sFrontPicShirt_Red[] = INCBIN_U8("graphics/cogilys_outfits/red_front_shirt.bin");
static const u8 sFrontPicPlain_Leaf[] = INCBIN_U8("graphics/cogilys_outfits/green_front_plain.bin");
static const u8 sFrontPicShirt_Leaf[] = INCBIN_U8("graphics/cogilys_outfits/green_front_shirt.bin");
static const u8 sBackPic_Red[] = INCBIN_U8("graphics/cogilys_outfits/red_back.bin");
static const u8 sBackPic_Leaf[] = INCBIN_U8("graphics/cogilys_outfits/green_back.bin");

#define BACK_FRAME(pic, n) {(pic) + (n) * TRAINER_PIC_SIZE, TRAINER_PIC_SIZE}

static const struct SpriteFrameImage sBackPicTable_Red[] =
{
    BACK_FRAME(sBackPic_Red, 0), BACK_FRAME(sBackPic_Red, 1), BACK_FRAME(sBackPic_Red, 2), BACK_FRAME(sBackPic_Red, 3), BACK_FRAME(sBackPic_Red, 4),
};

static const struct SpriteFrameImage sBackPicTable_Leaf[] =
{
    BACK_FRAME(sBackPic_Leaf, 0), BACK_FRAME(sBackPic_Leaf, 1), BACK_FRAME(sBackPic_Leaf, 2), BACK_FRAME(sBackPic_Leaf, 3), BACK_FRAME(sBackPic_Leaf, 4),
};

static EWRAM_DATA u16 sPaletteBuffer[16] = {0};

static u8 GetHat(void)
{
    u8 hat = VarGet(VAR_OUTFIT) & 0xFF;

    return hat <= NUM_HATS ? hat : 0;
}

static u8 GetShirt(void)
{
    u8 shirt = VarGet(VAR_OUTFIT) >> 8;

    return shirt <= NUM_SHIRTS ? shirt : 0;
}

bool8 Outfit_HasShirt(void)
{
    return GetShirt() != 0;
}

// The usual clothes are drawn with the original graphics. The outfit also stays off while
// linked, because the other player's character would get it too.
bool8 Outfit_IsWorn(void)
{
    if (gReceivedRemoteLinkPlayers || VarGet(VAR_CABLE_CLUB_STATE) != 0)
        return FALSE;
    return GetHat() != 0 || GetShirt() != 0;
}

static void SetPair(u16 *palette, u8 light, u8 dark, const u16 *colors)
{
    palette[light] = colors[0];
    palette[dark] = colors[1];
}

static u16 Lighten(u16 color)
{
    u32 r = GET_R(color), g = GET_G(color), b = GET_B(color);

    return RGB(r + (31 - r) / 2, g + (31 - g) / 2, b + (31 - b) * 2 / 3);
}

// Returns the palette of the walking player, with the clothes on
const u16 *Outfit_GetFieldPalette(const u16 *original, bool8 isGirl, bool8 isReflection)
{
    u32 i;
    u16 *palette = sPaletteBuffer;
    u8 hat = GetHat();
    u8 shirt = GetShirt();

    CpuCopy16(original, palette, sizeof(sPaletteBuffer));
    if (isGirl)
    {
        SetPair(palette, 8, 14, hat ? sHats[hat - 1].colors : &original[9]);
        if (shirt)
            palette[5] = sShirts[shirt - 1].colors[0];
        if (isReflection)
        {
            palette[8] = hat ? Lighten(palette[8]) : palette[8];
            palette[14] = hat ? Lighten(palette[14]) : palette[14];
            palette[5] = shirt ? Lighten(palette[5]) : palette[5];
        }
    }
    else
    {
        SetPair(palette, 1, 5, shirt ? sShirts[shirt - 1].colors : &original[11]);
        if (hat)
            SetPair(palette, 11, 12, sHats[hat - 1].colors);
        if (isReflection)
        {
            for (i = 0; i < 2; i++)
            {
                if (hat)
                    palette[11 + i] = Lighten(palette[11 + i]);
                if (shirt)
                    palette[1 + i * 4] = Lighten(palette[1 + i * 4]);
            }
        }
    }
    return palette;
}

static void LoadColor(u16 color, u16 offset)
{
    LoadPalette(&color, offset, sizeof(color));
}

static bool8 IsPlayerFrontPic(u16 trainerPic)
{
    return trainerPic == (gSaveBlock2Ptr->playerGender == MALE ? TRAINER_PIC_RED : TRAINER_PIC_LEAF) && Outfit_IsWorn();
}

// Trainer card and Hall of Fame. Returns FALSE when the original picture should be used.
bool8 Outfit_LoadFrontPic(u16 trainerPic, u8 *dest)
{
    u32 x, y;
    u32 left, top;
    u8 shirt = GetShirt();
    const u8 *pic;
    const u8 (*face)[FACE_WIDTH];

    if (!IsPlayerFrontPic(trainerPic))
        return FALSE;
    if (trainerPic == TRAINER_PIC_RED)
        pic = shirt ? sFrontPicShirt_Red : sFrontPicPlain_Red, left = 29, top = 29;
    else
        pic = shirt ? sFrontPicShirt_Leaf : sFrontPicPlain_Leaf, left = 29, top = 26;
    CpuCopy16(pic, dest, TRAINER_PIC_SIZE);
    if (!shirt)
        return TRUE;

    face = sShirtFaces[shirt - 1];
    for (y = 0; y < FACE_HEIGHT; y++)
    {
        for (x = 0; x < FACE_WIDTH; x++)
        {
            u32 px = left + x, py = top + y;
            u8 *pixels = &dest[(py / 8 * 8 + px / 8) * TILE_SIZE_4BPP + py % 8 * 4 + px % 8 / 2];
            u32 shift = (px % 2) * 4;

            // Print only on the cloth
            if (face[y][x] != 0 && (((*pixels >> shift) & 0xF) == 5 || ((*pixels >> shift) & 0xF) == 10))
                *pixels = (*pixels & ~(0xF << shift)) | (face[y][x] << shift);
        }
    }
    return TRUE;
}

void Outfit_PatchFrontPalette(u16 trainerPic, u16 offset)
{
    const u16 *hat, *shirt;
    static const u16 sUsualRed[] = {RGB(31, 12, 11), RGB(24, 8, 8), RGB(28, 23, 19)};
    static const u16 sUsualWhite[] = {RGB(31, 31, 31), RGB(26, 26, 27)};
    static const u16 sUsualBlue[] = {RGB(15, 23, 27), RGB(10, 17, 22), RGB(28, 23, 19)};

    if (!IsPlayerFrontPic(trainerPic))
        return;
    if (trainerPic == TRAINER_PIC_RED)
    {
        hat = GetHat() ? sHats[GetHat() - 1].colors : sUsualRed;
        shirt = GetShirt() ? sShirts[GetShirt() - 1].colors : sUsualRed;
        LoadColor(hat[0], offset + 12);
        LoadColor(hat[1], offset + 13);
    }
    else
    {
        hat = GetHat() ? sHats[GetHat() - 1].colors : sUsualWhite;
        shirt = GetShirt() ? sShirts[GetShirt() - 1].colors : sUsualBlue;
        LoadColor(hat[0], offset + 11);
        LoadColor(hat[1], offset + 7);
    }
    LoadColor(shirt[0], offset + 5);
    LoadColor(shirt[1], offset + 10);
    LoadColor(shirt[2], offset + 2);
}

// Battle intro
const struct SpriteFrameImage *Outfit_GetBackPicTable(u16 backPic)
{
    if (backPic != gSaveBlock2Ptr->playerGender || !Outfit_IsWorn())
        return NULL;
    return backPic == TRAINER_BACK_PIC_RED ? sBackPicTable_Red : sBackPicTable_Leaf;
}

void Outfit_PatchBackPalette(u16 backPic, u16 offset)
{
    static const u16 sUsualWhite[] = {RGB(29, 29, 31), RGB(24, 24, 27)};
    const u16 *hat;

    if (Outfit_GetBackPicTable(backPic) == NULL)
        return;
    if (backPic == TRAINER_BACK_PIC_RED)
    {
        if (GetHat())
        {
            LoadColor(sHats[GetHat() - 1].colors[0], offset + 11);
            LoadColor(sHats[GetHat() - 1].colors[1], offset + 12);
        }
        if (GetShirt())
        {
            LoadColor(sShirts[GetShirt() - 1].colors[0], offset + 5);
            LoadColor(sShirts[GetShirt() - 1].colors[1], offset + 6);
        }
    }
    else
    {
        hat = GetHat() ? sHats[GetHat() - 1].colors : sUsualWhite;
        LoadColor(hat[0], offset + 5);
        LoadColor(hat[1], offset + 14);
        if (GetShirt())
        {
            LoadColor(sShirts[GetShirt() - 1].colors[0], offset + 7);
            LoadColor(sShirts[GetShirt() - 1].colors[1], offset + 6);
        }
    }
}

//--------------------------------------------------
// Script specials
//--------------------------------------------------

// VAR_0x8004: 0 hat, 1 shirt. VAR_0x8005: which one, starting at 1.
static u16 GetOwnedBit(void)
{
    return 1 << (gSpecialVar_0x8004 ? NUM_HATS + gSpecialVar_0x8005 - 1 : gSpecialVar_0x8005 - 1);
}

// Buffers the name, and tells in VAR_RESULT if the player already has it
void Outfit_CheckOwned(void)
{
    StringCopy(gStringVar1, gSpecialVar_0x8004 ? sShirts[gSpecialVar_0x8005 - 1].name : sHats[gSpecialVar_0x8005 - 1].name);
    gSpecialVar_Result = (VarGet(VAR_OUTFIT_OWNED) & GetOwnedBit()) != 0;
}

void Outfit_Buy(void)
{
    VarSet(VAR_OUTFIT_OWNED, VarGet(VAR_OUTFIT_OWNED) | GetOwnedBit());
}

// VAR_0x8005 = 0 goes back to the usual one
void Outfit_Wear(void)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];

    if (gSpecialVar_0x8004)
        VarSet(VAR_OUTFIT, GetHat() | (gSpecialVar_0x8005 << 8));
    else
        VarSet(VAR_OUTFIT, (GetShirt() << 8) | gSpecialVar_0x8005);
    ObjectEventSetGraphicsId(player, player->graphicsId);
    ObjectEventTurn(player, DIR_SOUTH);
}
