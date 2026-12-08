#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

/**********************************************************************
** Configuration
**********************************************************************/
#define N 5              
#define PENSE 0          
#define RIPAILLE 1       


int etat[N];


pthread_mutex_t mutex     = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t  condition = PTHREAD_COND_INITIALIZER;

void* philosophe (void* arg) {
    int id = *(int*)arg;           
    free(arg);                     
    int gauche = (id + N - 1) % N;
    
    int droite = (id + 1) % N;

    while(1) {
        
        printf("Philosophe %d pense...\n", id);
        sleep( 2); 

        pthread_mutex_lock(&mutex);

        
        while (etat[gauche] == RIPAILLE || etat[droite] == RIPAILLE) {
            
            pthread_cond_wait(&condition, &mutex);
        }

        etat[id] = RIPAILLE;
        
        printf("Philosophe %d prend les fourchettes (gauche=%d, droite=%d)\n", id, gauche, droite);
        printf("Philosophe %d commence a MANGER (miam)\n", id);

        pthread_mutex_unlock(&mutex);
        sleep(2); 
        pthread_mutex_lock(&mutex);
        printf("Philosophe %d repose les fourchettes\n", id);
        etat[id] = PENSE; 

        pthread_cond_broadcast(&condition);

        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main (void) {
    pthread_t thread_ids[N];

    
    for(int i=0; i<N; i++) {
        etat[i] = PENSE;
    }

    printf("--- Debut du diner des %d philosophes ---\n", N);

    
    for(int i=0; i<N; i++) {
        
        
        int* id = malloc(sizeof(int));
        *id = i;
        if (pthread_create(&thread_ids[i], NULL, philosophe, id) != 0) {
            perror("Erreur creation thread");
            exit(1);
        }
    }

    
    for(int i=0; i<N; i++) {
        pthread_join(thread_ids[i], NULL);
    }

    return 0;
}