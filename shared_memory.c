#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    key_t key = ftok(".", 'A');
    int shmid = shmget(key, 1024, 0666 | IPC_CREAT);
    char *data = (char *)shmat(shmid, NULL, 0);

    if (fork() == 0) {
        sleep(1);
        printf("Child read: %s\n", data);
        shmdt(data);
    } else {
        strcpy(data, "Hello from Parent Process!");
        printf("Parent wrote: %s\n", data);
        wait(NULL);
        shmdt(data);
        shmctl(shmid, IPC_RMID, NULL);
    }
    return 0;
}
