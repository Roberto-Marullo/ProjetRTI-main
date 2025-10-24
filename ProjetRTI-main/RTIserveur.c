#include "util.h"
#include "tcplib.h"

void *fctThread(void *param);
void handlerSigint(int sig);

pthread_t threadHandle;

struct sigaction SigEvent1;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int hSocketEcoute;
int hSocketDupliquee;
int hSocketService[NBR_MAX_CLIENTS];
int cpt = 0;
	
int main()
{
	int tailleSockaddr_in;
	int rc;
	int finConnexion;
	int *retThread;
	int posLibre;
	int i;
	
	char buff[MAXSTRING];
    char* destr;
	
	struct hostent *infosHost;
	struct in_addr adresseIP;
	struct sockaddr_in adresseSocket;
	struct STUMP *msg = (struct STUMP*)malloc(sizeof(struct STUMP));

	SigEvent1.sa_handler = handlerSigint;
	sigemptyset(&SigEvent1.sa_mask);
	SigEvent1.sa_flags = 0;
	sigaction(SIGINT,&SigEvent1,0);
	
	puts("Thread principal serveur demarre");
	printf("identite = %d.%u\n",getpid(),pthread_self());
	
	hSocketEcoute = createSocket(SOCK_STREAM,atoi(destr = getProperty("Port_Service")),&adresseSocket);
    if(destr)
        free(destr);
	bindSocket(hSocketEcoute,&adresseSocket);
	
	/*4bis. Initialisation du tableau des sockets de service*/
	for(i = 0; i < NBR_MAX_CLIENTS ; i++) hSocketService[i] = -1;
		
	do {
		/*5.Mise a l'ecoute d'une requete de connexion*/
		if(listen(hSocketEcoute,SOMAXCONN) == -1)
		{
			printf("Erreur sur le listen de la socket %d\n",errno);
			close(hSocketEcoute);
			exit(1);
		}
		else
			printf("Listen socket OK\n");

		if((hSocketDupliquee = accept(hSocketEcoute,(struct sockaddr*)&adresseSocket,(socklen_t*) &tailleSockaddr_in)) == -1){
			printf("Erreur sur l'accept de la socket %d\n",errno);
			close(hSocketEcoute);
			exit(1);
		}
		
		/*Rechercher la 1er postion libre */
        i = 0;
        posLibre = -1;
        do{
            if(hSocketService[i] == -1)
				posLibre = i;
            i++;
        }while(posLibre == -1 && i < NBR_MAX_CLIENTS);
		
		/*6. Acceptation d'une connexion*/
		tailleSockaddr_in = sizeof(struct sockaddr_in);
		 if(posLibre == -1)
		{			
			puts("Connexion refusee par le serveur - trop de client !");
			strcpy(buff,"Connexion refusee par le serveur - trop de client !");

			msg->Type = CLIENT_INTERRUPTED;
			
			SendDatagram(hSocketDupliquee,msg,sizeof(struct STUMP));	
			close(hSocketDupliquee);
			
			if(send(hSocketDupliquee,buff,strlen(buff)+1,0 == -1))
			{
				printf("Erreur sur le send de la socket %d\n",errno);
				close(hSocketDupliquee);
			}
			else
				puts("Send socket refus OK");
		}
		else
		{
			printf("Accept socket OK\n");
			printf("Socket de service attribuee = %d\n",hSocketDupliquee);

			msg->Type = LOGIN;
			
			SendDatagram(hSocketDupliquee,msg,sizeof(struct STUMP));
			
			hSocketService[posLibre] = hSocketDupliquee; cpt++;
			rc = pthread_create(&threadHandle,NULL,fctThread,(void*)&posLibre);
			puts("Thread secondaire lance!");
			puts("Marquage pour effacement du thread secondaire");
			rc = pthread_detach(threadHandle);
		}
	
	} while(1);
	
	/*-------------------------------------------------*/
	
	close(hSocketEcoute);
	printf("socket serveur fermee\n");
	
	puts("Fin du thread principal");
	
	return 0;
}

/*--------------------------------------------------------------------------------------------*/

void *fctThread(void *param)
{
    int* tmpNum = (int*) param;
	int num = *tmpNum;
	int vr = num + 1;
	int finConnexion;
	int rc;
	int i=0;
	
	char *str;
	char buff[MAXSTRING];
	char vector[2];
	char *result = NULL;
	
	struct STUMP *msgServeur = (struct STUMP*)malloc(sizeof(struct STUMP));
	struct STUMP *msgClient = (struct STUMP*)malloc(sizeof(struct STUMP));
	
	printf("**socketServ = %d\n",hSocketService[num]);
	sprintf(buff,"Debut du thread %d.%d\n",getpid(),pthread_self());
	affThread(hSocketService[num],buff);
	
	/*dialogue prolonge*/
	finConnexion = 0;
	do {
		
		/*Reception d'un message client*/
		if(rc = ReceiveDatagram(hSocketService[num],msgClient,sizeof(struct STUMP)) == -1)
		{
            finConnexion = 1;
		}
	
		/*Type de requete*/
		switch(msgClient->Type)
		{
			case LOGIN :
			{			
				if(loginAccept(msgClient->u.log.username,msgClient->u.log.password) == -1)
				{
					printf("Wrong username or password...\n");
					msgServeur->u.log.check = -1;
					finConnexion = 1;
				}
				
				break;
			}
			
			case HMAT:
            {
                printf("%d",msgClient->Type);
                pthread_mutex_lock(&mutex);
                if(rechercheid(msgClient->u.commande.idMateriel,"Materiel.csv")==0)
                {
                    msgServeur->u.commande.check = -1;
                    printf("test %d",msgClient->u.commande.idMateriel);
                }
                else{
                    if(ajouteCommande(msgClient->u.commande,"Commande.csv")==0)
                    {
                        printf("coucou");
                        msgServeur->u.commande.check = -1;

                    }
                    else
                    {
                        printf("c'est bon\n");
                        msgServeur->u.commande.check =1;
                    }

                }

                pthread_mutex_unlock(&mutex);




                break;
            }
            case LISTCMD:
            {
                printf("LISTCMD");
                FILE* fp = fopen("Commande.csv","r");

                int returnCode;


                while((returnCode = lireAction(fp, msgServeur)) == 1)
                {
                    msgServeur->u.commande.check = 0;
                    SendDatagram(hSocketService[num],(char *)msgServeur,sizeof(struct STUMP));
                }

                if(returnCode == 0)
                {
                    msgServeur->u.commande.check = 1;
                }

                if (returnCode < 0)
                {
                    printf("probleme de lecture de donnée\n");
                    msgServeur->u.commande.check = -1;
                }
                break;
            }
            case CHMAT:
            {
                pthread_mutex_lock(&mutex);
                printf("CHMAT\n");
                int test;
                int id;
                if((test = reecriture("Commande.csv",msgClient->u.materiel.idmateriel)) < 0)
                {
                    printf("ERREUR REECRITURE !  %d",test);
                    perror("ERREUR REECRITURE ! ");
                    msgServeur->u.materiel.check = -1;
                }
                else
                {
                    msgServeur->u.materiel.check = 1;
                }
                pthread_mutex_unlock(&mutex);

                break;
            }
            case ASKMAT:
            {
                printf("ASKMAT");
                pthread_mutex_lock(&mutex);
                if(AjouteMateriel(msgClient->u.materiel,"Materiel.csv")){
                    printf("probleme de lecture de donnée\n");
                    msgServeur->u.materiel.check = -1;
                }
                else
                {
                    msgServeur->u.materiel.check = 1;
                }
                pthread_mutex_unlock(&mutex);

                //boucle received d'acccesoire

                break;
            }
			
			case END_OF_CONNEXION : 
			{
				printf("***END_OF_CONNEXION***\n");
				finConnexion = 1;
				break;
			}
			
			case CLIENT_INTERRUPTED : 
			{
				printf("***CLIENT_INTERRUPTED***\n");
				finConnexion = 1;
				break;
			}
		}	
		
		sprintf(buff,"ACK pour votre message <%s>",msgClient->message);
		msgServeur->Type = Reponse;
		strcpy(msgServeur->message,buff);
		
		SendDatagram(hSocketService[num],msgServeur,sizeof(struct STUMP));	
		affThread(hSocketService[num],buff);
		
	} while(!finConnexion);

	/*?. Fermeture des sockets*/
	close(hSocketService[num]);
	printf("socket connectee au client fermee\n");
	
	cpt--;
	hSocketService[num] = -1;	
		
	pthread_exit(&vr);
}

void handlerSigint(int sig)
{	
	puts("Passage dans Sigint");
	close(hSocketEcoute);
	exit(0);
}