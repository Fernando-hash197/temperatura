#include <stdio.h>
#include <stdlib.h>     // rand() e srand()
#include <time.h>       // time()
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"


void pisca(int tempo, int vezes){
   gpio_set_direction(2,GPIO_MODE_OUTPUT);
    for (int i = 0; i < vezes; i++)
    {
  gpio_set_level(2,1);
  vTaskDelay(tempo / portTICK_PERIOD_MS);
  gpio_set_level(2,0);
  vTaskDelay(tempo / portTICK_PERIOD_MS);
    }
}


  void app_main(void )
  {
  // Inicializa a semente do gerador
  srand((unsigned int) time(NULL));

  while (1)
  {
  // Intervalo desejado
  int min = 39;
  int max = 60; 
  static int contador = 0;  
  // Fórmula para intervalo personalizado
  int temperatura = (rand() % (max - min + 1)) + min;
    

        

        gpio_set_direction(2,GPIO_MODE_OUTPUT);

        
       printf("Número aleatório entre 39 e 60: %d\n", temperatura);


         if  (temperatura>40 ) 
         
         
         { contador ++; 
          
          gpio_set_level (2,1);

          printf("overhead led ligado, contagem = %d\n", contador);

        //led fica ligado e somente piscará apos a contagem for maior que 5
         }
         
         if (contador >= 5) {
          contador = 5;
          pisca( 400, 2);
         }

        

             if (temperatura <40) 
        
             
              {
                (contador = 0);
                
                gpio_set_level (2,0);
        printf ("ok, led desligado\n");
          }
  
    
        
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}