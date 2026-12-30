/* AT89C51 + ADC0804 + LM35 + 16x2 LCD
 * Keil C51 starter firmware. Verify pin map and timing on target board.
 * ADC Vref/2 = 1.28 V gives nominal 10 mV/count (about 1 C/count).
 */
#include <REGX51.H>
#define ADC_DATA P1
sbit ADC_WR=P3^6; sbit ADC_RD=P3^7; sbit ADC_INTR=P3^2;
sbit LCD_RS=P2^0; sbit LCD_EN=P2^1;
#define LCD_PORT P2
void delay_ms(unsigned int ms){unsigned int i,j;for(i=0;i<ms;i++)for(j=0;j<123;j++);}
void lcd_pulse(void){LCD_EN=1;delay_ms(1);LCD_EN=0;delay_ms(1);}
void lcd_cmd(unsigned char c){LCD_RS=0;LCD_PORT=(LCD_PORT&0x0F)|(c&0xF0);lcd_pulse();LCD_PORT=(LCD_PORT&0x0F)|((c<<4)&0xF0);lcd_pulse();}
void lcd_data(unsigned char c){LCD_RS=1;LCD_PORT=(LCD_PORT&0x0F)|(c&0xF0);lcd_pulse();LCD_PORT=(LCD_PORT&0x0F)|((c<<4)&0xF0);lcd_pulse();}
void lcd_init(void){
    delay_ms(20);
    /* Standard HD44780 4-bit startup sequence; upper nibble only at first. */
    LCD_RS=0; LCD_PORT=(LCD_PORT&0x0F)|0x30; lcd_pulse(); delay_ms(5);
    LCD_PORT=(LCD_PORT&0x0F)|0x30; lcd_pulse(); delay_ms(1);
    LCD_PORT=(LCD_PORT&0x0F)|0x30; lcd_pulse();
    LCD_PORT=(LCD_PORT&0x0F)|0x20; lcd_pulse();
    lcd_cmd(0x28); lcd_cmd(0x0C); lcd_cmd(0x06); lcd_cmd(0x01); delay_ms(2);
}
void lcd_string(char *s){while(*s)lcd_data(*s++);}
unsigned char adc_read(unsigned char *ok){
    unsigned int timeout=60000; unsigned char value;
    ADC_DATA=0xFF; ADC_WR=0; delay_ms(1); ADC_WR=1;
    while(ADC_INTR && timeout) timeout--;
    if(ADC_INTR){*ok=0;return 0;}
    ADC_RD=0; delay_ms(1); value=ADC_DATA; ADC_RD=1; *ok=1; return value;
}
void display_temperature(unsigned char t){
    lcd_cmd(0x80);lcd_string("Temperature:");
    lcd_cmd(0xC0);lcd_data((t/100)+'0');lcd_data(((t/10)%10)+'0');
    lcd_data((t%10)+'0');lcd_string(" C       ");
}
void main(void){
    unsigned char raw,ok;
    lcd_init();
    while(1){
        raw=adc_read(&ok);
        lcd_cmd(0x80);
        if(ok) display_temperature(raw);
        else {lcd_string("ADC TIMEOUT  ");lcd_cmd(0xC0);lcd_string("Check wiring  ");}
        delay_ms(500);
    }
}
