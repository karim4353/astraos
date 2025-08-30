#include <libc/unistd.h>
#include <libc/stdio.h>

void *thread_func(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < 5; i++) {
        printf("Thread %d: iteration %d\n", id, i);
        sleep(1);
    }
    return NULL;
}

int main(void) {
    int id1 = 1, id2 = 2;
    pthread_t thread1, thread2;
    
    printf("Creating threads...\n");
    pthread_create(&thread1, NULL, thread_func, &id1);
    pthread_create(&thread2, NULL, thread_func, &id2);
    
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    
    printf("Threads completed.\n");
    return 0;
}
