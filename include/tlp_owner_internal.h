#ifndef TLP_OWNER_INTERNAL_H
#define TLP_OWNER_INTERNAL_H

typedef struct TLP TLP;
typedef struct TlpDesc TlpDesc;

TLP *TlpCreate(TlpDesc *desc);
void TlpRelease(TLP *work);

#endif
