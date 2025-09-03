#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//Système de Gestion de Contacts
/*
Créer un programme en C pour gérer un carnet de contacts. Le programme doit permettre à 
l'utilisateur d'ajouter, de rechercher, de modifier, de supprimer et 
d'afficher des contacts. Chaque contact doit contenir un nom, un numéro de téléphone et une adresse e-mail.*/

typedef struct{
    char *nom;
    char tele[11];
    char *email;
}Contact;

//Supprimer le '\n'
void suppRetour(char *c){
    if(c[strlen(c)-1]=='\n'){
        c[strlen(c)-1]='\0';
    }
}

//Ajouter un Contact
void AjouterCont(Contact *c){
    int n,a;
    printf("Entrez nombre de caractere de nom:");
    scanf("%d",&n);
    getchar();
    printf("Entrez nombre de caractere d'email:");
    scanf("%d",&a);
    getchar();
    c->nom=malloc((n+1)*sizeof(char));
    c->email=malloc((a+1)*sizeof(char));
    printf("Entrez le nom:");
    fgets(c->nom,(n+1),stdin);
    suppRetour(c->nom);
    printf("Entrez le tele:");
    //fgets(c->tele,sizeof(c->tele),stdin);
    //suppRetour(c->tele);
    scanf("%10s",c->tele);
    getchar();
    printf("Entrez l'email:");
    fgets(c->email,(a+1),stdin);
    suppRetour(c->email);
}

void Ajouter(Contact *c, int n){
    int i;
    for(i=0;i<n;i++){
        printf("le contact %d; \n",i);
        AjouterCont(&c[i]);
    }
}

//Ajout dans Tableau
void AjoutC(Contact **c, int *n){
    int i;
    Contact *tmp=realloc(*c,(*n+1)*sizeof(Contact));
    *c=tmp;
    AjouterCont(&(*c)[(*n)++]);
}

//Afficher un contact
void AfficheCont(Contact *c){
    printf("\nNom:%s",c->nom);
    printf("\nTele:%s",c->tele);
    printf("\nEmail:%s",c->email);
}

void Afficher(Contact *c, int n){
    int i;
    for(i=0;i<n;i++){
        printf("\nContact %d:\n",i);
        AfficheCont(&c[i]);
    }
}

//Recherche
int Recherche(Contact *c, int n, char *nom, int *j){
    int i;
    for(i=0;i<n;i++){
        if(strcmp(c[i].nom,nom)==0){
            *j=i;
            return 1;
        }
    }
    return 0;
}

//Echange les informations
void Echange(Contact *c){
    int a;
    printf("Entrez les nouvelle Info:");
    printf("\nEntrez nombre de caractere de new email:");
    scanf("%d",&a);
    getchar();
    free(c->email);
    c->email=malloc((a+1)*sizeof(char));
    printf("Entrez le new tele:");
    //fgets(c->tele,sizeof(c->tele),stdin);
    //suppRetour(c->tele);
    scanf("%10s",c->tele);
    getchar();
    printf("\nEntrez le new email:");
    fgets(c->email,a+1,stdin);
    suppRetour(c->email);
}

//Modifier Un Contact
void MiseAJour(Contact *c, int n, char *nom){
    int indice;
    if(Recherche(c,n,nom,&indice)==1){
        Echange(&c[indice]);
    }
    else{
        printf("Erreur: le contact n'est pas existe");
    }
}

//Supprimer un Contact
void Supp(Contact *c, int *n, char *nom){
    int ind,i;
    if(Recherche(c,*n,nom,&ind)==1){
        free(c[ind].nom);
        free(c[ind].email);
        for(i=ind;i<*n-1;i++){
            c[i]=c[i+1];
        }
        (*n)--;
    }
    else{
        printf("Erreur: le contact n'est pas existe");
    }
}

int main() {
    int n, choix;
    Contact *c;
    char *bu;
    int len, j;
    printf("Entrez le nombre de contacts: ");
    scanf("%d", &n);
    getchar();
    c = malloc(n*sizeof(Contact));
    Ajouter(c, n);
    while (1) {
        printf("\n======Info======\n");
        printf("1 pour ajouter un nouveau contact\n");
        printf("2 pour modifier un contact\n");
        printf("3 pour supprimer un contact\n");
        printf("4 pour rechercher un contact\n");
        printf("5 pour afficher tous les contacts\n");
        printf("0 pour quitter\n");
        printf("Entrez ton choix: ");
        scanf("%d", &choix);
        getchar();
        switch (choix) {
            case 1:
                AjoutC(&c,&n);
                break;
            case 2:
                printf("Nombre de caracteres du nom qui modifie: ");
                scanf("%d", &len);
                getchar();
                bu=malloc((len+1)*sizeof(char));
                printf("Entrez le nom: ");
                fgets(bu,len+1,stdin);
                suppRetour(bu);
                MiseAJour(c,n,bu);
                break;
            case 3:
                printf("Nombre de caracteres du nom qui supp: ");
                scanf("%d", &len);
                getchar();
                bu=malloc((len+1)*sizeof(char));
                printf("Entrez le nom: ");
                fgets(bu,len+1,stdin);
                suppRetour(bu);
                Supp(c,&n,bu);
                break;
            case 4:
                printf("Nombre de caracteres du nom qui recherche: ");
                scanf("%d", &len);
                getchar();
                bu=malloc((len+1)*sizeof(char));
                printf("Entrez le nom: ");
                fgets(bu,len+1,stdin);
                suppRetour(bu);
                if(Recherche(c,n,bu,&j)){
                    printf("\nContact existe:\n");
                    AfficheCont(&c[j]);
                }else{
                    printf("Contact n'est pas existe\n");
                }
                break;
            case 5:
                Afficher(c,n);
                break;
            case 0:
                printf("Merci pour utiliser le prog\n");
                for(int i=0; i<n;i++){
                    free(c[i].nom);
                    free(c[i].email);
                }
                free(c);
                return 0;
            default:
                printf("choix n'est pas correct\n");
        }
    }
    return 0;
}
