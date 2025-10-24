#ifndef TCPLIB
#define TCPLIB

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <ctype.h>
#include <string.h>
#include <errno.h>
#include <string.h>

#define EOC "END_OF_CONNEXION"
#define CLINT "CLIENT_INTERRUPTED"
#define PROP "sock.conf"
#define MAXLINE 100

enum TypeRequete {
	LOGIN = 1,
	HMAT = 2,
	LISTCMD = 3,
	CHMAT = 4,
	ASKMAT = 5,
	END_OF_CONNEXION = 6,
	CLIENT_INTERRUPTED = 7,
	Reponse = 8,
	Message = 9,
};

struct Login {
	char username[25];
	char password[25];
	int check;
};

struct Materiel{
    int idmateriel;
    char nom[20];
    char marque[20];
    int prix;
    char assessoire[20][20];
    int nombreAssessoire;
    int check;
};

struct Commande{
    int idCommande;
    int typeAction;
    int idMateriel;
    char date[11];
    int check;
};

struct STUMP {
	enum TypeRequete Type;
	char message[100];
	union
	{
		struct Login log;
		struct Materiel materiel;
		struct Commande commande;
	}u;
};

struct machineConnect{
    char ip[16];
    int port;
};

int createSocket(int type,int port,struct sockaddr_in *pin) ;
int SendDatagram(int hSocket,struct STUMP *Requete, int maxstring);
int ReceiveDatagram(int hSocket,struct STUMP *Requete,int maxstring);
int bindSocket(int hSocket, struct sockaddr_in *AdresseSocket);
int connectSocket(int hSocket,struct sockaddr_in *AdresseSocket);
char * getProperty (const char* prop);
struct in_addr getIpAdresse();

#endif 
