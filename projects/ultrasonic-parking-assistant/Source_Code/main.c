/* ATmega328P @16 MHz, AVR-GCC. TRIG=PB1/D9, ECHO=PB0/D8, buzzer=PD3/D3.
 * Timer1 prescaler 8 => 0.5 us/tick. Buzzer driver required if load current is high.
 */
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#define ECHO_TIMEOUT_US 30000UL
static void timer1_init(void){TCCR1A=0;TCCR1B=(1<<CS11);}
static uint16_t measure_echo(void){
 uint32_t timeout=ECHO_TIMEOUT_US;
 while(!(PINB&(1<<PB0))&&timeout){_delay_us(1);timeout--;}
 if(!timeout)return 0;
 TCNT1=0;timeout=ECHO_TIMEOUT_US;
 while((PINB&(1<<PB0))&&timeout){_delay_us(1);timeout--;}
 if(!timeout)return 0;
 return TCNT1;
}
static void beep(uint16_t interval){PORTD|=(1<<PD3);_delay_ms(35);PORTD&=~(1<<PD3);while(interval>35){_delay_ms(1);interval--;}}
int main(void){
 uint16_t ticks,cm;DDRB|=(1<<DDB1);DDRB&=~(1<<DDB0);DDRD|=(1<<DDD3);
 PORTB&=~(1<<PB1);PORTD&=~(1<<PD3);timer1_init();
 for(;;){PORTB|=(1<<PB1);_delay_us(12);PORTB&=~(1<<PB1);ticks=measure_echo();
  if(!ticks){PORTD&=~(1<<PD3);_delay_ms(100);continue;}
  cm=ticks/116U; /* cm = echo_us/58; timer tick is 0.5 us. */
  if(cm<10U)beep(90);else if(cm<25U)beep(220);else if(cm<50U)beep(500);else{PORTD&=~(1<<PD3);_delay_ms(100);}
 }
}