
#include "io430.h"
#include "displayLCD.h"
#include "teclado_debounce.h"

unsigned char status=0;
unsigned char tecla=0;
unsigned char duty=45;
unsigned char prtg=0;


unsigned char cont_init=0;
unsigned char cont_passos=0;

#define Cycles       999   // F=1khz
#define Half_Cycle   473   //

/*----------------------------------------------------------------------------*/
void timer_init (void){
  
//    TA0R=0;
  //  TACTL |= TACLR;   //ZERA TAR E DIV
//  TACTL |= (TASSEL1|ID1+MC_1);  //SELECIONA SMCLK 
  
//  TACCR0 = Cycles;
//  TACCR1 = Half_Cycle;
  
  
//  TACCR0 = 4000; //1s @4000Hz
  
//  TACTL_bit.TAIFG = 0; //LIMPA FLAG
//  TACTL_bit.TAIE = 1; //HABILITA INTERRUPÇÃO
  
//  TACTL |= (MC0);   //CRESCENTE
  
  TACTL=TASSEL_2+MC_1+ID_0;
  TACCR0 = 999;  //1KHZ
  TACCR1=(10*duty);
  TACCTL1=OUTMOD_7;
  
}
/*----------------------------------------------------------------------------*/
void clock_xt2_init(void){
  
    BCSCTL1&=~XT2OFF;//turn on XT2
  __delay_cycles(1000);//awaits to have stable XT2
  
  while (IFG1_bit.OFIFG){
    IFG1_bit.OFIFG =0;//Limpa Interrupt Flag, que indica erro
    __delay_cycles(1000);//awaits to have stable XT2
  }
  
//  BCSCTL1|=(SELM1); //liga oscilador XT2 - 4 MHz  
  BCSCTL2|=(SELS); //SMCLK FROM XT2 
  
}
/*----------------------------------------------------------------------------*/
void rampa_linear(void){
  TA0CCR1= Half_Cycle;           // Coloca no 50% com ajuste de offset.
 cont_init = 200;
 cont_passos = 50;
   //
  TACCTL0 = CCIE;
   __bis_SR_register(GIE);   	// Habilita interrupção geral

  //
   while( cont_passos != 0)
   {
   while(1)
   {   if(cont_init == 0)
          break;
   }
   TA0CCR1+=10;			//Incrementa DT
   cont_init = 200;
   cont_passos--;
   }
   TACCTL0_bit.CCIE = 0;
   __bic_SR_register(GIE);   	// Habilita interrupção geral

  
}

/*----------------------------------------------------------------------------*/
int main( void )
{
  // Stop watchdog timer to prevent time out reset
  WDTCTL = WDTPW + WDTHOLD;
  

  P1OUT |= 0x04;   //CONFIGURA P1.2 COMO SAÍDA
  P1SEL |= 0x04;   //CONFIGURA P1.2 COMO FUNÇÃO ESPECIAL
  
  clock_xt2_init();
  timer_init();
  LCD_Init();
  Teclado_Init();
 
  //  __enable_interrupt(); 
  
  LCD_PosicaoCursor(1,1);
  LCD_EscreveFrase("Duty Cycle:");
  LCD_PosicaoCursor(2,6);
  LCD_EscreveFrase("  %");
  LCD_EscreveInteiro(duty);
  prtg = (duty/100);
  TACCR1 = (TACCR0*duty);
  
  while(1)
  {  
    Teclado_Varredura_debounced();
    status= Teclado_Status();
    
    if(status){    

      tecla=Teclado_Leitura();
      
       if(tecla) {
        
        if(tecla=='1'){
          duty--;
        LCD_PosicaoCursor(2,6);
        LCD_EscreveInteiro(duty);
        prtg = (duty/100);
        TACCR1 = (TACCR0*duty);
        }
        
        if(tecla=='2'){
          duty=50;
        LCD_PosicaoCursor(2,6);
        LCD_EscreveFrase("50%");
        prtg = (50/100);
        TACCR1 = (TACCR0*duty);        
        }
        
        if(tecla=='3'){
          duty++;
        LCD_PosicaoCursor(2,6);
        LCD_EscreveInteiro(duty);
        prtg = (duty/100);
        TACCR1 = (TACCR0*duty);
        }
        
        if(tecla=='5'){ 
          duty=0;
        LCD_PosicaoCursor(2,6);
        LCD_EscreveInteiro(duty);
        TACCR1 = 1000;
        }
        
        if(tecla=='7'){ 
          duty=10;
        LCD_PosicaoCursor(2,6);
        LCD_EscreveInteiro(duty);
        prtg = (duty/100);
        TACCR1 = (TACCR0*duty);
        }
        
        if(tecla=='8'){
          rampa_linear();
        }
      }
    }
  }
  
}


//Interrupção do Timer
//#pragma vector=TIMERA1_VECTOR//Qual interrupção
//__interrupt void TMR_ISR()//Função de tratamento de interrupção
//
//{ 
//}
