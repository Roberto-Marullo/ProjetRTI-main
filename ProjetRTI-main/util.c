#include "util.h"

int loginAccept(char *username, char *password)
{
	FILE* fp = fopen("data.csv","r");
	
	if(!fp)
		printf("can't open file !\n"); 
	else
	{	
		char buffer[100];
		while(fgets(buffer,100,fp))
		{
			char * value = strtok(buffer,";");
			while(value != NULL)
			{
				if(strcmp(value,username) == 0)
				{
					value = strtok(NULL,";");
					
					if(strcmp(value,password) == 0)
					{
						return 1;
					}
					value = strtok(NULL,";");
				}
				else
					value = strtok(NULL,";");
			}
		}
	}
	
	return -1;
}

char ReadChar()
{
	char Tampon[80];
	fflush(stdin);
	fgets(Tampon,sizeof Tampon, stdin);
	return Tampon[0];
}

int lireAction(FILE* fp, struct STUMP *msg)
{
    struct Commande com;
    if(!fp)
    {
        printf("can't open file !\n");
        return ERREUR_FICHIER_OUVERTURE;
    }

    if(fscanf(fp,"%d;%d;%d;%s;\n",&com.idCommande,&com.typeAction,&com.idMateriel,com.date) == EOF)
    {
       return 0;
    }
    msg->u.commande = com;
    printf("id commande = %d\n",msg->u.commande.idCommande);
    return 1;
}

int ajouteCommande(struct Commande commande, const char* filename){
    FILE *fichier;
    char separateur[2];
    separateur[0] = ';';
    separateur[1] = '\0';
    int typeAction;
    int idcommande;
    int idmateriel;
    char date[11];


    if ((fichier = fopen(filename, "a+")) == NULL) {
        perror("(lireConf) erreur ouverture de fichier : ");
        return 0;
    }
    else
    {
        //idcommande = lireAction();
        idcommande = recuperationID(filename);
        printf("%d\n",idcommande);
        commande.idCommande = idcommande+1;
        printf("commande id %d \n", commande.idCommande);




        fprintf(fichier,"%d;%d;%d;%s;\n",commande.idCommande,commande.typeAction,commande.idMateriel,commande.date);

        fclose(fichier);
    }
    return 1;
}


int AjouteMateriel(struct Materiel materiel, const char* filename){
    FILE *fichier;
    char separateur[2];
    separateur[0] = ';';
    separateur[1] = '\0';
    if ((fichier = fopen(filename, "a+")) == NULL) {
        perror("(lireConf) erreur ouverture de fichier : ");
        return 0;
    }
    else
    {
        materiel.idmateriel = recuperationID(filename) + 1 ;
        fprintf(fichier,"%d;%s;%s;%d;",materiel.idmateriel,materiel.nom, materiel.marque, materiel.prix);
        for(int i=0;i<20;i++){
            fprintf(fichier,"%s;",materiel.assessoire[i]);
        }
        fprintf(fichier,"\n");
        fclose(fichier);
    }
}


int recuperationID(const char* filename){
    FILE *fichier;
    char separateur[2];
    separateur[0] = ';';
    separateur[1] = '\0';
    char buffer[100];
    char *value;
    int id = 0 ;
    if ((fichier = fopen(filename, "r")) == NULL) {
        perror("(lireConf) erreur ouverture de fichier : ");
        return 0;
    }
    else
    {
        while(fgets(buffer,100,fichier)) {
            value = strtok(buffer, ";");

            if(value != NULL) {
                if(atoi(value)>id)
                {
                    id = atoi(value);
                }

            }
        }
        fclose(fichier);
        return id;
    }
}



int rechercheid( int id, const char* filename){
    FILE *fichier;
    char separateur[2];
    separateur[0] = ';';
    separateur[1] = '\0';
    char buffer[100];
    char *value;
    int i = 0 ;

    if ((fichier = fopen(filename, "r")) == NULL) {
        perror("(lireConf) erreur ouverture de fichier : ");
        return 0;
    }
    else
    {
        while(fgets(buffer,100,fichier)) {
            value = strtok(buffer, ";");
            i++;
            if(value != NULL) {
                if(atoi(value)== id)
                {
                    return i;
                }


            }
        }
        fclose(fichier);
        return 0;
    }
}


int reecriture(const char* filename, int id){
    int MAXLENGTH = 512;
    char buffer[MAXLENGTH];
    FILE *fp;
    FILE *fpCopy;
    int result;
    int i = 1;



    if ((fp = fopen(filename, "r")) == NULL) {
        perror("erreur ouverture de fichier : ");
        return 0;
    }

    if ((fpCopy = fopen("../copy.txt", "w")) == NULL) {
        perror("erreur ouverture de fichier en ecriture : ");
        return 0;
    }

    int idRech = rechercheid(id,filename);
    if(idRech == 0 )
    {
        return ERREUR_FICHIER_ID_NON_PRESENT;
    }

    fgets(buffer,MAXLENGTH,fp);
    while (i < idRech && buffer != NULL)
    {
        fprintf(fpCopy,"%s",buffer);
        fflush(fpCopy);
        fgets(buffer,MAXLENGTH,fp);
        i++;
    }

    while (fgets(buffer,MAXLENGTH,fp))
    {
        fprintf(fpCopy,"%s",buffer);
        fflush(fpCopy);
    }

    close(fp);
    close(fpCopy);

    result = remove(filename);
    if(result == 0)
    {
        result = rename("../copy.txt", filename);
        if (result == 0) {
            printf("The file is renamed successfully.");
            return idRech;
        }
        else
        {
            return ERREUR_FICHIER_RENOMAGE;
            printf("The file could not be renamed.");
        }
    }
    else
    {
        return ERREUR_FICHIER_RENOMAGE;
    }

}






