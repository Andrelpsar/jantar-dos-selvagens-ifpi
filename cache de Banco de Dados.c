#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>
#define N 4 // número de selvagens
#define M 5 // capacidade do caldeirão (porções)
/* Semáforos */
sem_t mutex; // exclusão mútua sobre o caldeirão
sem_t emptyPot; // acorda o cozinheiro (inicial = 0)
sem_t fullPot; // acorda o selvagem (inicial = 0)
int servings = M; // porções atuais no caldeirão
/* ---------- Thread: Selvagem ---------- */
void *savage(void *arg)
{
    int id = *(int *)arg;
    while(1){
        sem_wait(&mutex);
        if (servings == 0)
        {
            /* Caldeirão vazio: acorda o cozinheiro */
            printf("[Selvagem %d] Caldeirão vazio, acordando cozinheiro...\n", id);
            sem_post(&emptyPot);
            /* Dorme até o cozinheiro encher */
            sem_wait(&fullPot);
            servings = M;
        }
        servings--;
        printf("[Selvagem %d] Comeu uma porção (restam %d)\n", id, servings);
        sem_post(&mutex);
        /* "Comer" fora da região crítica */
        usleep(20000 * (100 + rand() % 101)); // simula tempo de refeição
    }
    return NULL;
}
/* while (1)
    {---------- Thread: Cozinheiro ---------- */
void *cook(void *arg)
{
    (void)arg;
    while(1){
        /* Dorme até ser acordado por um selvagem */
        sem_wait(&emptyPot);
        printf("[Cozinheiro] Acordado! Preparando %d porcoes...\n", M);
        usleep(500000); // simula tempo de preparo
        /* Enche o caldeirão e acorda os selvagens */
        sem_post(&fullPot);
        printf("[Cozinheiro] Caldeirao cheio, voltando a dormir.\n");
        //system("clear;");
    }
    return NULL;
}
/* ---------- Main ---------- */
int main(void)
{
    pthread_t savages[N], cook_thread;
    int ids[N];
    /* Inicializa semáforos */
    sem_init(&mutex, 0, 1);
    sem_init(&emptyPot, 0, 0); // cozinheiro dorme
    sem_init(&fullPot, 0, 0); // nenhum selvagem esperando
    /* Cria thread do cozinheiro */
    pthread_create(&cook_thread, NULL, cook, NULL);
    /* Cria threads dos selvagens */
    for (int i = 0; i < N; i++){
        ids[i] = i;
        pthread_create(&savages[i], NULL, savage, &ids[i]);
    }
    /* Espera (programa roda para sempre; Ctrl+C para parar) */
    for (int i = 0; i < N; i++){
        pthread_join(savages[i], NULL);
    }
    pthread_join(cook_thread, NULL);
    /* Limpeza (nunca chega aqui em loop infinito) */
    sem_destroy(&mutex);
    sem_destroy(&emptyPot);
    sem_destroy(&fullPot);
    return 0;
}
