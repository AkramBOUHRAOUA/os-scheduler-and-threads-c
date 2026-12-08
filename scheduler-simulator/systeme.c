
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <time.h>

#include "cpu.h"
#include "asm.h"
#include "systeme.h"


/**********************************************************
** Structures de données de l'ordonnanceur (représentation
** d'un ensemble de threads).
**
** SUIVEZ L'ORDRE DES QUESTIONS DU SUJET DE TP.
***********************************************************/

#define MAX_THREADS  (20)   /* nb maximum de threads    */

typedef enum {
    EMPTY =   0,            /* thread non-prêt          */
    READY =   1,            /* thread prêt              */
    SLEEP =   2,            /* thread endormi           */
    GETCHAR = 3,            /* thread en attente de caractère */
} STATE;                    /* État d'un thread         */

typedef struct {
    PSW    cpu;             /* mot d'état du processeur */
    STATE  state;           /* état du thread           */
    time_t wakeup_time;    /* heure de réveil          */
} PCB;                      /* Un Process Control Block */

PCB thread[MAX_THREADS];    /* table des threads        */

PSW idle;

int current_thread = -1;    /* nu du thread courant     */

char buffer = '\0';        /* tampon clavier           */


/**********************************************************
** Ajouter une entrée dans le tableau des threads.
**
** 1) trouver une case libre dans le tableau (EMPTY).
** 2) préparer cette case avec le PSW et l'état READY.
**
** SUIVEZ L'ORDRE DES QUESTIONS DU SUJET DE TP.
***********************************************************/

void new_thread(PSW cpu) {
    // cpu = PSW du père au moment du sysc,
    // PC pointe déjà sur l'instruction SUIVANTE.

    // 1) Chercher une case libre
    int idx = -1;
    for (int i = 0; i < MAX_THREADS; i++) {
        if (thread[i].state == EMPTY) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("[NEW_THREAD] Pas de place pour un nouveau thread.\n");
        return;
    }

    // 2) Préparer le PSW du fils
    thread[idx].cpu = cpu;       // copie du PSW
    thread[idx].cpu.AC = 0;      // fils : AC = 0
    thread[idx].state = READY;

    printf("[NEW_THREAD] Création du thread %d\n", idx);
}



/**********************************************************
** Tuer un thread
**
** SUIVEZ L'ORDRE DES QUESTIONS DU SUJET DE TP.
***********************************************************/

void kill_thread(int p) {
    thread[p].state= EMPTY;
    
    int active_threads = 0;
    for (int i = 0; i < MAX_THREADS; i++) {
        if (thread[i].state == READY) {
            active_threads++;
        }
    }

    if (active_threads == 0) {
        printf("Plus de threads actifs. Arrêt du simulateur.\n");
        exit(EXIT_SUCCESS);
    }

    printf("Il reste %d thread(s) actif(s).\n", active_threads);
}



/**********************************************************
** Réveiller les threads endormis.
**
** SUIVEZ L'ORDRE DES QUESTIONS DU SUJET DE TP.
***********************************************************/

void wakeup(void) {
    time_t now = time(NULL);

    for (int i = 0; i < MAX_THREADS; i++) {
        if (thread[i].state == GETCHAR && thread[i].wakeup_time <= now) {
            printf("[GETCHAR TIMEOUT] Thread %d tué faute de caractère.\n", i);
            kill_thread(i);
        }
        else if (thread[i].state == SLEEP && thread[i].wakeup_time <= now) {
            thread[i].state = READY;
            printf("[WAKEUP] Réveil du thread %d.\n", i);
        }
    }
}



/**********************************************************
** Ordonnancer l'exécution des threads.
**
** SUIVEZ L'ORDRE DES QUESTIONS DU SUJET DE TP.
***********************************************************/

PSW scheduler(PSW cpu) {
    // 1) Sauvegarder le thread courant si il existe
    if (current_thread >= 0 && thread[current_thread].state == READY) {
        thread[current_thread].cpu = cpu;
    }
    int ready_threads = 0;
    for (int i = 0; i < MAX_THREADS; i++) {
        if (thread[i].state == READY) {
            ready_threads++;
            break;
        }
    }
    if (ready_threads == 0) {
        printf("Aucun thread prêt. Exécution du thread idle.\n");
        return idle;
    }

    do {
        current_thread = (current_thread + 1) % MAX_THREADS;
    } while (thread[current_thread].state != READY);

    
    wakeup();

    // 3) Rendre le PSW du thread choisi
    return thread[current_thread].cpu;
}


/**********************************************************
** Démarrage du système (création d'un code)
***********************************************************/

PSW system_init(void) {
    printf("Booting\n");
    
    /*** création d'un code P1 ***/
    
    
    PSW cpu = { .PC = 20 };
    assemble(cpu.PC, "prog1.asm");
    
    thread[0].cpu = cpu;
    thread[0].state = READY;
    current_thread = 0;

    idle.PC = 120;
    assemble_string(idle.PC, "loop: jump loop");

    
    return cpu;
}


/**********************************************************
** Traitement des appels au système
**
** SUIVEZ L'ORDRE DES QUESTIONS DU SUJET DE TP.
***********************************************************/

enum {
    SYSC_EXIT       = 100,   // fin du thread courant
    SYSC_PUTI       = 200,   // afficher le contenu de AC
    SYSC_NEW_THREAD = 300,   // créer un nouveau thread
    SYSC_SLEEP      = 400,   // endormir le thread courant
    SYSC_GETCHAR    = 500,   // lire un caractère au clavier
};


PSW sysc_exit(PSW cpu) {
    kill_thread(current_thread);
    cpu = scheduler(cpu);
    return cpu;
}


PSW sysc_puti(PSW cpu) {
    printf("Valeur dans AC: %d\n", cpu.AC);
    return cpu;
}


PSW sysc_putc(PSW cpu) {
    printf("Caractère dans AC: %c\n", (char)(cpu.AC));
    return cpu;
}


PSW sysc_new_thread(PSW cpu) {
    // Crée le fils (PSW copie de cpu, mais AC=0 dans new_thread)
    new_thread(cpu);

    // Dans le père : AC > 0 pour le distinguer
    cpu.AC = 1;

    return cpu;
}



PSW sysc_sleep(PSW cpu) {
    // Endormir le thread courant
    thread[current_thread].state = SLEEP;
    thread[current_thread].wakeup_time = time(NULL) + cpu.AC;

    printf("[SLEEP] Thread %d endormi pour %d secondes.\n", current_thread, cpu.AC);

    return scheduler(cpu);
}




/**********************************************************
** Appel système GETCHAR
**
** SUIVEZ L'ORDRE DES QUESTIONS DU SUJET DE TP.
***********************************************************/


PSW sysc_getchar(PSW cpu) {

    // Si un caractère est disponible dans le buffer
    if (buffer != '\0') {
        cpu.AC = buffer;
        buffer = '\0';
        return cpu;
    }

    // Sinon → endormir en attente de clavier
    thread[current_thread].state = GETCHAR;
    thread[current_thread].wakeup_time = time(NULL) + 4;  // Bonus : timeout 10s

    printf("[GETCHAR] Thread %d endormi en attente de caractère.\n", current_thread);

    return scheduler(cpu);
}



/**********************************************************
** Traitement des interruptions clavier
**
** 1) Chercher un thread dans l'état GETCHAR, lui
**    affecter le caractère et le réveiller.
** 2) Sinon, placer le caractère dans le tampon.
**
** SUIVEZ L'ORDRE DES QUESTIONS DU SUJET DE TP.
***********************************************************/

void keyboard_event(WORD theChar) {

    // 1) Chercher un thread en attente GETCHAR
    for (int i = 0; i < MAX_THREADS; i++) {
        if (thread[i].state == GETCHAR) {
            thread[i].cpu.AC = theChar;
            thread[i].state = READY;
            printf("[KEYBOARD] Le thread %d reçoit '%c'\n", i, theChar);
            return;
        }
    }

    // 2) Sinon → mettre dans buffer si vide
    if (buffer == '\0') {
        buffer = theChar;
        printf("[KEYBOARD] Stockage du caractère '%c' dans le buffer\n", theChar);
    }
}



/**********************************************************
** Traitement des appels au système.
**
** SUIVEZ L'ORDRE DES QUESTIONS DU SUJET DE TP.
***********************************************************/

static PSW system_call(PSW cpu) {
    // suivant l'argument de sysc ARG
    switch (cpu.RI.arg) {
        case SYSC_EXIT:
            cpu = sysc_exit(cpu);
            break;
        
        case SYSC_PUTI:
            cpu = sysc_puti(cpu);
            break;
        case SYSC_NEW_THREAD:
            cpu = sysc_new_thread(cpu);
            break;
        case SYSC_SLEEP:
            cpu = sysc_sleep(cpu);
            break;
        case SYSC_GETCHAR:
            cpu = sysc_getchar(cpu);
            break;
        default:
            printf("Appel système inconnu %d\n", cpu.RI.arg);
            break;
    }
    return cpu;
}


/**********************************************************
** Traitement des interruptions par le système (mode système)
***********************************************************/

PSW process_interrupt(PSW cpu) {
    switch (cpu.IN) {
        case INT_SEGV:
            printf("%d\n", INT_SEGV );
            exit(EXIT_FAILURE);
            break;
        case INT_INST:
            printf("%d\n", INT_INST);
            exit(EXIT_FAILURE);
            break;
        case INT_TRACE:
            printf("%d\n", INT_TRACE);
            dump_cpu(cpu); 
            sleep(1);
            cpu = scheduler(cpu);
            break;
        case INT_SYSC:
            printf("%d\n", INT_SYSC);
            cpu = system_call(cpu);
            break;
        case INT_KEYBOARD:
            printf("%d\n", INT_KEYBOARD);
            keyboard_event(cpu.IO);
            break;
        
        default:
            break;
    }
    return cpu;
}
