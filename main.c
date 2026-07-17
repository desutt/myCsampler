#include <stdio.h>
#include <math.h>
#include <windows.h>

#define SAMPLE_RATE 44100
#define PI 3.14159265358979323846

FILE* ffplay_init(){
    FILE *pipe = popen("ffplay -f s16le -ar 44100 -i pipe: -fflags nobuffer -flags low_delay -analyzeduration 0 -probesize 32", "w");
    return pipe;

}


void ffplay_close(FILE *pipe) {
    pclose(pipe);
}


void sample(FILE *pipe, float freq, int amp, int duration_ms){
    double phase = 0.0;
    double phase_increment = 2.0 * PI * freq / SAMPLE_RATE;
    short sample;
    long total_duration = (long)(SAMPLE_RATE * duration_ms / 1000 );

    for(long i = 0; i < total_duration; i++) {

        sample = (short)(amp * ((phase / PI) - 1.0));
        fwrite(&sample, sizeof(short), 1, pipe);
        phase += phase_increment;
        if (phase >= 2.0 * PI) phase = 0.0;

    }

}

int main() {
    FILE *pipe = ffplay_init();
    sample(pipe, 109, 16000, 5000);
    ffplay_close(pipe);
    return 0;    

}