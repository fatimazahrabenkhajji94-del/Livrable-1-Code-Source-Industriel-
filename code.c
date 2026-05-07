#include <stdio.h>
#include <stdlib.h>
#include <math.h>
struct Drone
{
    int id;
    float x;
    float y;
    float z;
};
float distance(float x1,float y1,float z1,float x2,float y2,float z2){
    float dx= x2-x1;
    float dy=y2-y1;
    float dz=z2-z1;
    return dx*dx + dy*dy + dz*dz;
}
void echanger(struct Drone *a,struct Drone *b){
    if(a==NULL || b==NULL){
        return;
    }
    struct Drone cle=*a;
    *a=*b;
    *b=cle;
}
void tri_rapide(struct Drone *first,int size){
    if (size<=1)
    {
        return;
    }
    struct Drone *pivot=first+(size-1);
    float val_pivot=pivot->x;
    int i=-1;
    for (int j=0;j<size-1;j++) {
        struct Drone *actuel=first+j;
        if(actuel->x <= val_pivot){
            i++;
            echanger(first+i,actuel);
        }
    }
    echanger(first+i+1,pivot);
    int pos_pivot=i+1;
    tri_rapide(first,pos_pivot);
    tri_rapide(first+pos_pivot+1,size-pos_pivot-1);
}
void trouver_paire_minimale(struct Drone *tab,int n,int *id_a,int *id_b,float *dist_min){
    if (tab==NULL || n<2){
        return;
    }
    *dist_min=-1;
    *id_a=-1;
    *id_b=-1;
    int voisins=10;
    if(voisins>n){
        voisins=n;
    }
    for (int i=0;i<n-1;i++) {
        int last=i+voisins;
        if (last>n){
            last=n;
        }
        for (int j=i+1;j<last;j++){
            struct Drone *di=tab+i;
            struct Drone *dj=tab+j;
            float dx=di->x - dj->x;
            float dy=di->y - dj->y;
            float dz=di->z - dj->z;
            float d=dx*dx+dy*dy+dz*dz;
            if(*dist_min<0 || d<*dist_min){
            *dist_min=d;
            *id_a=di->id;
            *id_b=dj->id;
            }
        }
    }    
    if (*dist_min>=0){
        *dist_min=sqrtf(*dist_min);
    }
}
int main(){
    int N=10000;
    struct Drone *tab=(struct Drone*)malloc(N*sizeof(struct Drone));
    if(tab==NULL){
        printf("Erreur");
        return 1;
    }
    for(int i=0;i<N;i++){
        (*(tab+i)).x=(float)(rand() % 10000);
        (*(tab+i)).y=(float)(rand() % 10000);
        (*(tab+i)).z=(float)(rand() % 10000);
        (*(tab+i)).id=i;
    }
    tri_rapide(tab,N);
    int id_a,id_b;
    float dist_min;
    trouver_paire_minimale(tab,N,&id_a,&id_b,&dist_min);
    printf("les deux drones les plus proches:Drones %d <--> %d",id_a,id_b);
    printf("la distance minimale est: %f metres",dist_min);
    free(tab);
    tab=NULL;
    return 0;
}
