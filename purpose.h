#ifndef PURPOSE_H
#define PURPOSE_H

#include "main.h"
#include "commun.h"


void modePURPOSE(FILE *f);
int** creationTabPURPOSE();
int** remplirTabPURPOSE(int** tab, FILE* f);
void menuPURPOSE(int** tab);

#endif
