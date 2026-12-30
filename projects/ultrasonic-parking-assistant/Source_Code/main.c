/* ATmega328P @ 16 MHz, AVR-GCC / avr-libc.
 * HC-SR04 TRIG=PB1, ECHO=PB0, buzzer=PD3.
 */
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
static void timer1_init(void){TCCR1A=0; TCCR1B=(1<<CS11);}
static uint16_t echo_ticks(void){
    uint32_t timeout=60000UL;
    while(!(PINB&(1<<PB0)) && timeout>0){timeout--; _delay_us(1);}
    if(!(PINB&(1<<PB0))) return 0; /* no rising edge */
    TCNT1=0; timeout=60000UL;
    while((PINB&(1<<PB0)) && timeout>0) timeout--;
    if(PINB&(1<<PB0)) return 0; /* echo stuck high */
    return TCNT1;
}
int main(void){
    uint16_t ticks, cm;
    DDRB|=(1<<DDB1); DDRB&=~(1<<DDB0); DDRD|=(1<<DDD3);
    PORTB&=~(1<<PB1); PORTD&=~(1<<PD3); timer1_init();
    for(;;){
        PORTB|=(1<<PB1); _delay_us(12); PORTB&=~(1<<PB1);
        ticks=echo_ticks();
        if(ticks==0){PORTD&=~(1<<PD3); _delay_ms(100); continue;}
        cm=ticks/116u; /* Timer1 tick=0.5 us; distance cm=t_us/58 */
        if(cm<10) {PORTD^=(1<<PD3); _delay_ms(60);}
        else if(cm<25) {PORTD^=(1<<PD3); _delay_ms(180);}
        else if(cm<50) {PORTD^=(1<<PD3); _delay_ms(450);}
        else {PORTD&=~(1<<PD3); _delay_ms(100);}
    }
}
