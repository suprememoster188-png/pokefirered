#include "global.h"
#include "event_data.h"
#include "item.h"
#include "used_tms.h"
#include "constants/items.h"

// Every TM the player spends is remembered here, and a clerk on the 4th floor of
// the Celadon Dept. Store sells those TMs again.

#define NUM_TMS (ITEM_HM01 - ITEM_TM01)

static const u16 sUsedTMVars[] = {VAR_USED_TMS_1, VAR_USED_TMS_2, VAR_USED_TMS_3, VAR_USED_TMS_4};

EWRAM_DATA u16 gUsedTMShopItems[NUM_TMS + 1] = {0};

void MarkTMAsUsed(u16 itemId)
{
    u16 id;

    if (itemId < ITEM_TM01 || itemId >= ITEM_HM01)
        return;
    id = itemId - ITEM_TM01;
    *GetVarPointer(sUsedTMVars[id / 16]) |= 1 << (id % 16);
}

// Fills the shop list, and returns the number of TMs for sale in VAR_RESULT
void BuildUsedTMShopList(void)
{
    u32 i;
    u32 count = 0;

    for (i = 0; i < NUM_TMS; i++)
    {
        if (VarGet(sUsedTMVars[i / 16]) & (1 << (i % 16)))
            gUsedTMShopItems[count++] = ITEM_TM01 + i;
    }
    gUsedTMShopItems[count] = ITEM_NONE;
    gSpecialVar_Result = count;
}
