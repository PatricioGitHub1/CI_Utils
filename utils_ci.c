#include "utils_ci.h"

#define RAv 0
#define RBv 1
#define RCv 2
#define RDv 3
#define REv 4

#define FALLING_EDGE 0
#define RAISING_EDGE 1

struct RX initRX() {
   struct RX rx;
   
   rx.RA = RAv;
   rx.RB = RBv;
   rx.RC = RCv;
   rx.RD = RDv;
   rx.RE = REv;
   
   rx.zero  = 0x01;
   rx.one   = 0x02;
   rx.two   = 0x04;
   rx.three = 0x08;
   rx.four  = 0x10;
   rx.five  = 0x20;
   rx.six   = 0x40;
   rx.seven = 0x80;
   
   return rx;
}

void config_as_digital(int group, int pin) {
   switch (group) {
     case RAv:
       ANSELA &= ~pin;
       break;
     case RBv:
       ANSELB &= ~pin;
       break;
     case RCv:
       ANSELC &= ~pin;
       break;
     case RDv:
       ANSELD &= ~pin;
       break;
     case REv:
       ANSELE &= ~pin;
       break;
   }
}

void config_as_analogic(int group, int pin) {
   switch (group) {
     case RAv:
       ANSELA |= pin;
       break;
     case RBv:
       ANSELB |= pin;
       break;
     case RCv:
       ANSELC |= pin;
       break;
     case RDv:
       ANSELD |= pin;
       break;
     case REv:
       ANSELE |= pin;
       break;
   }
}

void config_as_input(int group, int pin) {
   switch (group) {
     case RAv:
       TRISA |= pin;
       break;
     case RBv:
       TRISB |= pin;
       break;
     case RCv:
       TRISC |= pin;
       break;
     case RDv:
       TRISD |= pin;
       break;
     case REv:
       TRISE |= pin;
       break;
   }
}

void config_as_output(int group, int pin) {
   switch (group) {
     case RAv:
       TRISA &= ~pin;
       break;
     case RBv:
       TRISB &= ~pin;
       break;
     case RCv:
       TRISC &= ~pin;
       break;
     case RDv:
       TRISD &= ~pin;
       break;
     case REv:
       TRISE &= ~pin;
       break;
   }
}

/*
* Function interna para detectar flancos en funcion de variable @type,
* si @group o @type es valor no gestionado, return 0 (no presionado) por default
*/
int detect_edge(int group, int pin, int *prev, int type) {
   int edge = 0;
   int now = 0;
   
   switch (group) {
     case RAv: now = PORTA & pin; break;
     case RBv: now = PORTB & pin; break;
     case RCv: now = PORTC & pin; break;
     case RDv: now = PORTD & pin; break;
     case REv: now = PORTE & pin; break;
     default: return 0;
   }
   
   switch (type) {
      case RAISING_EDGE:
	 //prev equals 0 and now equals 1 "flanc ascendent" detected
	 if (now && !(*prev & pin)) {
	    __delay_ms(30);
	    switch (group) {
	      case RAv: if (PORTA & pin) edge = 1; break;
	      case RBv: if (PORTB & pin) edge = 1; break;
	      case RCv: if (PORTC & pin) edge = 1; break;
	      case RDv: if (PORTD & pin) edge = 1; break;
	      case REv: if (PORTE & pin) edge = 1; break;
	    }
	 }
	 
	 break;
      case FALLING_EDGE:
	 //prev equals 1 and now equals 0 "flanc descendent" detected
	 if(!now && (*prev & pin)) {	
	    __delay_ms(30);
	    switch (group) {
	      case RAv: if (!(PORTA & pin)) edge = 1; break;
	      case RBv: if (!(PORTB & pin)) edge = 1; break;
	      case RCv: if (!(PORTC & pin)) edge = 1; break;
	      case RDv: if (!(PORTD & pin)) edge = 1; break;
	      case REv: if (!(PORTE & pin)) edge = 1; break;
	    }
	 }
	 
	 break;
      default:
	 return 0;
   }
   
   *prev = (*prev & ~pin) | now;	// prev = now only for the bits in btn_h (copia amb màscara)
   return edge;
}

int is_on_raising_edge(int group, int pin, int *prev) {
   return detect_edge(group, pin, prev, RAISING_EDGE);
}

int is_on_falling_edge(int group, int pin, int *prev) {
   return detect_edge(group, pin, prev, FALLING_EDGE);
}

