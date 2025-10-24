#include "tcplib.h"

int createSocket(int type,int port,struct sockaddr_in *AdresseSocket) {
	struct in_addr AdresseIP; 

	int hSocket;
	int longueur = sizeof(struct sockaddr_in ); 
	struct hostent *infosHost;
	long lg ;
	
	if ((hSocket = socket(AF_INET, type, 0)) == -1 ){
		perror("Creation de socket impossible");
		exit(1);
	}
	
	AdresseIP = getIpAdresse();
	printf("Adresse IP = %s\n",inet_ntoa(AdresseIP));
	
	memset(AdresseSocket,0,sizeof( struct sockaddr_in )) ;
	AdresseSocket->sin_family = AF_INET ; 
	AdresseSocket->sin_port = htons(port);
	AdresseSocket->sin_addr.s_addr = inet_addr(inet_ntoa(AdresseIP));

	fprintf(stderr,"port %d \n",port) ;

	return hSocket;
}

int bindSocket(int hSocket, struct sockaddr_in *AdresseSocket){
	if(bind(hSocket,(struct sockaddr_in*)AdresseSocket,sizeof(struct sockaddr_in)) == -1){
		printf("Erreur sur le bind de la socket %d\n",errno);
		exit(1);
	}else{
		printf("bind adresse et port socket OK\n");
		return 1;
	}
}

int connectSocket(int hSocket,struct sockaddr_in *AdresseSocket)
{
	int rc,tailleSockaddr_in;
	tailleSockaddr_in = sizeof(struct sockaddr_in);
	if((rc = connect(hSocket,(struct sockaddr*)AdresseSocket,tailleSockaddr_in)) == -1){
		printf("Erreur sur connect de la socket %d\n",errno);
		close(hSocket);
		exit(1);
	}else{
		printf("Connect socket OK\n");
		return 1;
	}	
}

int SendDatagram(int hSocket,struct STUMP *Requete, int maxstring){	
	int rc;
			
	if((rc = send(hSocket,Requete,maxstring,0)) == -1)
	{
		printf("Erreur sur le send de la socket %d\n",errno);
		close(hSocket);
	}
	
	return rc;
}

int ReceiveDatagram(int hSocket, struct STUMP *Requete,int maxstring){
	int rc;
	if((rc = recv(hSocket,Requete,maxstring,0)) == -1)
		printf("Erreur sur le recv de la socket %d\n",errno);
		
	return rc;		
}

struct in_addr getIpAdresse()
{
	struct hostent *infosHost;
	struct in_addr AdresseIP;

	char* host;
	if((host = getProperty("host-name")) == NULL){
		printf("Err");
		exit(1);
	}
	
	if((infosHost = gethostbyname(host)) == 0){
		free(host);
		printf("Error with host name");
		exit(1);
	}
	else printf("Acquisition infos Host OK\n");

	free(host);
	memcpy(&AdresseIP,infosHost->h_addr,infosHost->h_length);
	
	return AdresseIP;
}

char * getProperty (const char* prop){
	FILE* pFile;
	char *ret = NULL, *buff, *tok;

	buff = malloc(sizeof(char) * MAXLINE + 1);

	if((pFile = fopen(PROP, "r")) == NULL){
		printf("Properties file not found\n");
		return NULL;
	}

	while(!feof(pFile) && !ret){
		fgets(buff, MAXLINE, pFile);
		tok = strtok(buff, "=");
		if(!strcmp(tok, prop)){
			tok = strtok(NULL, "\n");
			ret = malloc(sizeof(char) * strlen(tok) + 1);
			strcpy(ret, tok);
		}
	}

	free(buff);
	fclose(pFile);

	return ret;
}
