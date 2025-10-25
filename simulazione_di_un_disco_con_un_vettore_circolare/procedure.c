#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "header.h"


void InizializzaMonitor(MonitorSchedulatore * s) {

	s->testa = 0;
	s->coda = 0;
	s->contatore = 0;
	init_monitor(&(s->m), 2);
}


void RimuoviMonitor(MonitorSchedulatore * s) {

	remove_monitor(&(s->m));

}


void InserisciRichiesta(MonitorSchedulatore * s, richiesta * r) {

	enter_monitor(&(s->m));

	if(s->contatore == DIMENSIONE_CODA){
		wait_condition(&(s->m), CV_PROD);
	}

	printf("[%d] Produzione in testa: %d\n", getpid(), s->testa);

	s->coda_richieste[s->testa].posizione = r->posizione;
	s->coda_richieste[s->testa].processo = r->processo;

	s->testa = (s->testa + 1) % DIMENSIONE_CODA;



	signal_condition(&(s->m), CV_CONS);


	leave_monitor(&(s->m));
}


void PrelevaRichiesta(MonitorSchedulatore * s, richiesta * r) {

	enter_monitor(&(s->m));
	if(s->contatore == 0){
		wait_condition(&(s->m), CV_CONS);
	}
	
	printf("[%d] Consumazione in coda: %d\n", getpid(), s->coda);

	r->posizione = s->coda_richieste[s->coda].posizione;
	r->processo = s->coda_richieste[s->coda].processo;

	s->coda = (s->coda + 1) % DIMENSIONE_CODA;


	signal_condition(&(s->m), CV_PROD);


	leave_monitor(&(s->m));
}


