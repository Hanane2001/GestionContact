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
    if(c->nom[strlen(c->nom)-1]=='\n'){
        c->nom[strlen(c->nom)-1]='\0';
    }
    printf("\nEntrez l'email:");
    fgets(c->email,(a+1),stdin);
    if(c->email[strlen(c->email)-1]=='\n'){
        c->email[strlen(c->email)-1]='\0';
    }
    printf("\nEntrez le tele:");
    //fgets(c->tele,11,stdin);
    scanf("%s",c->tele);
}

void Ajouter(Contact *c, int n){
    int i;
    for(i=0;i<n;i++){
        printf("le contact %d; \n",i);
        AjouterCont(&c[i]);
    }
}

//Afficher Un Contact
/*void AfficheCont(Contact *c){
    printf("\nNom:");
    fputs(c->nom,stdout);
    printf("\nTele:");
    fputs(c->tele,stdout);
    printf("\nEmail:");
    fputs(c->email,stdout);
}*/
void AfficheCont(Contact *c){
    printf("\nNom:%s",c->nom);
    printf("\nTele:%s",c->tele);
    printf("\nEmail:%s",c->email);
}

void Afficher(Contact *c, int n){
    int i;
    for(i=0;i<n;i++){
        printf("Contact %d:\n",i);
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
    free(c->email);
    c->email=malloc((a+1)*sizeof(char));
    printf("\nEntrez le new tele:");
    //fgets(c->tele,11,stdin);
    scanf("%s",c->tele);
    printf("\nEntrez le new email:");
    fgets(c->email,a+1,stdin);
    if(c->email[strlen(c->email)-1]=='\n'){
        c->email[strlen(c->email)-1]='\0';
    }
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
    //Contact tmp;
    if(Recherche(c,*n,nom,&ind)==1){
        for(i=ind;i<*n;i++){
            c[i]=c[i+1];
        }
        (*n)--;
    }
    else{
        printf("Erreur: le contact n'est pas existe");
    }
}

int main(){
    int n;
    Contact *c;
    printf("Entrez le nombre des element:");
    scanf("%d",&n);
    c=malloc(n*sizeof(Contact));
    Ajouter(c,n);
    Afficher(c,n);
    free(c);
    return 0;
}