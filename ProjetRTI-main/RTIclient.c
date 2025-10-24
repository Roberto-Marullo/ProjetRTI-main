#include "util.h"
#include "tcplib.h"

#include <stdio.h>
#include <stdlib.h>

void handlerSigint(int sig);

int hSocket;
	
struct sigaction SigEvent1;

int main()
{
	int rc,nbrRc;
	int cpt = 0;
	int tailleSockaddr_in;
	int Choix;
	int nbrParticipant;
	int poids;
	int somme = 0;
	int i = 0;
	
	char msgRequete[MAXSTRING];
	char username[100];
	char password[100];
	char c = 'y';
    char* destr, *row, *tok;
	
	struct STUMP *msgClient = (struct STUMP*)malloc(sizeof(struct STUMP));
	struct STUMP *msgServeur = (struct STUMP*)malloc(sizeof(struct STUMP));
	
	struct hostent *infosHost;
	struct in_addr adresseIP;
	struct sockaddr_in adresseSocket;

	FILE* BDD;
	
	/*Armement sur le signak SIGINT*/
	SigEvent1.sa_handler = handlerSigint;
	sigemptyset(&SigEvent1.sa_mask);
	SigEvent1.sa_flags = 0;
	sigaction(SIGINT,&SigEvent1,0);
	
	hSocket = createSocket(SOCK_STREAM,atoi(destr = getProperty("Port_Service")),&adresseSocket);
    if(destr)
        free(destr);
	
	if(connectSocket(hSocket,&adresseSocket) == -1){
		printf("Probleme\n");
	}

	ReceiveDatagram(hSocket,msgServeur,sizeof(struct STUMP));

	if(msgServeur->Type == CLIENT_INTERRUPTED){
		printf("Acces serveur impossible (Rempli)\n");
		exit(0);
	}
	
	msgClient->Type = LOGIN;
	strcpy(msgClient->message,"LOGIN");
	printf("Username : "); gets(username); strcpy(msgClient->u.log.username,username);
	printf("Password : "); gets(password); strcpy(msgClient->u.log.password,password);
	
	SendDatagram(hSocket,msgClient,sizeof(struct STUMP));
	ReceiveDatagram(hSocket,msgServeur,sizeof(struct STUMP));

	
	if(msgServeur->u.log.check == -1)
	{
		printf("Wrong username or password...\n");	
		exit(1);
	}
	
	do{
		printf("\n------------------------------------");
		printf("\n1) Gerer des pieces ");
		printf("\n2) Listes des commandes effectuees");
		printf("\n3) Annuler un commande ");
		printf("\n4) Commander une piece ");
		printf("\n5) Quitter ");
		printf("\n------------------------------------\n");
		printf("---> ");
		Choix = ReadChar();
		switch (Choix) {
                case '1' : {
                    do{
                        //envoie d'un message//
                        msgClient->Type = HMAT;

                        strcpy(msgClient->message, "HMAT");


                        printf("donner moi le type d'action que vous voulez\n");
                        printf("\n--------------------");
                        printf("\n1) livraison");
                        printf("\n2) reparation");
                        printf("\n3) declassement");
                        printf("\n--------------------\n");
                        Choix = getchar();
                        fflush(stdin);
                        switch (Choix) {
                            case '1': {
                                msgClient->u.commande.typeAction = 1;
                                break;
                            }
                            case '2': {
                                msgClient->u.commande.typeAction = 2;
                                break;
                            }
                            case '3': {
                                msgClient->u.commande.typeAction = 3;
                                break;
                            }
                            default:
                                msgClient->u.commande.typeAction = 4;
                        }
                    }while(msgClient->u.commande.typeAction == 4 );

                    printf("Donnez moi l'id du materiel que vous voulez faire une action dessus\n");
                    getchar();
                    scanf("%d",&msgClient->u.commande.idMateriel);
                    printf(" idmateriel %d \n", msgClient->u.commande.idMateriel);

                    printf("Donnez-moi la date ou vous voulez faire l'action demandé\n");
                    getchar();
                    gets(msgClient->u.commande.date);


                    printf("coucou %s\n",msgClient->u.commande.date);

                    msgClient->Type = HMAT;

                    printf("%d\n",msgClient->Type);
                    SendDatagram(hSocket, (char *) msgClient, sizeof(struct STUMP));
                    ReceiveDatagram(hSocket,(char*)msgServeur,sizeof(struct STUMP));
                    if(msgServeur->u.commande.check == 1)
                    {
                        printf("ok");
                    }
                    else
                    {
                        printf("KO");
                    }
                    break;
                }
                case '2' : {
                    //envoie d'un message//
                    msgClient->Type = LISTCMD;
                    strcpy(msgClient->message, msgRequete);
                    SendDatagram(hSocket, (char *) msgClient, sizeof(struct STUMP));
                    do
                    {
                        ReceiveDatagram(hSocket,(char*)msgServeur,sizeof(struct STUMP));
                        if(msgServeur->u.commande.check==0)
                            printf("%d;%d;%d;%s\n",msgServeur->u.commande.idCommande,msgServeur->u.commande.typeAction,msgServeur->u.commande.idMateriel,msgServeur->u.commande.date);
                    }
                    while(msgServeur->u.commande.check == 0);

                    if(msgServeur->u.commande.check == 1)
                    {
                        printf("ok");
                    }
                    else
                    {
                        if(msgServeur->u.commande.check < 0)
                            printf("KO");
                    }
                    break;
                }
                case '3' : {
                    //envoie d'un message//
                    msgClient->Type = CHMAT;
                    strcpy(msgClient->message, "CHMAT");
                    printf("%d\n",msgClient->Type);
                    printf("Donnez moi l'id du message que vous voulez supprimer\n");
                    scanf("%d",&msgClient->u.commande.idCommande);
                    printf("%d",msgClient->u.commande.idCommande);
                    getchar();
                    SendDatagram(hSocket, (char *) msgClient, sizeof(struct STUMP));
                    ReceiveDatagram(hSocket,(char*)msgServeur,sizeof(struct STUMP));
                    if(msgServeur->u.materiel.check == 1)
                    {
                        printf("ok");
                    }
                    else
                    {
                        printf("KO");
                    }

                    break;
                }
                case '4' : {
                    //envoie d'un message//
                    msgClient->Type = ASKMAT;
                    strcpy(msgClient->message, "HMAT");
                    printf("nom du materiel");
                    gets(msgClient->u.materiel.nom);
                    getchar();
                    printf("nom de la marque");
                    gets(msgClient->u.materiel.marque);
                    getchar();
                    printf("prix du materiel");
                    scanf("%d",&msgClient->u.materiel.prix);
                    getchar();
                    int i = 0;
                    int fin = 1;
                    do{
                        printf("donnez moi le nom d'une assessoire \n");
                        gets(msgClient->u.materiel.assessoire[i]);
                        getchar();
                        if(i<20){
                            printf("voulez vous continez (0/1)?\n");
                            scanf("%d",&fin);
                            getchar();
                            i++;
                        }
                        else{
                            printf("vous etes a la fin vous avez depasser le nombre d'assessoire\n");
                            fin = 0 ;
                        }


                    }while(fin != 0);

                    msgClient->u.materiel.nombreAssessoire = i;

                    msgClient->Type = ASKMAT;
                    SendDatagram(hSocket, (char *) msgClient, sizeof(struct STUMP));
                    ReceiveDatagram(hSocket,(char*)msgServeur,sizeof(struct STUMP));
                    if(msgServeur->u.materiel.check == 1)
                    {
                        printf("ok");
                    }
                    else
                    {
                        printf("KO");
                    }
                    break;
                }
                case '5' : {
                    //Fermeture du client//
                    msgClient->Type = END_OF_CONNEXION;
                    strcpy(msgClient->message, EOC);
                    SendDatagram(hSocket, (char *) msgClient, sizeof(struct STUMP));
                    break;
                }
            }
				
		SendDatagram(hSocket,msgClient,sizeof(struct STUMP));
		
		if(msgClient->Type != END_OF_CONNEXION)
		{
			/*Reception de l'ACK du serveur au client*/
			rc  = ReceiveDatagram(hSocket,msgServeur,sizeof(struct STUMP));
			if(rc == -1)
			{
				close(hSocket);
			}
			
			printf("Message recu en ACK = %s\n",msgServeur->message);
			cpt++;
		}
		
	}while(msgClient->Type != END_OF_CONNEXION);
	
	/*Fermeture des sockets*/
	close(hSocket);
	printf("socket connectee au client fermee\n");
	
	return 0;
}

void handlerSigint(int sig)
{
	struct STUMP *msgClient = (struct STUMP*)malloc(sizeof(struct STUMP));
	int rc;
	
	puts("Passage dans Sigint");
	msgClient->Type = CLIENT_INTERRUPTED;
	strcpy(msgClient->message,CLINT);
	SendDatagram(hSocket,msgClient,MAXSTRING);
	
	printf("socket connectee au client fermee\n");
	close(hSocket);
	exit(0);
}




