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
#define WF_ROWS 25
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

#define COL1 FG_YELLOW
#define COL2 FG_ORANGE
#define COL3 FG_AQUA

static const LyricLine LYRICS[] = {
	{6.02, "Well you were laid in verse", COL1},
	{10.65, "Living on a promised word", COL1},
	{14.29, "Well, I am the rose you relinquished", COL1},
	{18.29, "again", COL1},
	{22.09, "You and I are down headfirst", COL1},
	{25.93, "In another world I heard", COL1},
	{29.81, "Well I have a feeling we're close", COL1},
	{33.05, "To the end", COL1},
	{36.01, "", COL1},
	{38.13, "So", COL1},
	{39.25, "Come on, come on", COL1},
	{44.05, "Out from underneath, who you were", COL1},
	{54.53, "Come on, come on now", COL1},
	{59.69, "You know that it's time to emerge", COL1},
	{68.05, "", COL1},
	{68.85, "Go ahead and wrap your arms around me", COL2},
	{72.41, "Arms around me", COL2},
	{74.25, "Arms around me, yeah", COL2},
	{76.49, "Go ahead and wrap your arms around me", COL2},
	{80.08, "Arms around me", COL2},
	{81.80, "", COL2},
	{82.00, "Arms around me, yeah", COL2},
	{84.12, "Go ahead and wrap your arms around me", COL2},
	{87.68, "Arms around me", COL2},
	{89.84, "Arms around me, yeah", COL2},
	{91.68, "Go ahead and wrap your arms around me", COL2},
	{95.20, "Arms around me", COL2},
	{97.16, "Arms around me", COL2},
	{98.32, "", FG_YELLOW},
	{99.36, "Are you carbide on my nano", COL3},
	{101.08, "Red glass on my lightbulb", COL3},
	{103.16, "Dark light on my culture", COL3},
	{104.76, "Sapphire on my white gold", COL3},
	{106.76, "Burst out of my chest and", COL3},
	{108.64, "Hide out in the vents", COL3},
	{110.36, "My blood beats so alive", COL3},
	{112.00, "Might bite right through your lens", COL3},
	{113.80, "It's midnight in my mind's eye", COL3},
	{116.24, "Drowning out the daylight", COL3},
	{118.28, "Godspeed to my enemies", COL3},
	{120.00, "Who've been askin' for that call-sign", COL3},
	{122.00, "You know the behavior", COL3},
	{123.76, "Canines of the savior", COL3},
	{126.00, "Glory to the legion", COL3},
	{127.72, "Trauma for the neighbors", COL3},
	{129.68, "", FG_YELLOW},
	{130.12, "Go ahead and wrap your arms around me", COL2},
	{133.44, "Arms around me", COL2},
	{135.28, "Arms around me, yeah", COL2},
	{137.40, "Go ahead and wrap your arms around me", COL2},
	{141.04, "Arms around me", COL2},
	{142.84, "Arms around me, yeah", COL2},
	{145.04, "Go ahead and wrap your arms around me", COL2},
	{148.56, "Arms around me", COL2},
	{150.72, "Arms around me, yeah", COL2},
	{152.68, "Go ahead and wrap your arms around me", COL2},
	{156.88, "Arms around me", COL2},
	{158.16, "Arms around me, yeah", COL2},
	{159.28, "", FG_YELLOW},
	{159.86, "I've got solar flares for your dead Gods", COL3},
	{161.98, "Space dust for your fuel rods", COL3},
	{163.98, "Dark days for your solstice", COL3},
	{165.66, "Dancing through the depths of", COL3},
	{167.70, "Hellfire, on the winds that", COL3},
	{169.50, "Started from within", COL3},
	{171.14, "My blood beats so alive", COL3},
	{173.02, "Might tear right right through my skin, so", COL3},
	{175.50, "Tell me what you meant by", COL3},
	{177.14, "\"Living past your half-life\"", COL3},
	{179.10, "In lockstep with the universe", COL3},
	{180.90, "And you're well-versed in the afterlife", COL3},
	{182.86, "You know that I'm", COL3},
	{184.42, "Sanctified by what's below", COL3},
	{186.42, "No matter what you do", COL3},
	{188.34, "No matter where you go", COL3},
	{190.34, "", FG_YELLOW},
	{190.78, "You might be the one", COL1},
	{193.58, "To take away the pain", COL1},
	{196.94, "And let my mind", COL1},
	{199.82, "Go quiet", COL1},
	{205.54, "And nothing else is quite", COL1},
	{208.94, "The same as how I feel", COL1},
	{212.18, "When I'm at", COL1},
	{215.14, "Your side", COL1},
	{220.34, "", COL1},
	{221.34, "Come on, come on", COL1},
	{226.86, "Out from underneath who you were", COL1},
	{237.42, "Come on, come on now", COL1},
	{242.14, "You know that it's time to emerge", COL1},
	{250.98, "", COL1},
	{251.70, "Go ahead and wrap your arms around me", COL2},
	{255.30, "Arms around me", COL2},
	{257.14, "Arms around me", COL2},
	{260.26, "", COL2},
	{289.90, "You might be the one", COL1},
	{292.62, "To take away the pain", COL1},
	{295.94, "And let my mind", COL1},
	{298.74, "Go quiet", COL1},
	{304.58, "And nothing else is quite", COL1},
	{307.90, "The same as how I feel", COL1},
	{311.30, "When I'm at", COL1},
	{314.10, "Your side", COL1},
	{320.44, "", COL1},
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

		for(int r = 0; r < 11; r++){

			if(r == 2) printf("\x1b[38;5;%dm  星辰 - STARDUST INFINITY SV1 // EMERGENCE [%.1fs]\x1b[0m\x1b[K\n", FG_GREEN, t);
			else if (r == 6) printf("\x1b[1;38;5;%dm  > %s\x1b[0m\x1b[K\n", current_lyric_col(t), current_lyric(t));
			else printf("\x1b[K\n");

		}

		for(int r = 0; r < WF_ROWS; r++){

			printf("\x1b[%d;1H", 12 + r);

			for(int c = 0; c < WF_COLS; c++){
				float v = wf[r][c];
				printf("\x1b[38;5;%dm%c", get_color(v, r), shade(v));
			}
			printf("\x1b[0m\x1b[K");

		}

		printf("\x1b[%d;1H\x1b[38;5;%dm\nTuned by DIY Labs // Transcription by nicklemore // Original song by Sleep Token\nThanks to Schokoi and Yoyo for support <3\nSVP and code for this visualization linked in the description\x1b[0m\x1b[K", 12 + WF_ROWS, FG_GRAY);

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