//DELAY//
#include”header.h”
Void delay_ms(unsigned int ms)
{
T0PR=15000-1;
T0PC=T0TC=0;
T0TCR=1;
While(T0TC<ms);
T0TCR=0;
}
Void delay_sec(unsigned int sec)
{
T0PR=15000000-1;
T0PC=T0TC=0;
T0TCR=1;
While(T0TC<sec);
T0TCR=0;
}