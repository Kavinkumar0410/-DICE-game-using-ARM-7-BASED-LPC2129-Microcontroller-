#include<lpc21xx.h>
#include "delay.h"
#define lcd_d 0xff
#define rs 1<<8
#define E 1<<9
unsigned int history[10];
int count=0;
int dice=0,i=0,j,ext1=0;
void lcd_init(void)	;
void lcd_cmd(int);
void lcd_data(char);
void lcd_string(unsigned char*)	;
void lcd_int(unsigned int,unsigned int);
void ext_int0_isr(void) __irq
{
	
	
	dice = T0PC+ 1;
	count++;
EXTINT=0X01;
	VICVectAddr=0;
	history[i++]=dice; 


}
void ext_int1_isr(void)__irq
{
    EXTINT=0X03;
	ext1=1;
	VICVectAddr=0;
	
}

int main()
{
lcd_init();
	PINSEL1=0X1;
	PINSEL0=1<<29;
	VICIntSelect=0;
	VICVectCntl0=(0X20)|14;
 VICVectAddr0=(unsigned long)ext_int0_isr;
 VICVectCntl1=(0X20)|15;
 VICVectAddr1= (unsigned long)ext_int1_isr;
 EXTMODE=0x01;									                                
 EXTPOLAR=0X01;
 T0PR=6-1;
	T0TCR=0X01;
 VICIntEnable=(1<<14) | (1<<15);
	//lcd_string("throw dice");
 while(1)
 {
	lcd_string("dice value");
	lcd_int(dice,count);
	if(i==10)
	{
		for(j=0;j<9;j++)
		{
			history[j]=history[j+1];
		}
		i=9;
	}
	if(ext1==1)
	{
	lcd_cmd(0x01);
	lcd_string("history");
	lcd_cmd(0XC0);
	for(j=0;j<10;j++)
	{													  
		lcd_data(history[j]+48);
	}
	delay_ms(2000);
	ext1=0;
	lcd_cmd(0x01);
	}
	
	
 }
 }
 void lcd_init(void)
{
	IODIR0=lcd_d | 1<<9 | 1<<8;
	lcd_cmd(0x01);
	lcd_cmd(0x02);
	lcd_cmd(0x0c);
	lcd_cmd(0x38);
	lcd_cmd(0x80);
}
void lcd_cmd(int cmd)
{
	IOCLR0=lcd_d;
	IOSET0=cmd;
	IOCLR0=rs;
	IOSET0=E;
	delay_ms(2);
	IOCLR0=E;
}
void lcd_data(char da)
{
	IOCLR0=lcd_d;
	IOSET0=da;
	IOSET0=rs;
	IOSET0=E;
	delay_ms(2);
	IOCLR0=E;

}
void lcd_string(unsigned char*s)
{
lcd_cmd(0x80);
while(*s)
{
	lcd_data(*s++);
}
}
void lcd_int(unsigned int dice_value,unsigned int count)
{
	lcd_cmd(0xc0);
	lcd_data((dice_value%10)+48);
	lcd_cmd(0xc7);
	lcd_data((count /100)+48);
	lcd_data((count /10)+48);
	lcd_data((count %10)+48);
}


