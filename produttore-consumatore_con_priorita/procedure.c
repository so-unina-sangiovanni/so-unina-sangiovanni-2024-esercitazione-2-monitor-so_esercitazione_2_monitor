/*IMPLEMENTAZIONE DELLE PROCEDURE*/

#include "procedure.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

#define CV_CONSUMATORI 0
#define CV_PROD_ALTA_PRIO 1
#define CV_PROD_BASSA_PRIO 2


void inizializza_prod_cons(PriorityProdCons* p){

	p->testa = 0;
	p->coda = 0;
	p->count = 0;
	p->num_prod_alta_prio_in_attesa = 0;

	init_monitor( &(p->m), 3 ); 
}

void rimuovi_prod_cons(PriorityProdCons* p){

	remove_monitor( &(p->m) );
}


void produci_alta_prio(PriorityProdCons* p, int value){
	enter_monitor( &(p->m) );

	printf("Produttore tipo 1 con pid %d accede al monitor\n", getpid());

	if(p->count == DIM) {
		p->num_prod_alta_prio_in_attesa++;
		wait_condition( &(p->m), CV_PROD_ALTA_PRIO );
		p->num_prod_alta_prio_in_attesa--;
	}

	printf("Produttore tipo 1 con pid %d accede al monitor\n", getpid());


	if(p->count == DIM) {
		p->num_prod_alta_prio_in_attesa++;
		wait_condition( &(p->m), CV_PROD_ALTA_PRIO );
		p->num_prod_alta_prio_in_attesa--;
	}


	// Produzione

	p->buffer[p->testa] = value;
	p->testa = (p->testa + 1) % DIM;
	p->count++;

	printf("Produttore tipo 1 con pid %d ha prodotto %d\n",getpid(),value);

	signal_condition( &(p->m), CV_CONSUMATORI );
	leave_monitor( &(p->m) );

}

void produci_bassa_prio(PriorityProdCons* p, int value){

	enter_monitor( &(p->m) );

	printf("Produttore tipo 2 con pid %d accede al monitor\n", getpid());


	while(p->count == DIM || p->num_prod_alta_prio_in_attesa > 0) {
		wait_condition( &(p->m), CV_PROD_BASSA_PRIO );
	}

	// Produzione

	p->buffer[p->testa] = value;
	p->testa = (p->testa + 1) % DIM;
	p->count++;

	printf("Produttore tipo 2 con pid %d ha prodotto %d\n", getpid(), value);


	signal_condition( &(p->m), CV_CONSUMATORI );
	leave_monitor( &(p->m) );

}

void consuma(PriorityProdCons* p){

	int value;

	enter_monitor( &(p->m) );

	printf("Consumatore con pid %d accede al monitor\n", getpid());


	if(p->count == 0) {
		wait_condition( &(p->m), CV_CONSUMATORI );
	}
	// Consumazione

	value = p->buffer[p->coda];
	p->coda = (p->coda + 1) % DIM;
	p->count--;

	printf("Consumatore con pid %d ha consumato %d\n", getpid(), value);
	if(p->num_prod_alta_prio_in_attesa > 0) {
		signal_condition( &(p->m), CV_PROD_ALTA_PRIO );
	} else {
		signal_condition( &(p->m), CV_PROD_BASSA_PRIO );
	}
	leave_monitor( &(p->m) );
	return value;
}

