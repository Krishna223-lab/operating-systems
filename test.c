
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"


#pragma clang diagnostic pop

#include <stdio.h> 
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define left (phil + 5 - 1) % (5) 
#define right phil 

sem_t room ; 
sem_t chopstick [5] ;

void* philosopher (void *) ; 
void eat (int) ;

int main () {
  int i, a[5] ;
  pthread_t tid [5] ;

  sem_init (&room, 0, 4) ;
  for (int i = 0 ; i < 5 ; i ++) 
    if (sem_init(&chopstick[i], 0, 1) != 0) {
      perror("sem_init failed");
    }
  
  for (int i = 0 ; i < 5 ; i ++) {
    a[i] = i ; 
    pthread_create (&tid[i], NULL, philosopher, (void *) &a[i]) ;
  }

  for (int i = 0 ; i < 5 ; i ++) 
    pthread_join (tid[i], NULL) ;
}

void* philosopher (void * args) {
  int phil = * (int *) (args);
  
  sem_wait (&room) ;
  printf ("Philosopher %d has entered the room!\n", phil) ;
  fflush(stdout) ;

  sem_wait (&chopstick[left]) ; 
  sem_wait (&chopstick[right]) ;

  eat (phil) ;
  sleep (2) ;
  printf ("Philosopher %d has finished eating\n", phil) ; 
  fflush(stdout) ;

  sem_post (&chopstick[right]) ; 
  sem_post (&chopstick[left]) ;


  sem_post (&room) ;

  return NULL ;
}

void eat (int phil) {
  printf ("Philosopher %d has begun eating\n", phil) ;
  fflush(stdout) ;
}