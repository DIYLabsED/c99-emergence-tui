#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <fftw3.h>
#include <locale.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define COLS 100
#define ROWS 40
#define WF_COLS 100
#define WF_ROWS 24
#define FFT_N 2048
#define SR 48000
#define WAV_PATH "song.wav"

#define FG_AQUA   6
#define FG_YELLOW 3
#define FG_ORANGE 208
#define FG_RED    1
#define FG_GREEN  2
#define FG_GRAY   245


typedef struct{
	double start_s;
	const char *text;
	int col;
} LyricLine;

static const LyricLine LYRICS[] = {
	{0.00, "星尘 - Emergence (Sleep Token)", FG_GREEN},
	{6.02, "Well you were laid in verse", FG_YELLOW},
	{10.65, "Living on a promised word", FG_YELLOW},
	{14.29, "Well I am the rose you relinquished", FG_YELLOW},
	{18.29, "Again", FG_YELLOW},
	{22.09, "You and I are down head first", FG_YELLOW},
	{25.93, "In another world I heard", FG_YELLOW},
	{29.81, "Well I have a feeling we're close", FG_YELLOW},
	{33.05, "To the end", FG_YELLOW},
	{36.01, "", FG_YELLOW},
	{38.13, "So", FG_YELLOW},
	{39.25, "Come on, come on", FG_YELLOW},
	{44.05, "Out from underneath who you were", FG_YELLOW},
	{54.53, "Come on, come on, now", FG_YELLOW},
	{59.69, "You know that it's time to emerge", FG_YELLOW},
	{68.05, "", FG_YELLOW},
	{68.85, "Go ahead and wrap your arms around me", FG_YELLOW},
	{72.41, "Arms around me", FG_YELLOW},
	{74.25, "Arms around me, yeah", FG_YELLOW},
	{76.49, "Go ahead and wrap your arms around me", FG_YELLOW},
	{80.08, "Arms around me", FG_YELLOW},
	{82.00, "Arms around me, yeah", FG_YELLOW},
	{84.12, "Go ahead and wrap your arms around me", FG_YELLOW},
	{87.68, "Arms around me", FG_YELLOW},
	{89.84, "Arms around me, yeah", FG_YELLOW},
	{91.68, "Go ahead and wrap your arms around me", FG_YELLOW},
	{95.20, "Arms around me", FG_YELLOW},
	{97.16, "Arms around me", FG_YELLOW},
	{98.32, "", FG_YELLOW},
	{99.36, "Are you carbide on my nano", FG_YELLOW},
	{101.08, "Red glass on my lightbulb", FG_YELLOW},
	{103.16, "Dark light on my cold chest", FG_YELLOW},
	{104.76, "Sapphire in my white gold", FG_YELLOW},
	{106.76, "Burst out of my chest and", FG_YELLOW},
	{108.64, "Hide out in the vents", FG_YELLOW},
	{110.36, "My blood beats so alive", FG_YELLOW},
	{112.00, "Might bite right through your lungs", FG_YELLOW},
	{113.80, "It's midnight in my mind's eye", FG_YELLOW},
	{116.24, "Drowning out the daylight", FG_YELLOW},
	{118.28, "Godspeed to my enemies", FG_YELLOW},
	{120.00, "Who've been asking for that callsign", FG_YELLOW},
	{122.00, "You know the behavior", FG_YELLOW},
	{123.76, "Canines of the savior", FG_YELLOW},
	{126.00, "Glory to the legion", FG_YELLOW},
	{127.72, "Trauma for the neighbors", FG_YELLOW},
	{129.68, "", FG_YELLOW},
	{130.12, "Go ahead and wrap your arms around me", FG_YELLOW},
	{133.44, "Arms around me", FG_YELLOW},
	{135.28, "Arms around me, yeah", FG_YELLOW},
	{137.40, "Go ahead and wrap your arms around me", FG_YELLOW},
	{141.04, "Arms around me", FG_YELLOW},
	{142.84, "Arms around me, yeah", FG_YELLOW},
	{145.04, "Go ahead and wrap your arms around me", FG_YELLOW},
	{148.56, "Arms around me", FG_YELLOW},
	{150.72, "Arms around me, yeah", FG_YELLOW},
	{152.68, "Go ahead and wrap your arms around me", FG_YELLOW},
	{156.88, "Arms around me", FG_YELLOW},
	{158.16, "Arms around me, yeah", FG_YELLOW},
	{159.28, "", FG_YELLOW},
	{159.86, "I've got solar flares for your death guns", FG_YELLOW},
	{161.98, "Space dust for your fuel rods", FG_YELLOW},
	{163.98, "Dark days for your solstice", FG_YELLOW},
	{165.66, "Dancing through the depths of", FG_YELLOW},
	{167.70, "Hellfire from the winds that", FG_YELLOW},
	{169.50, "Started from within", FG_YELLOW},
	{171.14, "My blood beats so alive", FG_YELLOW},
	{173.02, "Might tear right right through my skin, so", FG_YELLOW},
	{175.50, "Tell me what you meant by", FG_YELLOW},
	{177.14, "Living past your half-life", FG_YELLOW},
	{179.10, "In lockstep with the universe", FG_YELLOW},
	{180.90, "And you're well past the afterlife", FG_YELLOW},
	{182.86, "You know that I'm", FG_YELLOW},
	{184.42, "Sanctified by what's below", FG_YELLOW},
	{186.42, "No matter what you do", FG_YELLOW},
	{188.34, "No matter where you go", FG_YELLOW},
	{190.34, "", FG_YELLOW},
	{190.78, "You might be the one", FG_YELLOW},
	{193.58, "To take away the pain", FG_YELLOW},
	{196.94, "And let my mind", FG_YELLOW},
	{199.82, "Go quiet", FG_YELLOW},
	{205.54, "And nothing else is quite", FG_YELLOW},
	{208.94, "The same as how I feel", FG_YELLOW},
	{212.18, "When I'm at", FG_YELLOW},
	{215.14, "Your side", FG_YELLOW},
	{220.34, "", FG_YELLOW},
	{221.34, "Come on, come on", FG_YELLOW},
	{226.86, "Out from underneath who you were", FG_YELLOW},
	{237.42, "Come on, come on now", FG_YELLOW},
	{242.14, "You know that it's time to emerge", FG_YELLOW},
	{250.98, "", FG_YELLOW},
	{251.70, "Go ahead and wrap your arms around me", FG_YELLOW},
	{255.30, "Arms around me", FG_YELLOW},
	{257.14, "Arms around me", FG_YELLOW},
	{260.26, "", FG_YELLOW},
	{289.90, "You might be the one", FG_YELLOW},
	{292.62, "To take away the pain", FG_YELLOW},
	{295.94, "And let my mind", FG_YELLOW},
	{298.74, "Go quiet", FG_YELLOW},
	{304.58, "And nothing else is quite", FG_YELLOW},
	{307.90, "The same as how I feel", FG_YELLOW},
	{311.30, "When I'm at", FG_YELLOW},
	{314.10, "Your side", FG_YELLOW},
	{320.44, "", FG_YELLOW},
};
const size_t NUM_LYRICS = sizeof(LYRICS) / sizeof(LYRICS[0]);


float *load_wav_mono(const char *path, ma_uint64 *out_frames, ma_uint32 *out_sr){

	ma_decoder_config cfg = ma_decoder_config_init(ma_format_f32, 1, 48000);
	ma_decoder dec;
	ma_decoder_init_file(path, &cfg, &dec);

	ma_uint64 len = 0;
	ma_decoder_get_length_in_pcm_frames(&dec, &len);
	if(len == 0) len = 48000 * 180;

	float *mono = calloc(len, sizeof(float));
	if(!mono){
		ma_decoder_uninit(&dec);
		return NULL;
	}

	ma_uint64 read = 0;
	ma_decoder_read_pcm_frames(&dec, mono, len, &read);
	*out_sr = dec.outputSampleRate ? dec.outputSampleRate : 48000;
	ma_decoder_uninit(&dec);

	*out_frames = read;
	return mono;

}

char *current_lyric(double t){

	char *line = "";

	for(size_t i = 0; i < NUM_LYRICS && LYRICS[i].start_s <= t; i++){
		line = LYRICS[i].text;
	}

	return line;

}

int current_lyric_col(double t){

	int col = 0;

	for(size_t i = 0; i < NUM_LYRICS && LYRICS[i].start_s <= t; i++){
		col = LYRICS[i].col;
	}

	return col;

}

uint8_t get_color(float v, int age){

	if(v > 0.88f) return FG_RED;
	if(v > 0.72f) return FG_ORANGE;
	if(v > 0.3f) return FG_YELLOW;
	return (age > WF_ROWS / 2) ? FG_GRAY : FG_AQUA;

}

char shade(float v) {

    if (v > 0.85f) return '#';
    if (v > 0.60f) return '+';
    if (v > 0.35f) return '*';
    if (v > 0.15f) return '.';
    return ' ';

}

void fft_row(const float *mono, ma_uint64 total, ma_uint64 center, double *in, fftw_complex *out, fftw_plan plan, float *row){

	for(int i = 0; i < FFT_N; i++){

		int64_t idx = (int64_t)center - (FFT_N / 2) + i;
		double s = (idx >= 0 && (ma_uint64)idx < total) ? (double)mono[idx] : 0.0f;
		double w = 0.5 * (1.0f - cos(2.0f * M_PI * i / (FFT_N - 1)));
		in[i] = s * w;

	}

	fftw_execute(plan);

	int bins = FFT_N / 2;
	for(int c = 0; c < WF_COLS; c++){
		
		int b0 = (c * bins) / WF_COLS;
		int b1 = ((c + 1) * bins) / WF_COLS;
		if(b1 <= b0) b1 = b0 + 1;

		double sum = 0.0f;
		for(int b = b0; b < b1 && b < bins; b++){
			sum += hypot(out[b][0], out[b][1]);
		}

		double avg = sum / (b1 - b0);
		//double v = log10(1.0f + (sum / (b1 - b0)) * 0.25f) / 1.8f;
		double v = log10(1.0f + avg * 8.0f) / 1.3f;
		row[c] = (float)(v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v));

	}

}

int main(void){

	setlocale(LC_ALL, "");

	ma_uint64 total_frames = 0;
	ma_uint32 sr = 48000;
	float *mono = load_wav_mono(WAV_PATH, &total_frames, &sr);

	if(!mono){
		printf("Failed to load song %s\n", WAV_PATH);
		return 1;
	}

	double *in = fftw_malloc(sizeof(double) * FFT_N);
	fftw_complex *out = fftw_malloc(sizeof(fftw_complex) * (FFT_N / 2 + 1));
	fftw_plan plan = fftw_plan_dft_r2c_1d(FFT_N, in, out, FFTW_ESTIMATE);
	float wf[WF_ROWS][WF_COLS] = {0};

	printf("\x1b[?1049h\x1b[?25l\x1b[2J\x1b[H");
	printf("Press ENTER to start");

	int ch;
	while((ch = getchar()) != EOF && ch != '\n'){}

	struct timespec t0, now, slp = {.tv_sec = 0, .tv_nsec = 33333333L};
	clock_gettime(CLOCK_MONOTONIC, &t0);

	while(true){

		clock_gettime(CLOCK_MONOTONIC, &now);
		double t = (now.tv_sec - t0.tv_sec) + (now.tv_nsec - t0.tv_nsec) * 1e-9;
		ma_uint64 frame = (ma_uint64)(t * (double)sr);
		if(frame >= total_frames) break;

		for(int r = WF_ROWS - 1; r > 0; r--) memcpy(wf[r], wf[r - 1], sizeof(wf[r]));
		fft_row(mono, total_frames, frame, in, out, plan, wf[0]);

		printf("\x1b[H");

		for(int r = 0; r < 12; r++){

			if(r == 2) printf("\x1b[38;5;%dm  星辰 - STARDUST INFINITY // EMERGENCE [%.1fs]\x1b[0m\x1b[K\n", FG_GREEN, t);
			else if (r == 6) printf("\x1b[1;38;5;%dm  > %s\x1b[0m\x1b[K\n", current_lyric_col(t), current_lyric(t));
			else printf("\x1b[K\n");

		}

		for(int r = 0; r < WF_ROWS; r++){

			printf("\x1b[%d;1H", 13 + r);

			for(int c = 0; c < WF_COLS; c++){
				float v = wf[r][c];
				printf("\x1b[38;5;%dm%c", get_color(v, r), shade(v));
			}
			printf("\x1b[0m\x1b[K");

		}

		printf("\x1b[%d;1H\x1b[38;5;%dmTuned by DIY Labs // <3\x1b[0m\x1b[K", 13 + WF_ROWS, FG_GRAY);

		fflush(stdout);
		nanosleep(&slp, NULL);

	}

	printf("\x1b[?25h\x1b[?1049l");
    fflush(stdout);
    fftw_destroy_plan(plan);
    fftw_free(in);
    fftw_free(out);
    free(mono);
    return 0;

}