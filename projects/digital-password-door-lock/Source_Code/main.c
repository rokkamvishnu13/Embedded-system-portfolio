/* AT89C51 / Keil C51 educational door-lock prototype.
 * Keypad rows P1.0..3, columns P1.4..7; LCD D4..D7=P2.4..7,
 * RS=P2.0, E=P2.1; lock driver=P3.0; buzzer driver=P3.1.
 * DEMO_PIN is public demo data. Never use this as a real lock.
 */
#include <REGX51.H>
#include <string.h>
#define PIN_LENGTH 4
#define DEMO_PIN "2580"
#define MAX_ATTEMPTS 3
sbit LCD_RS=P2^0; sbit LCD_EN=P2^1;
sbit LOCK_OUT=P3^0; sbit BUZZER=P3^1;
static void delay_ms(unsigned int ms){unsigned int i,j;for(i=0;i<ms;i++)for(j=0;j<123;j++);}
static void lcd_pulse(void){LCD_EN=1;delay_ms(1);LCD_EN=0;delay_ms(1);}
static void lcd_nibble(unsigned char n){P2=(P2&0x0F)|(n&0xF0);lcd_pulse();}
static void lcd_write(unsigned char v,bit data){LCD_RS=data;lcd_nibble(v&0xF0);lcd_nibble((v<<4)&0xF0);}
static void lcd_cmd(unsigned char c){lcd_write(c,0);}
static void lcd_data(unsigned char c){lcd_write(c,1);}
static void lcd_text(char *s){while(*s)lcd_data(*s++);}
static void lcd_init(void){LCD_RS=0;LCD_EN=0;delay_ms(20);lcd_nibble(0x30);delay_ms(5);lcd_nibble(0x30);delay_ms(1);lcd_nibble(0x30);lcd_nibble(0x20);lcd_cmd(0x28);lcd_cmd(0x0C);lcd_cmd(0x06);lcd_cmd(0x01);delay_ms(2);}
static void prompt(void){lcd_cmd(0x01);lcd_text("Enter PIN (#=OK)");lcd_cmd(0xC0);lcd_text("*=Clear: ");}
static char scan_key(void){
 unsigned char r,c,v;
 char keys[4][4]={{'1','2','3','A'},{'4','5','6','B'},{'7','8','9','C'},{'*','0','#','D'}};
 for(r=0;r<4;r++){P1=0xFF;P1&=~(1<<r);v=P1&0xF0;
  if(v!=0xF0){delay_ms(20);v=P1&0xF0;if(v!=0xF0){
   for(c=0;c<4;c++)if(!(v&(0x10<<c))){while((P1&0xF0)!=0xF0);delay_ms(20);return keys[r][c];}
  }}
 }return 0;
}
static void beep(unsigned int ms){BUZZER=1;delay_ms(ms);BUZZER=0;}
static void unlock_pulse(void){lcd_cmd(0x01);lcd_text("Access granted");LOCK_OUT=1;delay_ms(2000);LOCK_OUT=0;lcd_cmd(0x01);lcd_text("Door locked");delay_ms(800);}
void main(void){
 char entered[PIN_LENGTH+1],key;unsigned char n=0,attempts=0,ok,i;
 LOCK_OUT=0;BUZZER=0;P1=0xFF;lcd_init();prompt();
 while(1){key=scan_key();if(!key)continue;
  if(key=='*'){n=0;prompt();continue;}
  if(key>='0'&&key<='9'&&n<PIN_LENGTH){entered[n++]=key;lcd_data('*');}
  else if(key=='#'&&n==PIN_LENGTH){entered[PIN_LENGTH]='\0';ok=(strcmp(entered,DEMO_PIN)==0);n=0;
   if(ok){attempts=0;unlock_pulse();}
   else{attempts++;lcd_cmd(0x01);lcd_text("Wrong PIN");lcd_cmd(0xC0);lcd_text("Attempts: ");lcd_data('0'+attempts);beep(300);delay_ms(1000);
    if(attempts>=MAX_ATTEMPTS){lcd_cmd(0x01);lcd_text("Wait 10 seconds");LOCK_OUT=0;delay_ms(10000);attempts=0;}
   }prompt();
  }
 }
}