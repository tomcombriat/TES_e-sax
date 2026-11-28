#include <at24c256.h>

AT24C256 eprom(AT24C_ADDRESS_0,Wire1);




struct test {
int a;
int b;
};

test eepWrite;

void setup() {
 Serial.begin(115200);
Wire1.setSCL(15);
Wire1.setSDA(14);
Wire1.begin();

// = {1,5};
eprom.get(0, eepWrite);

}

void loop() {

Serial.print(eepWrite.a);
Serial.print(" ");
Serial.println(eepWrite.b);
delay(1000);
Serial.println(sizeof(test));

}
