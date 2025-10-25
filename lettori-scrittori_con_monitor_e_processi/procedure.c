#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "header.h"

void InizioLettura(MonitorMeteo* p){

	enter_monitor( &(p->m) );
	if( p->scrittore_attivo == 1 || p->scrittori_in_attesa > 0 ) {
		p->lettori_in_attesa++;
		wait_condition( &(p->m), CV_LETTORI );
		p->lettori_in_attesa--;
	}

	p->num_lettori++;

	if (p->lettori_in_attesa > 0) {
		signal_condition( &(p->m), CV_LETTORI );
	}

	leave_monitor( &(p->m) );
}

void FineLettura(MonitorMeteo* p) {

	enter_monitor( &(p->m) );

	p->num_lettori--;

	if( p->num_lettori == 0 && p->scrittori_in_attesa > 0 ) {
		signal_condition( &(p->m), CV_SCRITTORI );
	}

	leave_monitor( &(p->m) );
}

void InizioScrittura(MonitorMeteo* p){

	enter_monitor( &(p->m) );
	if( p->num_lettori > 0 || p->scrittore_attivo == 1 ) {
		p->scrittori_in_attesa++;
		wait_condition( &(p->m), CV_SCRITTORI );
		p->scrittori_in_attesa--;
	}

	p->scrittore_attivo = 1;

	leave_monitor( &(p->m) );
}

void FineScrittura(MonitorMeteo* p){

	enter_monitor( &(p->m) );

	p->scrittore_attivo = 0;
	if( p->scrittori_in_attesa > 0 ) {
		signal_condition( &(p->m), CV_SCRITTORI );
	} else if ( p->lettori_in_attesa > 0 ) {
		signal_condition( &(p->m), CV_LETTORI );
	}

	leave_monitor( &(p->m) );
}



void Servizio(MonitorMeteo* p){

	srand(time(0));

	int i;
	for(i=0; i<20; i++) {
		InizioScrittura(p);
		p->meteo.temperatura = (rand()%101)-50;
		p->meteo.umidita = rand()%101;
		p->meteo.pioggia = rand()%2;

		printf("<%d> scrittura: Temperatura=%d, Umidità=%d, Pioggia=%s\n", getpid(), p->meteo.temperatura, p->meteo.umidita, (p->meteo.pioggia ? "si" : "no") );
		FineScrittura(p);


		sleep(2);
	}

}

void Utente(MonitorMeteo* p) {

	int i;
	for(i=0; i<10; i++) {

		InizioLettura(p);
		printf("<%d> lettura: Temperatura=%d, Umidità=%d, Pioggia=%s\n", getpid(), p->meteo.temperatura, p->meteo.umidita, (p->meteo.pioggia ? "si" : "no") );
		
		FineLettura(p);


		sleep(1);
	}

}



