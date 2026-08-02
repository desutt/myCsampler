#include <stdio.h>
#include <math.h>
#include <windows.h>

#define SAMPLE_RATE 44100
#define PI 3.14159265358979323846

FILE* ffplay_init(void);
void ffplay_close(FILE *pipe);
void sample(FILE *pipe, float freq, int amp, int duration_ms);
void chord(FILE *pipe, float freq1, float freq2, float freq3, float freq4,int amp, int duration_ms);

int main() {
    FILE *pipe = ffplay_init();

    chord(pipe, 261.63, 329.63, 392.00, 0, 32000, 3000);
    chord(pipe, 349.23, 440.00, 523.25, 0, 32000, 3000);
    chord(pipe, 392.00, 493.88, 587.33, 0, 32000, 3000);
    chord(pipe, 261.63, 329.63, 392.00, 0, 32000, 3000);
    
    ffplay_close(pipe);
    return 0;    

}

FILE* ffplay_init(){
    FILE *pipe = popen("ffplay -f s16le -ar 44100 -i pipe:", "wb");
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

        sample = (short)(amp * sin(phase));
        fwrite(&sample, sizeof(short), 1, pipe);
        phase += phase_increment;
        if (phase >= 2.0 * PI) phase = 0.0;

    }

}

void chord(FILE *pipe, float freq1, float freq2, float freq3, float freq4,int amp, int duration_ms) {
    double phase1 = 0.0, phase2 = 0.0, phase3 = 0.0, phase4 = 0.0;
    double phase_increment1 = 2.0 * PI * freq1 / SAMPLE_RATE;
    double phase_increment2 = 2.0 * PI * freq2 / SAMPLE_RATE;
    double phase_increment3 = 2.0 * PI * freq3 / SAMPLE_RATE;
    double phase_increment4 = 2.0 * PI * freq4 / SAMPLE_RATE;
    short sample;
    long total_duration = (long)(SAMPLE_RATE * duration_ms / 1000 );

    for(long i = 0; i < total_duration; i++) {
        double sum = (sin(phase1) + sin(phase2) + sin(phase3) + sin(phase4)) / 4.0;
        sample = (short)(amp * sum);
        fwrite(&sample, sizeof(short), 1, pipe);
        phase1 += phase_increment1;
        phase2 += phase_increment2;
        phase3 += phase_increment3;
        phase4 += phase_increment4;
        if (phase1 >= 2.0 * PI) phase1 = 0.0;
        if (phase2 >= 2.0 * PI) phase2 = 0.0;
        if (phase3 >= 2.0 * PI) phase3 = 0.0;
        if (phase4 >= 2.0 * PI) phase4 = 0.0;

    }
}

