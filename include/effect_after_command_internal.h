#ifndef EFFECT_AFTER_COMMAND_INTERNAL_H
#define EFFECT_AFTER_COMMAND_INTERNAL_H
#include "type.h"
#include "member_access.h"

struct EffAfterQueue;

/* AfPackStartSections sets the command stream and ribbon target, then
 * effAfterResetCommand rewinds the cursor. The interpreter and Vpad walkers
 * share each 0x20-byte entry. Preserve the producer's signed EE word stores. */
typedef struct EffAfterCommandWork {
    u32 flags;
    u16 *cursor;
    union { u16 *start; s32 startAddress; };
    u32 unkC;
    union { struct EffAfterQueue *target; s32 targetAddress; };
    u32 elapsed;
    u16 delay;
    u16 reserved1a;
    u32 duration;
} EffAfterCommandWork;

enum EffAfterCommandFlag {
    EFF_AFTER_COMMAND_WAITING = 1,
    EFF_AFTER_COMMAND_PUSH_TRAIL = 2,
    EFF_AFTER_COMMAND_DIRECT_ENDPOINTS = 8
};

typedef char EffAfterCommandWorkSizeCheck[(sizeof(EffAfterCommandWork) == 0x20) ? 1 : -1];
typedef char EffAfterCommandCursorCheck[(MEMBER_OFFSET(EffAfterCommandWork, cursor) == 4) ? 1 : -1];
typedef char EffAfterCommandStartCheck[(MEMBER_OFFSET(EffAfterCommandWork, start) == 8) ? 1 : -1];
typedef char EffAfterCommandTargetCheck[(MEMBER_OFFSET(EffAfterCommandWork, target) == 0x10) ? 1 : -1];
typedef char EffAfterCommandElapsedCheck[(MEMBER_OFFSET(EffAfterCommandWork, elapsed) == 0x14) ? 1 : -1];
typedef char EffAfterCommandDelayCheck[(MEMBER_OFFSET(EffAfterCommandWork, delay) == 0x18) ? 1 : -1];
typedef char EffAfterCommandDurationCheck[(MEMBER_OFFSET(EffAfterCommandWork, duration) == 0x1C) ? 1 : -1];

void effAfterResetCommand(EffAfterCommandWork *work);
void effAfterRunCommands(EffAfterCommandWork *work, u32 *unused);
#endif
