/* ATmega328P, 16 MHz, AVR-GCC / avr-libc
 * ADC0 reads capacitive moisture sensor. PB0 controls external pump driver.
 * Calibrate thresholds using real dry/wet readings before connecting a pump.
 */
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#define DRY_THRESHOLD 650u
#define WET_THRESHOLD 520u

static void adc_init(void){ADMUX=(1<<REFS0); ADCSRA=(1<<ADEN)|(1<<ADPS2)|(1<<ADPS1)|(1<<ADPS0);}
static uint16_t adc_read(void){ADMUX=(ADMUX&0xF0); ADCSRA|=(1<<ADSC); while(ADCSRA&(1<<ADSC)); return ADC;}
int main(void){
    uint16_t moisture;
    uint8_t pump_on=0;
    DDRB|=(1<<DDB0)|(1<<DDB5);
    PORTB&=~((1<<PB0)|(1<<PB5)); /* fail-safe: pump off */
    adc_init();
    for(;;){
        moisture=adc_read();
        /* Typical capacitive modules read higher when dry; verify your module. */
        if(!pump_on && moisture>DRY_THRESHOLD) pump_on=1;
        else if(pump_on && moisture<WET_THRESHOLD) pump_on=0;
        if(pump_on){PORTB|=(1<<PB0); PORTB|=(1<<PB5);}
        else {PORTB&=~(1<<PB0); PORTB&=~(1<<PB5);}
        _delay_ms(250);
    }
}
