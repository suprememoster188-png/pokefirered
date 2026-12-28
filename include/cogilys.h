#ifndef GUARD_COGILYS_H
#define GUARD_COGILYS_H

// Tournament tower and code battles of Cogilys City.
bool8 Cogilys_InBattle(void);
bool8 Cogilys_HasTwoOpponents(void);
bool8 Cogilys_HasPartner(void);
// FALSE when that party slot belongs to the trainer fighting beside this battler.
bool8 Cogilys_CanBattlerUseSlot(u8 battler, u8 slot);
u8 Cogilys_GetOpponentPic(u8 battler);
const u8 *Cogilys_GetPartnerSendOutText(bool8 intro);
u8 Cogilys_GetOpponentClass(void);
void Cogilys_CopyOpponentName(u8 *dest);
const u8 *Cogilys_GetEndText(bool8 opponentWon, u8 opponentIdx);

// Online rooms: wireless battles where only the two games that share a code can meet.
bool8 Cogilys_HasRoomCode(void);
void Cogilys_ClearRoomCode(void);
void Cogilys_SetHostRoomData(void);
bool8 Cogilys_IsSameRoom(u16 dataSpecies, u8 dataLevel);

#endif // GUARD_COGILYS_H
