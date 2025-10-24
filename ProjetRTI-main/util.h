#ifndef UTIL
#define UTIL

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <pthread.h>
#include <stdbool.h>
#include "tcplib.h"
#include "Error.h"

#define MAXSTRING 1000
#define NBR_MAX_CLIENTS 2
#define affThread(num,msg) printf("th_%d > %s\n",num,msg)

char stringTok(char *chaine);
int loginAccept(char *username, char *password);

int lireAction(FILE*,struct STUMP*);
int ajouteCommande(struct Commande,const char*);
char ReadChar();
int AjouteMateriel(struct Materiel materiel, const char* filename);
int recuperationID(const char* filename);
int rechercheid(int id, const char* filename);
int reecriture(const char* filename, int id);

#endif 
