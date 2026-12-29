#include "global.h"
#include "gflib.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "battle_transition.h"
#include "cogilys.h"
#include "event_data.h"
#include "item.h"
#include "link_rfu.h"
#include "load_save.h"
#include "naming_screen.h"
#include "overworld.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "task.h"
#include "data.h"
#include "constants/battle.h"
#include "constants/event_objects.h"
#include "constants/items.h"
#include "constants/pokemon.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/trainers.h"

#define HALF_SIZE 3
#define CODE_LENGTH 10

// Battle modes, shared with the scripts.
enum
{
    MODE_SINGLE,
    MODE_DOUBLE,
    MODE_PARTNER,
};

// Results of Cogilys_CheckEntry
enum
{
    ENTRY_OK,
    ENTRY_NEEDS_TWO_MONS,
    ENTRY_NO_ROOM,
};

struct TourneyTrainer
{
    u16 trainerId;
    u8 gfxId;
};

struct CogilysState
{
    bool8 active;      // A battle set up by this file is running
    u8 mode;
    u8 round;          // 1-6 in the tournament, 0 in code battles
    bool8 story;       // The hooded trainer of Monte Bilpopo
    bool8 friendFoe;   // The opponent is the team stored in the code
    u8 partnerStart;   // First slot of the partner's Pokémon, 0 without a partner
    u8 opponentA;
    u8 opponentB;
    u8 partner;
    u32 used;          // Trainers already met in this tournament
    u16 friendSpecies[HALF_SIZE];
    u8 friendLevel[HALF_SIZE];
};

static EWRAM_DATA struct CogilysState sCogilys = {0};
static EWRAM_DATA u8 sCode[CODE_LENGTH + 1] = {0};
static EWRAM_DATA u32 sRoomCode = 0; // 0 when not in a room

static const struct TourneyTrainer sTrainers[] =
{
    {TRAINER_LEADER_BROCK,          OBJ_EVENT_GFX_BROCK},
    {TRAINER_LEADER_MISTY,          OBJ_EVENT_GFX_MISTY},
    {TRAINER_LEADER_LT_SURGE,       OBJ_EVENT_GFX_LT_SURGE},
    {TRAINER_LEADER_ERIKA,          OBJ_EVENT_GFX_ERIKA},
    {TRAINER_LEADER_KOGA,           OBJ_EVENT_GFX_KOGA},
    {TRAINER_LEADER_SABRINA,        OBJ_EVENT_GFX_SABRINA},
    {TRAINER_LEADER_BLAINE,         OBJ_EVENT_GFX_BLAINE},
#define NUM_LEADERS 7
    {TRAINER_YOUNGSTER_BEN,         OBJ_EVENT_GFX_YOUNGSTER},
    {TRAINER_BUG_CATCHER_RICK,      OBJ_EVENT_GFX_BUG_CATCHER},
    {TRAINER_LASS_JANICE,           OBJ_EVENT_GFX_LASS},
    {TRAINER_SAILOR_EDMOND,         OBJ_EVENT_GFX_SAILOR},
    {TRAINER_CAMPER_LIAM,           OBJ_EVENT_GFX_CAMPER},
    {TRAINER_PICNICKER_DIANA,       OBJ_EVENT_GFX_PICNICKER},
    {TRAINER_POKEMANIAC_MARK,       OBJ_EVENT_GFX_POKE_MANIAC},
    {TRAINER_HIKER_MARCOS,          OBJ_EVENT_GFX_HIKER},
    {TRAINER_BIKER_JARED,           OBJ_EVENT_GFX_BIKER},
    {TRAINER_FISHERMAN_DALE,        OBJ_EVENT_GFX_FISHER},
    {TRAINER_BEAUTY_BRIDGET,        OBJ_EVENT_GFX_BEAUTY},
    {TRAINER_ROCKER_LUCA,           OBJ_EVENT_GFX_ROCKER},
    {TRAINER_BLACK_BELT_KOICHI,     OBJ_EVENT_GFX_BLACK_BELT},
    {TRAINER_SCIENTIST_TED,         OBJ_EVENT_GFX_SCIENTIST},
    {TRAINER_COOLTRAINER_SAMUEL,    OBJ_EVENT_GFX_COOLTRAINER_M},
    {TRAINER_COOLTRAINER_MARY,      OBJ_EVENT_GFX_COOLTRAINER_F},
    {TRAINER_GENTLEMAN_THOMAS,      OBJ_EVENT_GFX_GENTLEMAN},
    {TRAINER_CHANNELER_HOPE,        OBJ_EVENT_GFX_CHANNELER},
    {TRAINER_CRUSH_GIRL_SHARON,     OBJ_EVENT_GFX_CRUSH_GIRL},
    // Guests: they come up more often than their number and bring teams of their own
#define FIRST_GUEST (NUM_LEADERS + 19)
    {TRAINER_KIA,                   OBJ_EVENT_GFX_KIA},
    {TRAINER_GEORGE,                OBJ_EVENT_GFX_GEORGE},
    {TRAINER_GALAXY,                OBJ_EVENT_GFX_GALAXY},
    {TRAINER_IVETE,                 OBJ_EVENT_GFX_IVETE},
};

#define NUM_GUESTS 4
#define MAX_GUEST_TYPES 4

struct Guest
{
    u8 firstRound;                 // Doesn't show up before this round
    u8 numTypes;                   // 0: always the team in trainer_parties.h
    u8 types[MAX_GUEST_TYPES];     // Otherwise a random Pokémon of each type
    const u8 *lose1;
    const u8 *lose2;
    const u8 *win1;
    const u8 *win2;
};

static const u8 sText_KiaLose1[] = _("KIAN: A paz... ela existe mesmo?\p");
static const u8 sText_KiaLose2[] = _("Preciso voltar para a minha série.");
static const u8 sText_KiaWin1[] = _("KIAN: Viu só? Eu trouxe a paz!\p");
static const u8 sText_KiaWin2[] = _("Agora silêncio, vai começar o\nepisódio novo!");
static const u8 sText_GeorgeLose1[] = _("GEORGE: Uau! Que força a sua!\p");
static const u8 sText_GeorgeLose2[] = _("Vou treinar o dobro. Valeu pela\nluta, parceiro!");
static const u8 sText_GeorgeWin1[] = _("GEORGE: Boa luta! Você tem garra!\p");
static const u8 sText_GeorgeWin2[] = _("Continue treinando e volte!");
static const u8 sText_GalaxyLose1[] = _("GALAXY: Você brilhou como uma\nsupernova!\p");
static const u8 sText_GalaxyLose2[] = _("Adorei! Até a próxima órbita!");
static const u8 sText_GalaxyWin1[] = _("GALAXY: As estrelas estavam do meu\nlado hoje!\p");
static const u8 sText_GalaxyWin2[] = _("Não fica triste, tá?");
static const u8 sText_IveteLose1[] = _("IVETE: Hah! Nada mal, criança.\p");
static const u8 sText_IveteLose2[] = _("Vou precisar de um estoque maior.");
static const u8 sText_IveteWin1[] = _("IVETE: Eu avisei. Eu vim preparada.\p");
static const u8 sText_IveteWin2[] = _("Volta quando estiver também.");

static const struct Guest sGuests[NUM_GUESTS] =
{
    {2, 0, {}, sText_KiaLose1, sText_KiaLose2, sText_KiaWin1, sText_KiaWin2},
    {1, 3, {TYPE_NORMAL, TYPE_FIGHTING, TYPE_BUG}, sText_GeorgeLose1, sText_GeorgeLose2, sText_GeorgeWin1, sText_GeorgeWin2},
    {2, 4, {TYPE_WATER, TYPE_DARK, TYPE_GHOST, TYPE_PSYCHIC}, sText_GalaxyLose1, sText_GalaxyLose2, sText_GalaxyWin1, sText_GalaxyWin2},
    {4, 0, {}, sText_IveteLose1, sText_IveteLose2, sText_IveteWin1, sText_IveteWin2}, // Five Pokémon, so not in the first rounds
};

static const u16 sLegendaries[] =
{
    SPECIES_ARTICUNO, SPECIES_ZAPDOS, SPECIES_MOLTRES, SPECIES_MEWTWO, SPECIES_MEW,
    SPECIES_RAIKOU, SPECIES_ENTEI, SPECIES_SUICUNE, SPECIES_LUGIA, SPECIES_HO_OH, SPECIES_CELEBI,
    SPECIES_REGIROCK, SPECIES_REGICE, SPECIES_REGISTEEL, SPECIES_KYOGRE, SPECIES_GROUDON,
    SPECIES_RAYQUAZA, SPECIES_LATIAS, SPECIES_LATIOS, SPECIES_JIRACHI, SPECIES_DEOXYS,
};

static const u8 sText_And[] = _(" e ");
static const u8 sText_Friend[] = _("AMIGO");
static const u8 sText_Lose1[] = _("Que batalha! Você mereceu vencer.\p");
static const u8 sText_Lose2[] = _("Até a próxima!");
static const u8 sText_Win1[] = _("Ganhei! Treine mais e volte!\p");
static const u8 sText_Win2[] = _("Foi uma boa luta!");

//--------------------------------------------------
// Party building
//--------------------------------------------------

static bool8 IsLegendary(u16 species)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sLegendaries); i++)
    {
        if (sLegendaries[i] == species)
            return TRUE;
    }
    return FALSE;
}

static bool8 IsRealSpecies(u16 species)
{
    return species != SPECIES_NONE
        && species <= SPECIES_CHIMECHO
        && !(species >= SPECIES_OLD_UNOWN_B && species <= SPECIES_OLD_UNOWN_Z);
}

static u16 GetBaseStatTotal(u16 species)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[species];

    return info->baseHP + info->baseAttack + info->baseDefense + info->baseSpeed + info->baseSpAttack + info->baseSpDefense;
}

static u16 GetRandomSpecies(void)
{
    u16 species;

    do
    {
        species = Random() % SPECIES_CHIMECHO + 1;
    } while (!IsRealSpecies(species) || IsLegendary(species));
    return species;
}

// Keeps level 20 teams free of final forms and level 60 teams free of weaklings.
static u16 GetRandomSpeciesForLevel(u8 level)
{
    u16 species, total;
    u16 min = 200, max = 600;

    if (level < 20)
        max = 390;
    else if (level < 30)
        min = 260, max = 450;
    else if (level < 45)
        min = 330, max = 530;
    else
        min = 400;

    do
    {
        species = GetRandomSpecies();
        total = GetBaseStatTotal(species);
    } while (total < min || total > max);
    return species;
}

static u8 ClampLevel(s32 level)
{
    if (level < 5)
        return 5;
    if (level > MAX_LEVEL)
        return MAX_LEVEL;
    return level;
}

static bool8 IsUsableMon(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_SPECIES_OR_EGG) != SPECIES_NONE
        && GetMonData(mon, MON_DATA_SPECIES_OR_EGG) != SPECIES_EGG;
}

static u8 CountUsableMons(void)
{
    u32 i;
    u8 count = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (IsUsableMon(&gPlayerParty[i]))
            count++;
    }
    return count;
}

static u8 GetHighestLevel(void)
{
    u32 i;
    u8 best = 5;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (IsUsableMon(&gPlayerParty[i]) && GetMonData(&gPlayerParty[i], MON_DATA_LEVEL) > best)
            best = GetMonData(&gPlayerParty[i], MON_DATA_LEVEL);
    }
    return best;
}

static u16 GetTrainerPartySpecies(u16 trainerId, u8 slot)
{
    const struct Trainer *trainer = &gTrainers[trainerId];

    switch (trainer->partyFlags)
    {
    case F_TRAINER_PARTY_CUSTOM_MOVESET:
        return trainer->party.NoItemCustomMoves[slot].species;
    case F_TRAINER_PARTY_HELD_ITEM:
        return trainer->party.ItemDefaultMoves[slot].species;
    case F_TRAINER_PARTY_CUSTOM_MOVESET | F_TRAINER_PARTY_HELD_ITEM:
        return trainer->party.ItemCustomMoves[slot].species;
    default:
        return trainer->party.NoItemDefaultMoves[slot].species;
    }
}

static const struct Guest *GetGuest(u8 trainer)
{
    return trainer >= FIRST_GUEST ? &sGuests[trainer - FIRST_GUEST] : NULL;
}

// Guests always bring the whole team, whatever the round.
static u8 GetGuestTeamSize(u8 trainer)
{
    const struct Guest *guest = GetGuest(trainer);

    if (guest == NULL)
        return 0;
    return guest->numTypes != 0 ? guest->numTypes : gTrainers[sTrainers[trainer].trainerId].partySize;
}

static bool8 IsSpeciesOfType(u16 species, u8 type)
{
    return gSpeciesInfo[species].types[0] == type || gSpeciesInfo[species].types[1] == type;
}

static u16 GetGuestSpecies(u8 trainer, u8 slot, u8 level)
{
    u32 tries;
    u16 species;
    u8 type;
    const struct Guest *guest = GetGuest(trainer);

    slot %= GetGuestTeamSize(trainer);
    if (guest->numTypes == 0)
        return GetTrainerPartySpecies(sTrainers[trainer].trainerId, slot);

    type = guest->types[slot];
    for (tries = 0; tries < 1500; tries++)
    {
        species = GetRandomSpeciesForLevel(level);
        if (IsSpeciesOfType(species, type))
            return species;
    }
    do
    {
        species = GetRandomSpecies();
    } while (!IsSpeciesOfType(species, type));
    return species;
}

// Leaders bring their own Pokémon, guests the types they like and everybody else a random team.
static void CreateTourneyMon(struct Pokemon *mon, u8 trainer, u8 slot, u8 level, u8 otIdType)
{
    u16 species;
    u16 trainerId = sTrainers[trainer].trainerId;

    if (GetGuest(trainer) != NULL)
        species = GetGuestSpecies(trainer, slot, level);
    else if (trainer < NUM_LEADERS && slot < gTrainers[trainerId].partySize)
        species = GetTrainerPartySpecies(trainerId, gTrainers[trainerId].partySize - 1 - slot);
    else
        species = GetRandomSpeciesForLevel(level);
    CreateMon(mon, species, level, 15, FALSE, 0, otIdType, 0);
}

static void CreateFriendMon(struct Pokemon *mon, u8 slot, u8 otIdType)
{
    CreateMon(mon, sCogilys.friendSpecies[slot], sCogilys.friendLevel[slot], 31, FALSE, 0, otIdType, 0);
}

static u8 CountFriendMons(void)
{
    u8 count = 0;

    while (count < HALF_SIZE && sCogilys.friendSpecies[count] != SPECIES_NONE)
        count++;
    return count;
}

// Leaves only the first three Pokémon that can battle. The whole team comes back after the battle.
static u8 KeepFirstHalfOfParty(void)
{
    u32 i;
    u8 count = 0;

    for (i = 0; i < PARTY_SIZE && count < HALF_SIZE; i++)
    {
        if (IsUsableMon(&gPlayerParty[i]))
        {
            if (i != count)
                gPlayerParty[count] = gPlayerParty[i];
            count++;
        }
    }
    for (i = count; i < PARTY_SIZE; i++)
        ZeroMonData(&gPlayerParty[i]);
    CalculatePlayerPartyCount();
    return count;
}

//--------------------------------------------------
// Monte Bilpopo: the player and the rival against the hooded trainer
//--------------------------------------------------

#define NUM_STARTERS 3

extern const struct Evolution gEvolutionTable[NUM_SPECIES][EVOS_PER_MON];

static const u16 sStarters[NUM_STARTERS] = {SPECIES_BULBASAUR, SPECIES_SQUIRTLE, SPECIES_CHARMANDER}; // By VAR_STARTER_MON

// First forms. EvolveForLevel gives the form that suits the level.
static const u16 sFirstRoutesMons[] =
{
    SPECIES_PIDGEY, SPECIES_RATTATA, SPECIES_SPEAROW, SPECIES_CATERPIE, SPECIES_WEEDLE,
};

static const u16 sFightingMons[] =
{
    SPECIES_MANKEY, SPECIES_MACHOP, SPECIES_HITMONLEE, SPECIES_HITMONCHAN, SPECIES_HITMONTOP, SPECIES_MAKUHITA,
    SPECIES_MEDITITE, SPECIES_HERACROSS,
};

static const u16 sSafariMons[] =
{
    SPECIES_EXEGGCUTE, SPECIES_RHYHORN, SPECIES_VENONAT, SPECIES_PARAS, SPECIES_DODUO, SPECIES_NIDORAN_M, SPECIES_NIDORAN_F,
    SPECIES_SCYTHER, SPECIES_KANGASKHAN, SPECIES_TAUROS, SPECIES_CHANSEY, SPECIES_PSYDUCK, SPECIES_SLOWPOKE,
};

static const u16 sStrongMons[] =
{
    SPECIES_DRATINI, SPECIES_LARVITAR, SPECIES_BAGON, SPECIES_BELDUM, SPECIES_GASTLY, SPECIES_ABRA, SPECIES_MAGIKARP,
    SPECIES_ARON, SPECIES_RALTS,
};

static const u16 sStrongMonsLate[] = // Joins the list above from level 30 on
{
    SPECIES_SNORLAX, SPECIES_LAPRAS, SPECIES_AERODACTYL,
};

static const u16 sRivalMons[] =
{
    SPECIES_PIDGEY, SPECIES_ABRA, SPECIES_GROWLITHE, SPECIES_RHYHORN,
};

static const u16 sPotions[] =
{
    ITEM_POTION, ITEM_SUPER_POTION, ITEM_HYPER_POTION, ITEM_MAX_POTION, ITEM_FULL_RESTORE,
};

static EWRAM_DATA u8 sPartnerText[48] = {0};

static const u8 sText_PartnerIntro[] = _(" sent out {B_PLAYER_MON2_NAME}!\nGo! {B_PLAYER_MON1_NAME}!");
static const u8 sText_PartnerSentOut[] = _(" sent\nout {B_BUFF1}!");
static const u8 sText_HoodName[] = _("???");
static const u8 sText_HoodLose[] = _("Hahaha! Agora sim!\nVocês lutaram como um time!");
static const u8 sText_HoodWin[] = _("Vocês só pensam em si mesmos.\nAinda falta muito...");

// maxStage: how many times it may evolve
static u16 EvolveForLevel(u16 species, u8 level, u8 maxStage)
{
    u32 i;
    u8 stage;

    for (stage = 0; stage < maxStage; stage++)
    {
        u16 target = SPECIES_NONE;

        for (i = 0; i < EVOS_PER_MON; i++)
        {
            u16 method = gEvolutionTable[species][i].method;
            u16 needed = MAX_LEVEL + 1;

            if (method == EVO_LEVEL || method == EVO_LEVEL_ATK_GT_DEF || method == EVO_LEVEL_ATK_EQ_DEF || method == EVO_LEVEL_ATK_LT_DEF
             || method == EVO_LEVEL_MALE || method == EVO_LEVEL_FEMALE)
                needed = gEvolutionTable[species][i].param;
            else if (method == EVO_FRIENDSHIP)
                needed = 35;
            else if (method == EVO_TRADE || method == EVO_TRADE_ITEM)
                needed = 40;

            if (level >= needed)
            {
                target = gEvolutionTable[species][i].targetSpecies;
                break;
            }
        }
        if (target == SPECIES_NONE)
            break;
        species = target;
    }
    return species;
}

// The stage (0-2) of the player's starter if it is in the party, otherwise the usual one for the level.
static u16 GetStarterForStory(u8 starter, u8 level)
{
    u32 i, stage;
    u16 species = sStarters[VarGet(VAR_STARTER_MON) % NUM_STARTERS];

    for (stage = 0; stage < 3; stage++)
    {
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG) == species + stage)
                return sStarters[starter] + stage; // The three forms are in a row
        }
    }
    return EvolveForLevel(sStarters[starter], level, 2);
}

static bool8 IsInList(const u16 *list, u8 count, u16 species)
{
    u32 i;

    for (i = 0; i < count; i++)
    {
        if (list[i] == species)
            return TRUE;
    }
    return FALSE;
}

static u16 GetRandomStoneEvolution(void)
{
    u32 i;
    u16 found = SPECIES_NONE;
    u16 count = 0;
    u16 species;

    for (species = SPECIES_BULBASAUR; species <= SPECIES_CHIMECHO; species++)
    {
        for (i = 0; i < EVOS_PER_MON; i++)
        {
            if (gEvolutionTable[species][i].method == EVO_ITEM)
            {
                count++;
                if (Random() % count == 0)
                    found = gEvolutionTable[species][i].targetSpecies;
            }
        }
    }
    return found;
}

static u16 GetHoodSpecies(u8 slot, u8 level)
{
    u8 id;

    switch (slot)
    {
    case 0: // The starter nobody chose. The rival has the one after next.
        return GetStarterForStory((VarGet(VAR_STARTER_MON) + 1) % NUM_STARTERS, level);
    case 1:
        return EvolveForLevel(sFirstRoutesMons[Random() % ARRAY_COUNT(sFirstRoutesMons)], level, 2);
    case 2:
        return EvolveForLevel(sFightingMons[Random() % ARRAY_COUNT(sFightingMons)], level, 2);
    case 3:
        return GetRandomStoneEvolution();
    case 4:
        return EvolveForLevel(sSafariMons[Random() % ARRAY_COUNT(sSafariMons)], level, 2);
    default:
        id = Random() % (ARRAY_COUNT(sStrongMons) + (level >= 30 ? ARRAY_COUNT(sStrongMonsLate) : 0));
        if (id >= ARRAY_COUNT(sStrongMons))
            return sStrongMonsLate[id - ARRAY_COUNT(sStrongMons)];
        return EvolveForLevel(sStrongMons[id], level, 2);
    }
}

static void BuildStoryParties(void)
{
    u32 i;
    u8 level, count;
    u16 total = 0;
    u16 species[PARTY_SIZE];
    u16 rivalStarter = GetStarterForStory((VarGet(VAR_STARTER_MON) + 2) % NUM_STARTERS, GetHighestLevel());

    // The leftover starter copies the stage of the player's, so look before the party is cut in half
    for (i = 0; i < PARTY_SIZE; i++)
        species[i] = SPECIES_NONE;
    species[0] = GetHoodSpecies(0, GetHighestLevel());

    ZeroEnemyPartyMons();
    count = KeepFirstHalfOfParty();
    for (i = 0; i < count; i++)
        total += GetMonData(&gPlayerParty[i], MON_DATA_LEVEL);
    level = ClampLevel((total / count + GetHighestLevel() + 1) / 2);

    for (i = 0; i < PARTY_SIZE; i++)
    {
        while (species[i] == SPECIES_NONE || IsLegendary(species[i]) || IsInList(species, i, species[i]))
            species[i] = GetHoodSpecies(i, level);
        CreateMon(&gEnemyParty[i], species[i], ClampLevel(level - 1 + Random() % 3), 15, FALSE, 0, OT_ID_RANDOM_NO_SHINY, 0);
    }

    // The rival completes a team of six
    sCogilys.partnerStart = count;
    for (i = 0; count + i < PARTY_SIZE; i++)
    {
        u16 rivalSpecies = (i == 0) ? rivalStarter : EvolveForLevel(sRivalMons[i - 1], level, 2);

        CreateMon(&gPlayerParty[count + i], rivalSpecies, level, 15, FALSE, 0, OT_ID_PLAYER_ID, 0);
    }
    CalculatePlayerPartyCount();
}

static void BuildParties(void)
{
    u32 i;
    u8 count, each;
    u8 level = GetHighestLevel();
    u8 usable = CountUsableMons();

    sCogilys.partnerStart = 0;
    ZeroEnemyPartyMons();

    if (sCogilys.story)
    {
        BuildStoryParties();
        return;
    }

    if (sCogilys.friendFoe)
    {
        KeepFirstHalfOfParty();
        count = CountFriendMons();
        for (i = 0; i < count; i++)
            CreateFriendMon(&gEnemyParty[i], i, OT_ID_RANDOM_NO_SHINY);
        return;
    }

    switch (sCogilys.mode)
    {
    case MODE_SINGLE:
        count = GetGuestTeamSize(sCogilys.opponentA);
        if (count == 0)
            count = min(usable, 1 + (sCogilys.round + 1) / 2);
        for (i = 0; i < count; i++)
            CreateTourneyMon(&gEnemyParty[i], sCogilys.opponentA, i, ClampLevel(level - 4 + sCogilys.round), OT_ID_RANDOM_NO_SHINY);
        break;
    case MODE_DOUBLE:
        count = GetGuestTeamSize(sCogilys.opponentA);
        if (count == 0)
            count = (sCogilys.round > 2 && usable >= 4) ? 4 : 2;
        for (i = 0; i < count; i++)
            CreateTourneyMon(&gEnemyParty[i], sCogilys.opponentA, i, ClampLevel(level - 4 + sCogilys.round), OT_ID_RANDOM_NO_SHINY);
        break;
    case MODE_PARTNER:
        // The partner fills the slots after the player's Pokémon.
        count = KeepFirstHalfOfParty();
        sCogilys.partnerStart = count;

        each = (sCogilys.round == 0) ? HALF_SIZE : min(count, 1 + sCogilys.round / 2);
        if (sCogilys.round == 0)
        {
            for (i = 0; i < CountFriendMons(); i++)
                CreateFriendMon(&gPlayerParty[count + i], i, OT_ID_PLAYER_ID);
        }
        else
        {
            for (i = 0; i < count; i++)
                CreateTourneyMon(&gPlayerParty[count + i], sCogilys.partner, i, ClampLevel(level - 1), OT_ID_PLAYER_ID);
        }
        CalculatePlayerPartyCount();

        // The two opponents alternate slots, so each one leads with a Pokémon.
        for (i = 0; i < each; i++)
        {
            u8 levelA = ClampLevel(level - 4 + sCogilys.round);
            u8 levelB = levelA;

            if (sCogilys.round == 0) // Code battle: a strong Gym Leader is always there
            {
                levelA = max(ClampLevel(level + 5), 50);
                levelB = level;
            }
            CreateTourneyMon(&gEnemyParty[i * 2], sCogilys.opponentA, i, levelA, OT_ID_RANDOM_NO_SHINY);
            CreateTourneyMon(&gEnemyParty[i * 2 + 1], sCogilys.opponentB, i, levelB, OT_ID_RANDOM_NO_SHINY);
        }
        break;
    }
}

//--------------------------------------------------
// Script specials: tournament
//--------------------------------------------------

static u8 PickTrainer(void)
{
    u32 i;
    u8 id;
    u8 start = Random() % NUM_GUESTS;

    // One draw in four is for a guest, if there is one left. The round is 0 when the partner is drawn.
    if (Random() % 4 == 0)
    {
        for (i = 0; i < NUM_GUESTS; i++)
        {
            id = FIRST_GUEST + (start + i) % NUM_GUESTS;
            if (!(sCogilys.used & (1u << id)) && (sCogilys.round == 0 || sCogilys.round >= GetGuest(id)->firstRound))
            {
                sCogilys.used |= 1u << id;
                return id;
            }
        }
    }

    do
    {
        id = Random() % FIRST_GUEST;
    } while (sCogilys.used & (1u << id));
    sCogilys.used |= 1u << id;
    return id;
}

void Cogilys_CountBadges(void)
{
    u32 i;

    gSpecialVar_Result = 0;
    for (i = 0; i < NUM_BADGES; i++)
    {
        if (FlagGet(FLAG_BADGE01_GET + i))
            gSpecialVar_Result++;
    }
}

// VAR_0x8004: battle mode, VAR_0x8005: TRUE when there is a prize to receive
void Cogilys_CheckEntry(void)
{
    if (gSpecialVar_0x8004 == MODE_DOUBLE && CountUsableMons() < 2)
        gSpecialVar_Result = ENTRY_NEEDS_TWO_MONS;
    else if (gSpecialVar_0x8005 && IsPlayerPartyAndPokemonStorageFull())
        gSpecialVar_Result = ENTRY_NO_ROOM;
    else
        gSpecialVar_Result = ENTRY_OK;
}

void Cogilys_BeginTournament(void)
{
    sCogilys.active = FALSE;
    sCogilys.story = FALSE;
    sCogilys.mode = gSpecialVar_0x8004;
    sCogilys.round = 0;
    sCogilys.friendFoe = FALSE;
    sCogilys.partnerStart = 0;
    sCogilys.used = 0;
    if (sCogilys.mode == MODE_PARTNER)
    {
        sCogilys.partner = PickTrainer();
        VarSet(VAR_OBJ_GFX_ID_2, sTrainers[sCogilys.partner].gfxId); // Already in the arena when the map loads
    }
    HealPlayerParty();
    SavePlayerParty();
}

// Buffers the opponents' names, the partner's name and the round, and sets their sprites.
void Cogilys_NextOpponent(void)
{
    sCogilys.round++;
    sCogilys.opponentA = PickTrainer();
    VarSet(VAR_OBJ_GFX_ID_0, sTrainers[sCogilys.opponentA].gfxId);
    if (sCogilys.mode == MODE_PARTNER)
    {
        sCogilys.opponentB = PickTrainer();
        VarSet(VAR_OBJ_GFX_ID_1, sTrainers[sCogilys.opponentB].gfxId);
        StringCopy(gStringVar2, gTrainers[sTrainers[sCogilys.partner].trainerId].trainerName);
    }
    Cogilys_CopyOpponentName(gStringVar1);
    ConvertIntToDecimalStringN(gStringVar3, sCogilys.round, STR_CONV_MODE_LEFT_ALIGN, 1);
    gSpecialVar_Result = sCogilys.round;
}

// VAR_RESULT: 0-3 = any of the usual lines, 4 and up = the line of a guest
void Cogilys_PickTaunt(void)
{
    if (GetGuest(sCogilys.opponentA) != NULL)
        gSpecialVar_Result = 4 + sCogilys.opponentA - FIRST_GUEST;
    else if (sCogilys.mode == MODE_PARTNER && GetGuest(sCogilys.opponentB) != NULL)
        gSpecialVar_Result = 4 + sCogilys.opponentB - FIRST_GUEST;
    else
        gSpecialVar_Result = Random() % 4;
}

static void CB2_EndCogilysBattle(void)
{
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

static void Task_DoCogilysBattle(u8 taskId)
{
    if (IsBattleTransitionDone() == TRUE)
    {
        gMain.savedCallback = CB2_EndCogilysBattle;
        CleanupOverworldWindowsAndTilemaps();
        SetMainCallback2(CB2_InitBattle);
        DestroyTask(taskId);
    }
}

void Cogilys_StartBattle(void)
{
    BuildParties();
    sCogilys.active = TRUE;
    // The Trainer Tower rules are what we need: no experience, no whiteout, enemy party built beforehand.
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_TRAINER_TOWER;
    if (sCogilys.mode != MODE_SINGLE)
        gBattleTypeFlags |= BATTLE_TYPE_DOUBLE;
    gTrainerBattleOpponent_A = (sCogilys.friendFoe || sCogilys.story) ? TRAINER_PLAYER_RED : sTrainers[sCogilys.opponentA].trainerId;
    CreateTask(Task_DoCogilysBattle, 1);
    PlayMapChosenOrBattleBGM(sCogilys.story ? MUS_VS_MEWTWO : 0);
    BattleTransition_StartOnField(BattleSetup_GetBattleTowerBattleTransition());
}

// Gives the player's own team back exactly as it was before the battle.
void Cogilys_FinishBattle(void)
{
    sCogilys.active = FALSE;
    sCogilys.partnerStart = 0;
    LoadPlayerParty();
    gSpecialVar_Result = (gBattleOutcome == B_OUTCOME_WON);
}

void Cogilys_GivePrize(void)
{
    struct Pokemon *mon = AllocZeroed(sizeof(*mon));
    u16 species = GetRandomSpecies();
    u16 low = Random();
    u32 personality = ((low ^ gSaveBlock2Ptr->playerTrainerId[0] ^ (gSaveBlock2Ptr->playerTrainerId[1] << 8)
                            ^ gSaveBlock2Ptr->playerTrainerId[2] ^ (gSaveBlock2Ptr->playerTrainerId[3] << 8)
                            ^ (Random() % SHINY_ODDS)) << 16) | low;

    CreateMon(mon, species, max(GetHighestLevel() / 2, 20), USE_RANDOM_IVS, TRUE, personality, OT_ID_PLAYER_ID, 0);
    StringCopy(gStringVar1, gSpeciesNames[species]);
    gSpecialVar_Result = GiveMonToPlayer(mon);
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_SEEN);
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_CAUGHT);
    Free(mon);
}

//--------------------------------------------------
// Script specials: code battles
//--------------------------------------------------

// A code is a 10-letter number in base 26. It holds the species and level of the first
// three Pokémon plus a check digit, scrambled so that similar teams give different codes.
#define CODE_MAX        141167095653376ULL // 26^10
#define CODE_SCRAMBLE   100003ULL          // Has no common factor with 26
#define CODE_OFFSET     60247241209ULL
#define CODE_CHECK      19
#define NUM_CODE_SPECIES (SPECIES_CHIMECHO + 1 - (SPECIES_OLD_UNOWN_Z - SPECIES_OLD_UNOWN_B + 1))
#define NUM_CODE_LEVELS 50

static u16 SpeciesToCode(u16 species)
{
    return species > SPECIES_OLD_UNOWN_Z ? species - (SPECIES_OLD_UNOWN_Z - SPECIES_OLD_UNOWN_B + 1) : species;
}

static u16 CodeToSpecies(u16 id)
{
    return id >= SPECIES_OLD_UNOWN_B ? id + (SPECIES_OLD_UNOWN_Z - SPECIES_OLD_UNOWN_B + 1) : id;
}

static u32 GetCodeCheck(const u16 *species, const u8 *levels)
{
    u32 i, sum = 7;

    for (i = 0; i < HALF_SIZE; i++)
        sum = sum * 31 + species[i] * 5 + levels[i];
    return sum % CODE_CHECK;
}

static u32 DivMod(u64 *value, u32 divisor)
{
    u32 remainder = *value % divisor;

    *value /= divisor;
    return remainder;
}

static u64 MulMod(u64 a, u64 b)
{
    u64 result = 0;

    while (b != 0)
    {
        if (b & 1)
            result = (result + a) % CODE_MAX;
        a = (a * 2) % CODE_MAX;
        b >>= 1;
    }
    return result;
}

static u64 GetInverseScramble(void)
{
    // Newton iteration needs a power of two, so use the extended Euclidean algorithm.
    s64 r0 = CODE_MAX, r1 = CODE_SCRAMBLE, t0 = 0, t1 = 1;

    while (r1 != 0)
    {
        s64 q = r0 / r1;
        s64 temp = r0 - q * r1;

        r0 = r1;
        r1 = temp;
        temp = t0 - q * t1;
        t0 = t1;
        t1 = temp;
    }
    return t0 < 0 ? t0 + CODE_MAX : t0;
}

// Buffers the player's code: first half in STR_VAR_1, second half in STR_VAR_2
void Cogilys_MakeCode(void)
{
    u32 i;
    u32 count = 0;
    u16 species[HALF_SIZE] = {0};
    u8 levels[HALF_SIZE] = {0};
    u64 value;
    u8 text[CODE_LENGTH + 1];

    for (i = 0; i < PARTY_SIZE && count < HALF_SIZE; i++)
    {
        if (IsUsableMon(&gPlayerParty[i]))
        {
            species[count] = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES);
            levels[count] = (GetMonData(&gPlayerParty[i], MON_DATA_LEVEL) + 1) / 2 - 1;
            count++;
        }
    }

    value = GetCodeCheck(species, levels);
    for (i = 0; i < HALF_SIZE; i++)
        value = value * NUM_CODE_SPECIES + SpeciesToCode(species[i]);
    for (i = 0; i < HALF_SIZE; i++)
        value = value * NUM_CODE_LEVELS + levels[i];
    value = (MulMod(value, CODE_SCRAMBLE) + CODE_OFFSET) % CODE_MAX;

    for (i = 0; i < CODE_LENGTH; i++)
        text[CODE_LENGTH - 1 - i] = CHAR_A + DivMod(&value, 26);
    text[CODE_LENGTH] = EOS;
    StringCopyN(gStringVar1, text, CODE_LENGTH / 2);
    gStringVar1[CODE_LENGTH / 2] = EOS;
    StringCopy(gStringVar2, &text[CODE_LENGTH / 2]);
}

void Cogilys_EnterCode(void)
{
    sCode[0] = EOS;
    DoNamingScreen(NAMING_SCREEN_CODE, sCode, 0, 0, 0, CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

// VAR_RESULT: 0 = wrong code, otherwise the number of Pokémon in it. Buffers their names.
void Cogilys_ReadCode(void)
{
    s32 i;
    u32 check;
    u64 value = 0;
    u8 *dests[HALF_SIZE];

    dests[0] = gStringVar1;
    dests[1] = gStringVar2;
    dests[2] = gStringVar3;
    gSpecialVar_Result = 0;
    for (i = 0; i < CODE_LENGTH; i++)
    {
        u8 letter = sCode[i];

        if (letter >= CHAR_a && letter < CHAR_a + 26)
            letter -= CHAR_a - CHAR_A;
        if (letter < CHAR_A || letter >= CHAR_A + 26)
            return;
        value = value * 26 + (letter - CHAR_A);
    }

    value = MulMod((value + CODE_MAX - CODE_OFFSET) % CODE_MAX, GetInverseScramble());
    for (i = HALF_SIZE - 1; i >= 0; i--)
        sCogilys.friendLevel[i] = DivMod(&value, NUM_CODE_LEVELS);
    for (i = HALF_SIZE - 1; i >= 0; i--)
        sCogilys.friendSpecies[i] = CodeToSpecies(DivMod(&value, NUM_CODE_SPECIES));
    check = GetCodeCheck(sCogilys.friendSpecies, sCogilys.friendLevel);
    if (value != check || sCogilys.friendSpecies[0] == SPECIES_NONE)
        return;
    // No gaps between the Pokémon
    if (sCogilys.friendSpecies[1] == SPECIES_NONE && sCogilys.friendSpecies[2] != SPECIES_NONE)
        return;

    for (i = 0; i < HALF_SIZE; i++)
    {
        sCogilys.friendLevel[i] = (sCogilys.friendLevel[i] + 1) * 2;
        StringCopy(dests[i], gSpeciesNames[sCogilys.friendSpecies[i]]);
    }
    gSpecialVar_Result = CountFriendMons();
}

// VAR_0x8004: battle mode
void Cogilys_BeginCodeBattle(void)
{
    sCogilys.active = FALSE;
    sCogilys.story = FALSE;
    sCogilys.mode = gSpecialVar_0x8004;
    sCogilys.round = 0;
    sCogilys.partnerStart = 0;
    sCogilys.used = 0;
    sCogilys.friendFoe = (sCogilys.mode != MODE_PARTNER);
    if (sCogilys.mode == MODE_PARTNER)
    {
        sCogilys.opponentA = Random() % NUM_LEADERS;
        sCogilys.used = 1u << sCogilys.opponentA;
        sCogilys.opponentB = PickTrainer();
        Cogilys_CopyOpponentName(gStringVar1);
    }
    HealPlayerParty();
    SavePlayerParty();
}

//--------------------------------------------------
// Online rooms (real wireless battles)
//--------------------------------------------------

// The room code travels in the wireless broadcast, in the 17 bits that the trading
// board would use. Four letters out of 19 fill them: 19^4 = 130321 rooms.
// The parity of the number tells the battle mode, so whoever joins only types the code.
#define ROOM_LETTERS 4

static const u8 sRoomAlphabet[] = _("BCDFGHJKLMNPQRSTVXZ");
#define NUM_ROOM_LETTERS (ARRAY_COUNT(sRoomAlphabet) - 1)

static void BufferRoomCode(u8 *dest)
{
    s32 i;
    u32 value = sRoomCode - 1;

    for (i = ROOM_LETTERS - 1; i >= 0; i--)
    {
        dest[i] = sRoomAlphabet[value % NUM_ROOM_LETTERS];
        value /= NUM_ROOM_LETTERS;
    }
    dest[ROOM_LETTERS] = EOS;
}

// VAR_0x8004: battle mode. Buffers the code in STR_VAR_1.
void Cogilys_CreateRoom(void)
{
    u32 numRooms = NUM_ROOM_LETTERS * NUM_ROOM_LETTERS * NUM_ROOM_LETTERS * NUM_ROOM_LETTERS;
    u32 value = ((Random() << 16) | Random()) % (numRooms / 2);

    sRoomCode = value * 2 + gSpecialVar_0x8004 + 1;
    BufferRoomCode(gStringVar1);
}

void Cogilys_EnterRoomCode(void)
{
    sCode[0] = EOS;
    DoNamingScreen(NAMING_SCREEN_ROOM_CODE, sCode, 0, 0, 0, CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

// VAR_RESULT: FALSE when the text isn't a code. Otherwise buffers it and sets VAR_0x8004 to the battle mode.
void Cogilys_ReadRoomCode(void)
{
    u32 i, j;
    u32 value = 0;

    gSpecialVar_Result = FALSE;
    for (i = 0; i < ROOM_LETTERS; i++)
    {
        u8 letter = sCode[i];

        if (letter >= CHAR_a && letter < CHAR_a + 26)
            letter -= CHAR_a - CHAR_A;
        for (j = 0; j < NUM_ROOM_LETTERS; j++)
        {
            if (sRoomAlphabet[j] == letter)
                break;
        }
        if (j == NUM_ROOM_LETTERS)
            return;
        value = value * NUM_ROOM_LETTERS + j;
    }
    sRoomCode = value + 1;
    gSpecialVar_0x8004 = value % 2;
    BufferRoomCode(gStringVar1);
    gSpecialVar_Result = TRUE;
}

bool8 Cogilys_HasRoomCode(void)
{
    if (sRoomCode == 0)
        return FALSE;
    BufferRoomCode(gStringVar1);
    return TRUE;
}

void Cogilys_ClearRoomCode(void)
{
    sRoomCode = 0;
}

void Cogilys_SetHostRoomData(void)
{
    if (sRoomCode != 0)
        SetTradeBoardRegisteredMonInfo(0, sRoomCode >> 7, sRoomCode & 0x7F);
}

bool8 Cogilys_IsSameRoom(u16 dataSpecies, u8 dataLevel)
{
    return sRoomCode == 0 || sRoomCode == (u32)((dataSpecies << 7) | dataLevel);
}

//--------------------------------------------------
// Hooks used by the battle engine
//--------------------------------------------------

bool8 Cogilys_InBattle(void)
{
    return sCogilys.active;
}

bool8 Cogilys_HasTwoOpponents(void)
{
    return sCogilys.active && sCogilys.mode == MODE_PARTNER;
}

bool8 Cogilys_HasPartner(void)
{
    return sCogilys.active && sCogilys.partnerStart != 0;
}

bool8 Cogilys_CanBattlerUseSlot(u8 battler, u8 slot)
{
    if (!Cogilys_HasPartner() || GetBattlerSide(battler) != B_SIDE_PLAYER)
        return TRUE;
    if (GetBattlerPosition(battler) == B_POSITION_PLAYER_RIGHT)
        return slot >= sCogilys.partnerStart;
    return slot < sCogilys.partnerStart;
}

u8 Cogilys_GetOpponentPic(u8 battler)
{
    if (sCogilys.story)
        return TRAINER_PIC_HOODED;
    if (sCogilys.friendFoe)
        return gSaveBlock2Ptr->playerGender == MALE ? TRAINER_PIC_LEAF : TRAINER_PIC_RED;
    if (Cogilys_HasTwoOpponents() && GetBattlerPosition(battler) == B_POSITION_OPPONENT_RIGHT)
        return gTrainers[sTrainers[sCogilys.opponentB].trainerId].trainerPic;
    return gTrainers[sTrainers[sCogilys.opponentA].trainerId].trainerPic;
}

u8 Cogilys_GetOpponentClass(void)
{
    if (sCogilys.story)
        return TRAINER_CLASS_RS_AROMA_LADY; // Renamed
    if (sCogilys.friendFoe)
        return TRAINER_CLASS_PKMN_TRAINER;
    return gTrainers[sTrainers[sCogilys.opponentA].trainerId].trainerClass;
}

void Cogilys_CopyOpponentName(u8 *dest)
{
    if (sCogilys.story)
    {
        StringCopy(dest, sText_HoodName);
        return;
    }
    if (sCogilys.friendFoe)
    {
        StringCopy(dest, sText_Friend);
        return;
    }
    StringCopy(dest, gTrainers[sTrainers[sCogilys.opponentA].trainerId].trainerName);
    if (sCogilys.mode == MODE_PARTNER)
    {
        StringAppend(dest, sText_And);
        StringAppend(dest, gTrainers[sTrainers[sCogilys.opponentB].trainerId].trainerName);
    }
}

const u8 *Cogilys_GetEndText(bool8 opponentWon, u8 opponentIdx)
{
    if (sCogilys.story)
        return opponentWon ? sText_HoodWin : sText_HoodLose;
    if (!sCogilys.friendFoe && GetGuest(sCogilys.opponentA) != NULL)
    {
        const struct Guest *guest = GetGuest(sCogilys.opponentA);

        if (opponentWon)
            return opponentIdx == 0 ? guest->win1 : guest->win2;
        return opponentIdx == 0 ? guest->lose1 : guest->lose2;
    }
    if (opponentWon)
        return opponentIdx == 0 ? sText_Win1 : sText_Win2;
    return opponentIdx == 0 ? sText_Lose1 : sText_Lose2;
}


// What the hooded trainer finds out about the player.
// VAR_0x8004: a strong Pokémon is in the PC (STR_VAR_1), VAR_0x8005: the starter is the strongest of the team (STR_VAR_2),
// VAR_0x8006: there are potions in the bag (STR_VAR_3)
void Bilpopo_JudgePlayer(void)
{
    u32 i, j;
    u8 best = 0;
    u8 highest = GetHighestLevel();
    u16 bestSpecies = SPECIES_NONE;
    u16 starter = sStarters[VarGet(VAR_STARTER_MON) % NUM_STARTERS];

    gSpecialVar_0x8004 = FALSE;
    gSpecialVar_0x8005 = FALSE;
    gSpecialVar_0x8006 = FALSE;

    for (i = 0; i < TOTAL_BOXES_COUNT; i++)
    {
        for (j = 0; j < IN_BOX_COUNT; j++)
        {
            struct BoxPokemon *mon = GetBoxedMonPtr(i, j);
            u16 species = GetBoxMonData(mon, MON_DATA_SPECIES_OR_EGG);

            if (species != SPECIES_NONE && species != SPECIES_EGG && GetLevelFromBoxMonExp(mon) > best)
            {
                best = GetLevelFromBoxMonExp(mon);
                bestSpecies = species;
            }
        }
    }
    if (bestSpecies != SPECIES_NONE)
    {
        gSpecialVar_0x8004 = TRUE;
        StringCopy(gStringVar1, gSpeciesNames[bestSpecies]);
    }

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u16 species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);

        if (species >= starter && species <= starter + 2 && GetMonData(&gPlayerParty[i], MON_DATA_LEVEL) == highest)
        {
            gSpecialVar_0x8005 = TRUE;
            StringCopy(gStringVar2, gSpeciesNames[species]);
        }
    }

    for (i = 0; i < ARRAY_COUNT(sPotions); i++)
    {
        if (CheckBagHasItem(sPotions[i], 1))
        {
            gSpecialVar_0x8006 = TRUE;
            CopyItemName(sPotions[i], gStringVar3);
        }
    }
}

void Bilpopo_StartBattle(void)
{
    sCogilys.active = FALSE;
    sCogilys.story = TRUE;
    sCogilys.mode = MODE_DOUBLE;
    sCogilys.round = 0;
    sCogilys.friendFoe = FALSE;
    sCogilys.partnerStart = 0;
    sCogilys.used = 0;
    HealPlayerParty();
    SavePlayerParty();
    Cogilys_StartBattle();
}

// "BLUE sent out X!" instead of "Go! X!" for the Pokémon of the trainer beside the player.
const u8 *Cogilys_GetPartnerSendOutText(bool8 intro)
{
    if (sCogilys.story)
        StringCopy(sPartnerText, gSaveBlock1Ptr->rivalName);
    else
        StringCopy(sPartnerText, gTrainers[sTrainers[sCogilys.partner].trainerId].trainerName);
    StringAppend(sPartnerText, intro ? sText_PartnerIntro : sText_PartnerSentOut);
    return sPartnerText;
}
