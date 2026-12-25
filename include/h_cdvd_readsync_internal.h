#ifndef H_CDVD_READSYNC_INTERNAL_H
#define H_CDVD_READSYNC_INTERNAL_H

struct HCdvd;

/* Synchronously advance the directory request until its owner reaches readState 4. */
void H_Cdvd_ReadSync(struct HCdvd *cdvd);

#endif
