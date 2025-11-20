#include<lpc21xx.h>
/*void delay(int ms)
{
	T0PR=15000000-1;
	T0TCR=0x01;
	while(T0TC < ms);
	T0TCR=0X03;
	T0TCR=0X00;



} */
void delay_ms(int ms)
{
	T1PR=15000-1;
	T1TCR=0x01;
	while(T1TC < ms);
	T1TCR=0X03;
	T1TCR=0X00;



}

