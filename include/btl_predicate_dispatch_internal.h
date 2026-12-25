#ifndef BTL_PREDICATE_DISPATCH_INTERNAL_H
#define BTL_PREDICATE_DISPATCH_INTERNAL_H

#include "type.h"

/* The dispatcher passes the candidate action and a signed word condition.
 * Historical predicates differ in argument/return widths and some ignore
 * the condition. Keep this owner callback erased until each registration's
 * actual ABI has been established. */
typedef s32 (*BtlLegacyPredicate)();
s32 btlEffectFindUnitMatchingCallback(s32 action, s32 conditionValue, s32 sideMask,
                                     s32 statusMask, s32 filterFlags, BtlLegacyPredicate predicate);

#endif
