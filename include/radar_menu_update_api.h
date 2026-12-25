#ifndef RADAR_MENU_UPDATE_API_H
#define RADAR_MENU_UPDATE_API_H

#include "type.h"

/* Each update consumes the parent Camp detail-state word and reports
 * whether its item/equipment/persona submenu remains active. */
s32 radarItemMenuUpdate(u32 *state, s32 *active, u8 *work);
s32 radarTransferMenuUpdate(u32 *state, s32 *active, u8 *work);
s32 radarPersonaMenuUpdate(u32 *state, s32 *active, u8 *work);

#endif
