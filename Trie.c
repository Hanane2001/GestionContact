#include<stdio.h>
#include<stdlib.h>


//Saisie Tableau
void Saisie(int *t, int n){
    int i;
    printf("Entrez les elements du tableau: \n");
    for (i=0;i<n;i++){
        printf("t[%d]= ", i);
        scanf("%d", &t[i]);
    }
}

//Afficher les elements du tableau
void Afficher(int *t, int n){
    int i;
    printf("Afficher les elements du tableau: \n");
    for (i=0;i<n;i++){
        printf("t[%d]=%d \n", i, t[i]);
    }
}

//Echange
void EchangeV(int *a, int *b){
    int tmp;
    tmp=*a;
    *a=*b;
    *b=tmp;
}

//Trie Simple
void tri_simple(int *t, int n){
    int tmp;
    int i;
    for(i=0;i<n-1;i++){
        if(t[i]>t[i+1]){
            EchangeV(&t[i],&t[i+1]);
        }
    }
}

//Trie Bulle
void tri_bulle(int *t, int n){
    int i,test=0;
    do{
        test=0;
        for(i=0;i<n-1;i++){
            if(t[i]>t[i+1]){
                EchangeV(&t[i],&t[i+1]);
                test=1;
            }
        }
    }while(test==1);
}

//Decaler
void Decaler(int *t, int deb, int fin) {
    int k;
    for(k=fin;k>deb;k--){
        t[k]=t[k-1];
    }
}

// Tri par Insertion
/*
i = 1 : 	6	"5"	3	1	8	7	2	4   ⟶ 	5	6	3	1	8	7	2	4
i = 2 : 	5	6	"3"	1	8	7	2	4   ⟶ 	3	5	6	1	8	7	2	4
i = 3 : 	3	5	6	"1"	8	7	2	4   ⟶ 	1	3	5	6	8	7	2	4
i = 4 : 	1	3	5	6	"8"	7	2	4   ⟶ 	1	3	5	6	8	7	2	4
i = 5 : 	1	3	5	6	8	"7"	2	4   ⟶ 	1	3	5	6	7	8	2	4
i = 6 : 	1	3	5	6	7	8	"2"	4   ⟶ 	1	2	3	5	6	7	8	4
i = 7 : 	1	2	3	5	6	7	8	"4"   ⟶ 	1	2	3	4	5	6	7	8
*/

void tri_insertion(int *t, int n){
    int x,i,j;
    int tst=0;
    for(i=1;i<n;i++){
        x=t[i];
        j=i-1;
        while(j>=0 && t[j]>x){
            t[j+1]=t[j];
            j--;
        } 
        t[j+1]=x;      
    }
}

//Tri par Sélection
/*
Imaginons que tu as ce tableau à trier en ordre croissant :[7, 3, 9, 1, 5]

Étape 1 :
Chercher le plus petit élément → c’est 1
L’échanger avec le premier élément → 7
Résultat : [1, 3, 9, 7, 5]

Étape 2 :
Chercher le plus petit dans le reste ([3, 9, 7, 5]) → c’est 3
Échanger avec 3 (pas de changement ici)
Résultat : [1, 3, 9, 7, 5]
*/
// int min(int a, int b){
//     return a<b?a:b;
// }

int minTab(int *t, int deb, int n, int *indice){
    int m=t[deb];
    int i;
    *indice=deb;
    //int indice;
    for(i=deb+1;i<n;i++){
        if(t[i]<m){
            m=t[i];
            *indice=i;
        }
    }
    return m;
}

void tri_selection(int *t, int n){
    int i,j;
    int m;
    for(i=0;i<n-1;i++){
        m=minTab(t,i,n,&j);
        if(j!=i){
           EchangeV(&t[j],&t[i]); 
        }
    }
}

//Deplacer a gauche

//Deplacer a droite

// Tri Rapide
/*
Supposons qu'on veut trier ce tableau :[8, 3, 1, 7, 0, 10, 2]
Pivot choisi : 2
Partition :

À gauche de 2 : [1, 0]
À droite de 2 : [8, 3, 7, 10]
→ Résultat après partition : [1, 0, 2, 8, 3, 7, 10]

On trie récursivement [1, 0] et [8, 3, 7, 10]
[1, 0] devient [0, 1]
[8, 3, 7, 10] devient [3, 7, 8, 10]

Résultat final : [0, 1, 2, 3, 7, 8, 10]
*/
void tri_rapide_rec(int *t, int deb, int fin){
    int pivot; 
    int i,j;
    int pi;
    if(deb<fin){
        pivot=t[fin];
        i=deb-1;
        for(j=deb;j<fin;j++){
            if(t[j]<=pivot){
                i++;
                EchangeV(&t[i], &t[j]);
            }
        }
        EchangeV(&t[i+1], &t[fin]);
        pi=i+1;
        tri_rapide_rec(t, deb, pi-1);
        tri_rapide_rec(t, pi+1, fin);
    }
}

void tri_rapide(int *t, int n){
    tri_rapide_rec(t,0,n-1);
}

//Tri Fusion 
// Tri Fusion avec tableau temporaire s
void tri_fusion(int *t, int n, int *s, int m){
    int i, j, k;
    int mid;
    if(n<2){
        return; 
    }
    mid=n/2;
    tri_fusion(t,mid,s,m);
    tri_fusion(t+mid,n-mid,s,m);
    i=0; 
    j=mid; 
    k=0;
    while(i<mid && j<n){
        if(t[i]<=t[j]){
            s[k++]=t[i++];
        }else{
            s[k++]=t[j++];
        }
    }
    while(i<mid){
        s[k++]=t[i++];
    }
    while(j<n){
        s[k++]=t[j++];
    }
    for(i=0;i<n;i++){
        t[i]=s[i];
    }
}


//Tri Par Comptage
void tri_comptage(int *t, int n){
    int i;
    int idx=0,j;
    int *count;
    int max=t[0];
    for(i=1;i<n;i++){
        if(t[i]>max){
            max=t[i];
        }
    }
    count=calloc(max+1,sizeof(int));
    for(i=0;i<n;i++){
        count[t[i]]++;
    }
    for(i=0;i<=max;i++){
        for(j=0;j<count[i];j++){
            t[idx++]=i;
        }
    }
    free(count);
}

// Tri et Recherche de Sous-tableau
void tri_rech_Stab(int *t, int n){
    tri_bulle(t,n);
    int x,i,ex=0;
    printf("Entrez l'element a recherche: ");
    scanf("%d",&x);
    for(i=0;i<n;i++){
        if(t[i]==x){
            ex=1; 
            break;
        }
    }
    if(ex){
        printf("Element %d existe\n",x);
    }else{
        printf("Element %d n'est pas existe\n",x);
    }
}

int main(){
    int taille, i;
    int *tab;
    int choix;

    printf("Entrez la taille du tableau : ");
    scanf("%d", &taille);

    tab=malloc(taille*sizeof(int));

    Saisie(tab,taille);
    printf("Tableau Avant trie : ");
    Afficher(tab,taille);

    printf("============Menu==============\n");
    printf("\n1 pour tri simple");
    printf("\n2 pour tri par Bulle");
    printf("\n3 pour tri par insertion");
    printf("\n4 pour tri par selection");
    printf("\n5 pour tri par rapide");
    printf("\n6 pour tri par fusion");
    printf("\n7 pour tri par comptage");
    printf("\n8 pour tri et recherche de s-tableau");
    
    printf("\nEntrez ton choix: ");
    scanf("%d",&choix);

    printf("Tableau Apres trie : ");

    switch (choix)
    {
        case 1:
            printf("\n=========trie simple===============\n");
            tri_simple(tab, taille);
            Afficher(tab,taille);
            break;
        case 2:
            printf("\n=========trie bulle===============\n");
            tri_bulle(tab, taille);
            Afficher(tab,taille);
            break;
        case 3:
            printf("\n=========trie insertion===============\n");
            tri_insertion(tab, taille);
            Afficher(tab,taille);
            break;
        case 4:
            printf("\n=========trie selection===============\n");
            tri_selection(tab, taille);
            Afficher(tab,taille);
            break;
        case 5:
            printf("\n=========trie rapide===============\n");
            tri_rapide(tab, taille);
            Afficher(tab,taille);
            break;
        case 6:
            printf("\n=========trie fusion===============\n");
            int *s=malloc(taille*sizeof(int));
            //Saisie(tab,taille);
            tri_fusion(tab, taille, s, taille);
            free(s);
            Afficher(tab,taille);
            break;
        case 7:
            printf("\n=========trie comptage===============\n");
            tri_comptage(tab, taille);
            Afficher(tab,taille);
            break;
        case 8:
            printf("\n=========trie et recherche de s-tableau===============\n");
            tri_rech_Stab(tab, taille);
            Afficher(tab,taille);
            break;
        default:
            printf("Merci!!!");
    }
    free(tab);
    return 0;
}