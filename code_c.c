#include <reg51.h>


sbit RS = P3^5;
sbit EN = P3^4;
#define LCD_DATA P1   


sbit WR_ADC = P3^1;
sbit INTR_ADC = P3^2;
sbit RD_ADC = P3^3;
#define ADC_VALUE P2  

sbit MOTOR_PIN = P3^0; 
sbit DEBUG_LED = P3^7; 

void delay(unsigned int ms) {
    unsigned int i, j;
    for(i=0; i<ms; i++)
        for(j=0; j<120; j++);
}

void lcd_cmd(unsigned char cmd) {
    LCD_DATA = cmd;
    RS = 0;
    EN = 1; delay(5); EN = 0;
    delay(5);
}

void lcd_data(unsigned char dat) {
    LCD_DATA = dat;
    RS = 1;
    EN = 1; delay(5); EN = 0;
    delay(5);
}

void lcd_init() {
    delay(50);      
    lcd_cmd(0x38);  
    lcd_cmd(0x0C);  
    lcd_cmd(0x01);  
    delay(5);
    lcd_cmd(0x06);  
}

void lcd_print(char *str) {
    while(*str) lcd_data(*str++);
}

void main() {
    unsigned char temp;
    unsigned char i;

    // Startup Test
    for(i=0; i<3; i++) {
        DEBUG_LED = 1; delay(200);
        DEBUG_LED = 0; delay(200);
    }

    lcd_init();
    lcd_cmd(0x80);
    lcd_print("System Ready");
    delay(1000);
    lcd_cmd(0x01);

    while(1) {
        // --- Step 1: Start ADC ---
        WR_ADC = 0; 
        delay(1);   
        WR_ADC = 1;
        while(INTR_ADC == 1); 
        
        // --- Step 2: Read ADC ---
        RD_ADC = 0;
        delay(1); 
        temp = ADC_VALUE;
        RD_ADC = 1;

        // --- Step 3: Display ---
        lcd_cmd(0x80); 
        lcd_print("Temp: ");
        lcd_data((temp/100) + '0');
        lcd_data(((temp/10)%10) + '0');
        lcd_data((temp%10) + '0');
        lcd_data(0xDF); 
        lcd_print("C   ");

       // --- Step 4: Motor & LED Logic (With Hysteresis) ---
        lcd_cmd(0xC0); // Move cursor to the second line
        
        if(temp >= 30) {
            MOTOR_PIN = 1;
            DEBUG_LED = 1; 
            lcd_print("Fan: RUNNING ");
        } 
        else if(temp < 28) {
            MOTOR_PIN = 0;
            DEBUG_LED = 0; 
            lcd_print("Fan: STOPPED ");
        }
       
        delay(500); 
    }
}