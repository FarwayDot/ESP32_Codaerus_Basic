/* Revisión de enteros con y sin signo */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_log.h"

uint8_t Bin8[8];

int8_t a_i = 0;
int8_t b_i = 0;

void Convert_to_binary(uint8_t num);
void print_int8_t(int8_t num);

void app_main(void)
{

    a_i = 5;
    b_i = -5;

    Convert_to_binary(a_i); 
    Convert_to_binary(b_i); 
    printf("\n");

}


void Convert_to_binary(uint8_t num)
{
	uint8_t index = 0;

	for(index=0; index<=7;index++)
	{
		Bin8[index] = num&(1<<index)?1:0;
	}

	//printf("\nNúmero de 8bits: ");

	for(index=8; index>=1; index--)
	{
		if((index % 4 == 0) & (index != 0))
		{
			printf(" ");
		}
		printf("%u", Bin8[index-1]);
	}

	printf("\n");
}
