/* AT89C51 + ADC0804 + LM35 + 16x2 LCD
 * Keil C51 starter firmware. Verify pin map and timing on the target board.
 * ADC Vref/2 = 1.28 V gives nominal 10 mV/count (about 1 C/count).
 */
#include <REGX51.H>

#define ADC_DATA P1
sbit ADC_WR = P3^6;
sbit ADC_RD = P3^7;
sbit ADC_INTR = P3^2;
sbit LCD_RS = P2^0;
sbit LCD_EN = P2^1;
#define LCD_PORT P2

void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for (i=0; i<ms; i++) for (j=0; j<123; j++);
}
void lcd_pulse(void) { LCD_EN=1; delay_ms(1); LCD_EN=0; delay_ms(1); }
void lcd_cmd(unsigned char c) {
    LCD_RS=0; LCD_PORT=(LCD_PORT & 0x0F) | (c & 0xF0); lcd_pulse();
    LCD_PORT=(LCD_PORT & 0x0F) | ((c<<4) & 0xF0); lcd_pulse();
}
void lcd_data(unsigned char c) {
    LCD_RS=1; LCD_PORT=(LCD_PORT & 0x0F) | (c & 0xF0); lcd_pulse();
    LCD_PORT=(LCD_PORT & 0x0F) | ((c<<4) & 0xF0); lcd_pulse();
}
void lcd_init(void) {
    delay_ms(20); lcd_cmd(0x02); lcd_cmd(0x28); lcd_cmd(0x0C);
    lcd_cmd(0x06); lcd_cmd(0x01); delay_ms(2);
}
void lcd_string(char *s) { while(*s) lcd_data(*s++); }
unsigned char adc_read(void) {
    unsigned char value;
    ADC_DATA=0xFF;              /* release port pins for input */
    ADC_WR=0; delay_ms(1); ADC_WR=1; /* start conversion */
    while(ADC_INTR);            /* INTR goes low when conversion ends */
    ADC_RD=0; delay_ms(1); value=ADC_DATA; ADC_RD=1;
    return value;
}
void display_temperature(unsigned char t) {
    lcd_cmd(0x80); lcd_string("Temperature:");
    lcd_cmd(0xC0);
    lcd_data((t/100)+'0'); lcd_data(((t/10)%10)+'0');
    lcd_data((t%10)+'0'); lcd_string(" C       ");
}
void main(void) {
    unsigned char raw;
    lcd_init();
    while(1) {
        raw=adc_read();
        /* With 10 mV/LSB and LM35 10 mV/C, raw is nominally degrees C. */
        display_temperature(raw);
        delay_ms(500);
    }
}
