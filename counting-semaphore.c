#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

int state[5];
int pnum[5] = { 0, 1, 2, 3, 4 };
sem_t bowls;
sem_t Semaphores[5];

void* initialize(void* num)
{

  while (1) {
    int* i = num;   

	int p = *i;
    state[p] = 1;
    printf("philosopher %d is Hungry\n", p + 1);

	int left;

	if(state[p] == 1){ 
	
	state[p] =0;
	left = 0;
    sem_wait(&Semaphores[p]);
	sem_wait(&bowls);
	}
	sem_getvalue(&bowls,&left);

	printf("philosopher %d picked a bowl and fork %d bowls left: %d\n",p+1,(p+4)%5 + 1,left);
	

    sleep(1);

    state[p] = 2;

	sem_post(&Semaphores[p]);
	sem_post(&bowls);

	left = 0;
	sem_getvalue(&bowls,&left);

    printf("philosopher %d puts  bowl down and fork %d down bowls left: %d\n",p + 1, (p + 4) % 5 + 1,left);

    }
}
 
int main()
{ 
	sem_init(&bowls,0,4);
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