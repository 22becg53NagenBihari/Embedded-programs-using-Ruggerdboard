#include<stdio.h>
#include<stdlib.h>
#include<signal.h>
#include<unistd.h>

#include "mraa/aio.h"

#define AIO_PORT 6

volatile sig_atomic_t flag =1;

int main()
{
	mraa_aio_context aio;
	uint16_t value = 0;
	float float_value = 0.0;

	mraa_init();
	
	aio = mraa_aio_init(AIO_PORT);
	
	while (flag) {
	value = mraa_aio_read(aio);
	float_value = mraa_aio_read_float(aio);
	fprintf(stdout, "ADC A0 read %x - %d\n", value, value);
	fprintf(stdout, "ADC A0 read float - %.5f\n", float_value);
	}

	mraa_deinit();
}
