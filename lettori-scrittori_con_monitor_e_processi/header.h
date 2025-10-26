#include "monitor_hoare.h"

#define NUM_UTENTI 10
#define CV_LETTORI 0
#define CV_SCRITTORI 1

typedef struct {
	int temperatura;
	unsigned int umidita;
	unsigned short pioggia;
} meteo;

typedef struct {
	meteo meteo;

	Monitor m;
	int num_lettori;        
	int scrittore_attivo;   
	int lettori_in_attesa;
	int scrittori_in_attesa;
} MonitorMeteo;


void Servizio(MonitorMeteo* p);
void Utente(MonitorMeteo* p);
