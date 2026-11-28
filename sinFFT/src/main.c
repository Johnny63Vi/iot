
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <arm_math.h>

#define M_PI 3.14159265359
#define FFT_SIZE 256  


double buf[256];

float samples[FFT_SIZE * 2];
float samples2[FFT_SIZE * 2];
float freqDomain[FFT_SIZE];
float freqDomain2[FFT_SIZE];
float timeDomain[FFT_SIZE];
double signaal1rij[FFT_SIZE];
double signaal2rij[FFT_SIZE];

void sinus()
{
    const unsigned int gr=255;
    unsigned i=0;
    while(true) {

        //float k= i*(2*M_PI)/gr;
        double k= i*(2*M_PI)/gr;
   
        //float signaal1 = sin(8 *k);
        double signaal1 = sin(8 *k);
        signaal1rij[i]=signaal1;
        //float signaal2 = sin(k);
        double signaal2 = sin(k);


        signaal2rij[i]=signaal2;
        float optel = signaal1 +signaal2;
       
        buf[i]=optel;
        samples[2*i]=optel;
        samples[2*i+1] = 0.0;  
        timeDomain[i] = samples[2*i];


        i++;
        if(k >2*M_PI) {
            k=0;i=0;
            arm_cfft_radix4_instance_f32 fft_inst;  
            arm_cfft_radix4_init_f32(&fft_inst, FFT_SIZE, 0, 1);
            arm_cfft_radix4_f32(&fft_inst, samples);
            arm_cmplx_mag_f32(samples, freqDomain, FFT_SIZE);
     

            for (int i=0; i<FFT_SIZE; i++) {
                 if( i < 10 && (samples[i] > 1 || samples[i] < -1  ) ) {
                     samples2[i]=samples2[i-1];
                 }
                 else {
                     samples2[i]=samples[i];
                }
            }

            arm_cmplx_mag_f32(samples2, freqDomain2, FFT_SIZE);     //absolute waarde van het freq domein na aanpassingen
            arm_cfft_radix4_init_f32(&fft_inst, FFT_SIZE, 1, 1);   //initialisatie voor de inverse FFT
            arm_cfft_radix4_f32(&fft_inst, samples2);
            printf("einde ronde\n");
            for (int i = 1; i < 127; i++) { // print only first half, the others are imaginary
                printf("%.3f\t%.3f\t%.3f\t", 3 + signaal1rij[i], 5 + signaal2rij[i],buf[i]);
                printf("%f\t%f\t",(double)freqDomain[i],(double)freqDomain2[i]);
                printf("%f\n",(double) samples2[2 * i]);
                k_sleep(K_MSEC(5)); 
            }
        
       }  

    }
}    




int main()
{
    
   sinus();
}


