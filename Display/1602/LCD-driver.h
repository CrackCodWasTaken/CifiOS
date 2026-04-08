#include <wiringPi.h>
#include <stdio.h>
#include <stdint.h>


struct lcd{
  int rs;
  int rw;
  int e;
  int d4;
  int d5;
  int d6;
  int d7;
  //int backlight;
};

struct lcd device;
struct lcd *lcd_ptr = &device;

//helpers

//pulses enable
void pulse() {
    delayMicroseconds(1);
    digitalWrite(lcd_ptr->e, HIGH);
    delayMicroseconds(1); // Essential for high-speed CPUs
    digitalWrite(lcd_ptr->e, LOW);
    delayMicroseconds(1); // Gap between pulses
}



// used to send 4 bits to the lcd
void WriteData(uint8_t nibble){
  digitalWrite(lcd_ptr->d4, (nibble >> 0) & 1);
  digitalWrite(lcd_ptr->d5, (nibble >> 1) & 1);
  digitalWrite(lcd_ptr->d6, (nibble >> 2) & 1);
  digitalWrite(lcd_ptr->d7, (nibble >> 3) & 1);
}

//converts the 8 bit char into 4bit
void out(uint8_t data){
  uint8_t high = (data >> 4) & 0x00F;
  uint8_t low = data & 0x00F;

  WriteData(high);
  delayMicroseconds(1);
  pulse();
  WriteData(low);
  pulse();
  delayMicroseconds(50);
}

//handles RS pin triggering and sending full strings
void send(char *Str){
  //send individual characters to the OUT function
  digitalWrite(lcd_ptr->rs, HIGH);
  while(*Str){
    out(*Str++);
  }
  digitalWrite(lcd_ptr->rs, LOW);
  delayMicroseconds(1);
}

//clears the display
void clear(){
  out(0x01);
  delay(2);
}


//set Cursor position
void setCursor(uint8_t col, uint8_t row) {
    uint8_t address;

    if (row == 0) {
        address = 0x80 + col;
    } else {
        address = 0xC0 + col;
    }

    digitalWrite(lcd_ptr->rs, LOW); // Command mode
    out(address);
    delayMicroseconds(40);          // Standard command execution time
}

void initalize(int rs, int e, int d4, int d5, int d6, int d7){
  //set variables
  lcd_ptr->rs = rs;
  lcd_ptr->e = e;
  lcd_ptr->d4 = d4;
  lcd_ptr->d5 = d5;
  lcd_ptr->d6 = d6;
  lcd_ptr->d7 = d7;
  //lcd_ptr->backlight = backlight;

  //set pinMode for each pin
  wiringPiSetup();
  pinMode(lcd_ptr->rs, OUTPUT);
  pinMode(lcd_ptr->e, OUTPUT);
  pinMode(lcd_ptr->d4, OUTPUT);
  pinMode(lcd_ptr->d5, OUTPUT);
  pinMode(lcd_ptr->d6, OUTPUT);
  pinMode(lcd_ptr->d7, OUTPUT);

  //set RS to low for configuring settings
  digitalWrite(lcd_ptr->rs, LOW);

  //inialize the lcd to 4bit mode
  WriteData(0x03);
  pulse();
  delay(5);

  WriteData(0x03);
  pulse();
  delayMicroseconds(120);

  WriteData(0x03);
  pulse();
  delayMicroseconds(120);

  WriteData(0x02);
  pulse();

  //normal settings for LCD now

  out(0x28); //set to 4bit mode

  out(0x0c); // display ON
  out(0x06);
  out(0x01); // clear display
  delay(2);
}









