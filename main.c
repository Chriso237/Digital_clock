#include <reg51.h>

sbit SEL_A = P2^2;
sbit SEL_B = P2^3;
sbit SEL_C = P2^4;


// Time variables
unsigned char sec = 0;
unsigned char min = 0;
unsigned char count = 0;
unsigned char digits_sec[2];
unsigned char digits_min[2];
unsigned char current_digit = 0;
unsigned char numbers[10] = {	0x3F, 0x06, 0x5B, 0x4F, 0x66,0x6D, 0x7D, 0x07, 0x7F, 0x6F};



void extract_number(unsigned char value, unsigned char values[2]) {

    values[0] = value % 10;
    values[1] = (value / 10) % 10;

}


/* Select one digit using 74HC138*/
void select_digit(unsigned char address) {

    SEL_A = address & 0x01;
    SEL_B = (address >> 1) & 0x01;
    SEL_C = (address >> 2) & 0x01;

}



void display() {

    switch(current_digit) {

  
        case 0:

            P0 = numbers[digits_sec[0]];
            select_digit(0);

            break;



        case 1:

            P0 = numbers[digits_sec[1]];
            select_digit(1);

            break;


        
        case 2:

            P0= numbers[digits_min[0]] | 0x80;
            select_digit(2);

            break;


        
        case 3:

            P0 = numbers[digits_min[1]];
            select_digit(3);

            break;

    }


    current_digit++;

    if(current_digit >= 4)
        current_digit = 0;

}



void main() {

 
    sec = 0;
    min = 0;

    
    extract_number(sec, digits_sec);
    extract_number(min, digits_min);


    
    TMOD = 0x11;


    
    TH0 = 0xFC;
    TL0 = 0x18;


    
    TH1 = 0x3C;
    TL1 = 0xB0;


    
    P0 = 0xFF;

    SEL_A = 0;
    SEL_B = 0;
    SEL_C = 0;


 
    EA = 1;
    ET0 = 1;
    ET1 = 1;


    TR0 = 1;
    TR1 = 1;


    while(1);

}



void timer0(void) interrupt 1 {

   
    TH0 = 0xFC;
    TL0 = 0x18;

    display();

}



void timer1(void) interrupt 3 {

    
    TH1 = 0x3C;
    TL1 = 0xB0;


    count++;


  
    if(count >= 20) {

        count = 0;

        sec++;


       
        if(sec >= 60) {

            sec = 0;

            min++;


      
            if(min >= 60) {

                min = 0;

            }

        }


        // Update display values
        extract_number(sec, digits_sec);
        extract_number(min, digits_min);

    }

}