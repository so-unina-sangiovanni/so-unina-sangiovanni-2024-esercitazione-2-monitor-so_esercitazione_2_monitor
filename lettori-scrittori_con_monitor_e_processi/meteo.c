#include <stdio.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>

#include "header.h"

int main(){
	key_t chiave_shm = ftok(".", 'a');
	int id_shm = shmget(chiave_shm, sizeof(MonitorMeteo), IPC_CREAT | 0644);
	MonitorMeteo * p = shmat(id_shm, NULL, 0);

	p->num_lettori = 0;
	p->scrittore_attivo = 0;
	p->lettori_in_attesa = 0;
	p->scrittori_in_attesa = 0;
	init_monitor(&(p->m), 2);


	pid_t pid;

	int k;
	for (k=0; k<NUM_UTENTI; k++) {

		pid=fork();
		if (pid==0) {
			Utente(p);
			exit(0);
     	} else if(pid<0) {
			perror("fork");
		}
	}


	pid=fork();
	if (pid==0) {
		Servizio(p);
		exit(0);
	} else if(pid<0) {
		perror("fork");
	}


	int status;
	for (k=0; k<NUM_UTENTI+1; k++) {
		pid=wait(&status);
		if (pid==-1)
			perror("errore");
	}

	remove_monitor( &(p->m) );
	shmctl(id_shm, IPC_RMID, NULL);

	return 0;
}
