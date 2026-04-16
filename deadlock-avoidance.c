#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

int state[5];
int pnum[5] = { 0, 1, 2, 3, 4 };
sem_t Semaphores[5];


void* initialize(void* num)
{
	int bool = 0;

  while (1) {
	
    int* i = num;   

	int p = *i;
    state[p] = 1;
    printf("philosopher %d is Hungry\n", p + 1);

	int left;


	while(state[(p+1)%5] == 0 && state[(p+4)%5] == 0)
	{

	}

	if(state[p] == 1){ 
	
	state[p] =0;
	left = 0;
    sem_wait(&Semaphores[p]);
	sem_wait(&Semaphores[(p+4)%5]);
	}

	printf("philosopher %d picked fork %d and %d\n",p+1,(p+4)%5 + 1,p+1);

    sleep(1);

    state[p] = 2;

	sem_post(&Semaphores[p]);
	sem_post(&Semaphores[(p+4)%5]);

	left = 0;

    printf("philosopher %d puts fork %d and %d\n",p+1,(p+4)%5 + 1,p+1);

	sleep(2);

    }
}
 
int main()
{
    pthread_t ids[5];

    for (int i = 0; i < 5; i++)
        {sem_init(&Semaphores[i], 0, 1);
		}

    for (int i = 0; i < 5; i++) {
        pthread_create(&ids[i], NULL, &initialize, &pnum[i]);
    }

    for (int i = 0; i < 5; i++)
        pthread_join(ids[i], NULL);
}