#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
int counter=0; sem_t semaphore;
void *increment(void *a){ sem_wait(&semaphore); counter++; sem_post(&semaphore); return NULL; }
int main(){ pthread_t t[10]; sem_init(&semaphore,0,1); for(int i=0;i<10;i++) pthread_create(&t[i],NULL,increment,NULL); for(int i=0;i<10;i++) pthread_join(t[i],NULL); printf("Final Counter = %d\n",counter); sem_destroy(&semaphore); }