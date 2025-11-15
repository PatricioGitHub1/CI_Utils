
//=====================================================================
// UTILIDADES PARA CONFIGURAR PUERTOS, BOTONES, ETC
// REQUIERE: 
//  - PREVIAMENTE HABER PUESTO #define _XTAL_FREQ 8000000 (Fosc)
//  - INCLUIR LIBRERIA DE XC8 para tener acceso a struct PORTX, LATX, ANSELX, TRISX
//=====================================================================

/** 
* struct para tener facil acceso a las mascaras de cada bit de los pins
*/
struct RX {
   // Grupos de pins
   int RA;
   int RB;
   int RC;
   int RD;
   int RE;
   
   // Pins individuales (RX0-RX7)
   int zero;
   int one;
   int two;
   int three;
   int four;
   int five;
   int six;
   int seven;
   
};
 
/**
* Devuelve una instancia del struct para acceder a los valores
*/
struct RX initRX();

/**
* Configura el pin (@pin) del grupo (@GROUP) como pin digital,
*/
void config_as_digital(int group, int pin);

/**
* Configura el pin (@pin) del grupo (@GROUP) como pin analogico,
*/
void config_as_analogic(int group, int pin);

/**
* Configura el pin (@pin) del grupo (@GROUP) como INPUT,
*/
void config_as_input(int group, int pin);

/**
* Configura el pin (@pin) del grupo (@GROUP) como OUTPUT,
*/
void config_as_output(int group, int pin);

/*
* Dado un RX @group , RX @pin y una variable para guardar los valores anteriores,
* devuelve booleano si ese PIN ha tenido flanco ascendente (de subida).
* return 0 si no ha habido flanco ascendente
* return != 0 flanco ascendente
*/
int is_on_raising_edge(int group, int pin, int *prev);

/*
* Dado un RX @group, RX @pin y una variable para guardar los valores anteriores,
* devuelve booleano si ese PIN ha tenido flanco descendente (de bajada).
* return 0 si no ha habido flanco descendente
* return != 0  flanco descendente
*/
int is_on_falling_edge(int group, int pin, int *prev);

