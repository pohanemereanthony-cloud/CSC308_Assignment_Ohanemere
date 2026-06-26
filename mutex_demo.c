#include <stdio.h>
#include <pthread.h>
int counter=0; pthread_mutex_t mutex;
void *increment(void *arg){ pthread_mutex_lock(&mutex); counter++; pthread_mutex_unlock(&mutex); return NULL; }
int main(){ pthread_t t[10]; pthread_mutex_init(&mutex,NULL);
for(int i=0;i<10;i++) pthread_create(&t[i],NULL,increment,NULL);
for(int i=0;i<10;i++) pthread_join(t[i],NULL);
printf("Final Counter = %d\n",counter);
pthread_mutex_destroy(&mutex); return 0; }