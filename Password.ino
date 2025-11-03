/* @file CustomKeypad.pde
|| @version 1.0
|| @author Alexander Brevig
|| @contact alexanderbrevig@gmail.com
||
|| @description
|| | Demonstrates changing the keypad size and key values.
|| #
*/
#include <Keypad.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);
const byte ROWS = 4; //four rows
const byte COLS = 4; //four columns
//define the cymbols on the buttons of the keypads
char hexaKeys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {2, 3, 4, 5}; //connect to the row pinouts of the keypad
byte colPins[COLS] = {6, 7, 8, 9}; //connect to the column pinouts of the keypad
int c = 11;
int x[5],z[5]={'A','B','2','3','9'},i,ch = 1;
//initialize an instance of class NewKeypad
Keypad customKeypad = Keypad( makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS); 

void setup(){
  lcd.init();                      // initialize the lcd 
  lcd.backlight();
  Serial.begin(9600);
}
  
void loop(){
  char customKey = customKeypad.getKey();
    if(c == 17){
      lcd.clear();
      c = 11;
      i = 0;
      ch = 1;
    }
    lcd.setCursor(0,0);
    lcd.print("password = ");
  if (customKey){
    x[i]= customKey;
    if(strcmp(x[i],z[i])== 0 && ch == 1)
      ch = 1;
    else
      ch = 0;
    i++;
    lcd.setCursor(c++,0);
    lcd.print(customKey);
    //Serial.println(customKey);
  }
  if(ch == 0 && i>=5){
      lcd.clear();
      lcd.setCursor(5,0);
      lcd.print("Wrong!!");
      delay(2000);
      lcd.clear();
      c = 17;
  }
  else if(i>=5){
   lcd.clear();
   lcd.setCursor(5,0);
   lcd.print("Enter :)"); 
   delay(2000);
   lcd.clear();
   c = 17;
  }
}
