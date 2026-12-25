#ifndef BTL_FORMATION_RELEASE_INTERNAL_H
#define BTL_FORMATION_RELEASE_INTERNAL_H

struct BtlFormationState;
/* Release a live formation resource reference; free on the zero-count boundary. */
void btlFormationSetPlacement(struct BtlFormationState *formation);

#endif
