#include<stdio.h>
#include<stdlib.h>

typedef struct{
    char nom[10];
    float prix;
}Produit;

void AjoutPr(Produit *p){
    printf("Entrez le nom de produit: ");
    scanf("%s",p->nom);
    printf("Entrez le prix: ");
    scanf("%f",&p->prix);
}

void Ajouter(Produit *p, int n){
    int i;
    for(i=0;i<n;i++){
        printf("\nProduit %d: \n",i+1);
        AjoutPr(&p[i]);
    }
}

void AffichPr(Produit *p){
    printf("\nLe Nom: %s", p->nom);
    printf("\nLe Prix: %.2f",p->prix);
}

void Afficher(Produit *p, int n){
    int i;
    for(i=0;i<n;i++){
        printf("\nProduit %d: \n",i+1);
        AffichPr(&p[i]);
    }
}

void VenderPr(Produit *p ,int nb){
    float total = 0.00;
    float Rem,PrixR;
    int i;
    for(i= 0;i<nb;i++){
        Rem=i*0.02;
        PrixR=p->prix*(1-Rem);
        total+=PrixR;
    }
    printf("\nMontant total: %.2f DHS\n", total);
}

void Vender(Produit *p, int n){
    int index, nb;
    printf("\nEntrez indice du produit qui acheter 0 vers %d:", n-1);
    scanf("%d", &index);
    if(index<0||index>=n){
        printf("Produit n'existe pas\n");
        return;
    }
    printf("Entrez le nombre des elements qui va acheter: ");
    scanf("%d", &nb);
    VenderPr(&p[index], nb);
}

int main(){
    Produit *p;
    int n;
    printf("Entrez le nombre des produit: ");
    scanf("%d",&n);
    p=malloc(n*sizeof(Produit));
    Ajouter(p,n);
    Afficher(p,n);
    printf("\nLe prix des Produit:");
    Vender(p,n);
    return 0;
}