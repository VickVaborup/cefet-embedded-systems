
#include "io430.h"

int main( void )
{
  // Stop watchdog timer to prevent time out reset
  WDTCTL = WDTPW + WDTHOLD;      //Desabilita watchdog

  P1DIR |=0X03;			//Configura P1.0 como saída (0b xxxx xxx1)
  P2DIR &=0XFC;			//Configura P2.0 como entrada (0b xxxx xxx0)
  while(1)                      //Executar uma série de comandos enquanto a condição definida for verdadeira (evitando reset da CPU no fim do código)
  {
    switch{P2IN&0x03)
    case 0b00:          
	  P1OUT|=0X01;
          break;
    case  0b01;
          P1OUT|=0X01
          break;
          case ob
            dd
              s
                
                
  }
  return 0;                     
}
  
 /* P1DIR |=0X01;			//Configura P1.0 como saída (0b xxxx xxx1)
  P2DIR &=0XFE;			//Configura P2.0 como entrada (0b xxxx xxx0)
  while(1)                      //Executar uma série de comandos enquanto a condição definida for verdadeira (evitando reset da CPU no fim do código)
  {
	if (P2IN&0x01)          //Pergunta se o sinal da chave é de nível lógico alto, se  a afirmação é verdadeira (0b 0000 000x)
	  P1OUT|=0X01;          //Se sim aciona o LED.0
	else                    //Aciona o caso em que o sinal da chave é de nível lógico baixo
	  P1OUT&=0XFE;          //Desliga o LED.0
  }
  return 0;                     
}
