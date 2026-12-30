/* AT89C51 keypad door-lock logic.
 * Wiring: keypad rows P1.0..3, columns P1.4..7; lock driver P3.0.
 * Replace DEMO_PIN locally. Do not use this educational design as a real lock.
 */
#include <REGX51.H>
#define KEYPAD P1
sbit LOCK_OUT=P3^0;
sbit BUZZER=P3^1;
#define PIN_LENGTH 4
#define DEMO_PIN "2580"

void delay_ms(unsigned int ms){unsigned int i,j;for(i=0;i<ms;i++)for(j=0;j<123;j++);}
char scan_key(void){
    unsigned char row, col, v;
    const char keys[4][4]={{'1','2','3','A'},{'4','5','6','B'},{'7','8','9','C'},{'*','0','#','D'}};
    for(row=0;row<4;row++){
        KEYPAD=0xFF;
        KEYPAD &= ~(1<<row);
        v=KEYPAD & 0xF0;
        if(v!=0xF0){
            delay_ms(20);
            v=KEYPAD & 0xF0;
            if(v!=0xF0){
                for(col=0;col<4;col++) if(!(v & (0x10<<col))){
                    while((KEYPAD & 0xF0)!=0xF0);
                    delay_ms(20);
                    return keys[row][col];
                }
            }
        }
    }
    return 0;
}
void main(void){
    char entered[PIN_LENGTH+1];
    unsigned char n,i,match;
    LOCK_OUT=0; BUZZER=0;
    while(1){
        n=0;
        while(n<PIN_LENGTH){
            char k=scan_key();
            if(k>='0' && k<='9') entered[n++]=k;
            else if(k=='*') n=0;
        }
        entered[PIN_LENGTH]='\0';
        match=1;
        for(i=0;i<PIN_LENGTH;i++) if(entered[i]!=DEMO_PIN[i]) match=0;
        if(match){
            LOCK_OUT=1; delay_ms(3000); LOCK_OUT=0;
        } else {
            BUZZER=1; delay_ms(700); BUZZER=0;
        }
        delay_ms(300);
    }
}
