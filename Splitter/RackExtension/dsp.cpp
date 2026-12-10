#include "JukeboxTypes.h"
#include "Jukebox.h"
#include "dsp.h"
#include "properties.h"
#include "outputs.h"

#define my_fabs(a) (((a) < 0) ? -(a) : (a)) 

// --- Public ---
dsp_t::dsp_t(data_t const *const properties_init, outputs_t *const outputs_init) : 
	properties(properties_init), outputs(outputs_init) {
}

void dsp_t::reset(void) {

}

void dsp_t::init(dsp_t const *const prev) {
	if (prev) {
	}
}

void dsp_t::transport(double play_position) {
	if (play_position) {
	}
}

void dsp_t::process(TJBox_AudioSample **input_buffers, TJBox_AudioSample **output_buffers, int batch_size) {
	// LED Variables
	bool audio_out_1a_silent = true;
	bool audio_out_1b_silent = true;
	bool audio_out_1c_silent = true;
	bool audio_out_1d_silent = true;
	bool audio_out_2a_silent = true;
	bool audio_out_2b_silent = true;
	bool audio_out_2c_silent = true;
	bool audio_out_2d_silent = true;
	bool audio_out_3a_silent = true;
	bool audio_out_3b_silent = true;
	bool audio_out_3c_silent = true;
	bool audio_out_3d_silent = true;
	bool audio_out_4a_silent = true;
	bool audio_out_4b_silent = true;
	bool audio_out_4c_silent = true;
	bool audio_out_4d_silent = true;
	bool audio_out_5a_silent = true;
	bool audio_out_5b_silent = true;
	bool audio_out_5c_silent = true;
	bool audio_out_5d_silent = true;
	bool audio_out_6a_silent = true;
	bool audio_out_6b_silent = true;
	bool audio_out_6c_silent = true;
	bool audio_out_6d_silent = true;
	bool audio_out_7a_silent = true;
	bool audio_out_7b_silent = true;
	bool audio_out_7c_silent = true;
	bool audio_out_7d_silent = true;
	bool audio_out_8a_silent = true;
	bool audio_out_8b_silent = true;
	bool audio_out_8c_silent = true;
	bool audio_out_8d_silent = true;

	// Processing
	for (int i = 0; i < batch_size; i++) {
		// Group 1
		if (properties->audio_in_1_connected && my_fabs(input_buffers[AUDIO_IN_1][i]) > kJBox_SilentThreshold) {
			output_buffers[AUDIO_OUT_1A][i] = input_buffers[AUDIO_IN_1][i];
			output_buffers[AUDIO_OUT_1B][i] = input_buffers[AUDIO_IN_1][i];
			output_buffers[AUDIO_OUT_1C][i] = input_buffers[AUDIO_IN_1][i];
			output_buffers[AUDIO_OUT_1D][i] = input_buffers[AUDIO_IN_1][i];
			if (properties->d_inverted) {
				output_buffers[AUDIO_OUT_1D][i] *= -1;
			}
			if (properties->audio_out_1a_connected) audio_out_1a_silent = false;
			if (properties->audio_out_1b_connected) audio_out_1b_silent = false;
			if (properties->audio_out_1c_connected) audio_out_1c_silent = false;
			if (properties->audio_out_1d_connected) audio_out_1d_silent = false;
		}
		else {
			output_buffers[AUDIO_OUT_1A][i] = 0.0;
			output_buffers[AUDIO_OUT_1B][i] = 0.0;
			output_buffers[AUDIO_OUT_1C][i] = 0.0;
			output_buffers[AUDIO_OUT_1D][i] = 0.0;
		}
		// Group 2
		if (properties->audio_in_2_connected && my_fabs(input_buffers[AUDIO_IN_2][i]) > kJBox_SilentThreshold) {
			output_buffers[AUDIO_OUT_2A][i] = input_buffers[AUDIO_IN_2][i];
			output_buffers[AUDIO_OUT_2B][i] = input_buffers[AUDIO_IN_2][i];
			output_buffers[AUDIO_OUT_2C][i] = input_buffers[AUDIO_IN_2][i];
			output_buffers[AUDIO_OUT_2D][i] = input_buffers[AUDIO_IN_2][i];
			if (properties->d_inverted) {
				output_buffers[AUDIO_OUT_2D][i] *= -1;
			}
			if (properties->audio_out_2a_connected) audio_out_2a_silent = false;
			if (properties->audio_out_2b_connected) audio_out_2b_silent = false;
			if (properties->audio_out_2c_connected) audio_out_2c_silent = false;
			if (properties->audio_out_2d_connected) audio_out_2d_silent = false;
		}
		else {
			output_buffers[AUDIO_OUT_2A][i] = 0.0;
			output_buffers[AUDIO_OUT_2B][i] = 0.0;
			output_buffers[AUDIO_OUT_2C][i] = 0.0;
			output_buffers[AUDIO_OUT_2D][i] = 0.0;
		}
		// Group 3
		if (properties->audio_in_3_connected && my_fabs(input_buffers[AUDIO_IN_3][i]) > kJBox_SilentThreshold) {
			output_buffers[AUDIO_OUT_3A][i] = input_buffers[AUDIO_IN_3][i];
			output_buffers[AUDIO_OUT_3B][i] = input_buffers[AUDIO_IN_3][i];
			output_buffers[AUDIO_OUT_3C][i] = input_buffers[AUDIO_IN_3][i];
			output_buffers[AUDIO_OUT_3D][i] = input_buffers[AUDIO_IN_3][i];
			if (properties->d_inverted) {
				output_buffers[AUDIO_OUT_3D][i] *= -1;
			}
			if (properties->audio_out_3a_connected) audio_out_3a_silent = false;
			if (properties->audio_out_3b_connected) audio_out_3b_silent = false;
			if (properties->audio_out_3c_connected) audio_out_3c_silent = false;
			if (properties->audio_out_3d_connected) audio_out_3d_silent = false;
		}
		else {
			output_buffers[AUDIO_OUT_3A][i] = 0.0;
			output_buffers[AUDIO_OUT_3B][i] = 0.0;
			output_buffers[AUDIO_OUT_3C][i] = 0.0;
			output_buffers[AUDIO_OUT_3D][i] = 0.0;
		}
		// Group 4
		if (properties->audio_in_4_connected && my_fabs(input_buffers[AUDIO_IN_4][i]) > kJBox_SilentThreshold) {
			output_buffers[AUDIO_OUT_4A][i] = input_buffers[AUDIO_IN_4][i];
			output_buffers[AUDIO_OUT_4B][i] = input_buffers[AUDIO_IN_4][i];
			output_buffers[AUDIO_OUT_4C][i] = input_buffers[AUDIO_IN_4][i];
			output_buffers[AUDIO_OUT_4D][i] = input_buffers[AUDIO_IN_4][i];
			if (properties->d_inverted) {
				output_buffers[AUDIO_OUT_4D][i] *= -1;
			}
			if (properties->audio_out_4a_connected) audio_out_4a_silent = false;
			if (properties->audio_out_4b_connected) audio_out_4b_silent = false;
			if (properties->audio_out_4c_connected) audio_out_4c_silent = false;
			if (properties->audio_out_4d_connected) audio_out_4d_silent = false;
		}
		else {
			output_buffers[AUDIO_OUT_4A][i] = 0.0;
			output_buffers[AUDIO_OUT_4B][i] = 0.0;
			output_buffers[AUDIO_OUT_4C][i] = 0.0;
			output_buffers[AUDIO_OUT_4D][i] = 0.0;
		}
		// Group 5
		if (properties->audio_in_5_connected && my_fabs(input_buffers[AUDIO_IN_5][i]) > kJBox_SilentThreshold) {
			output_buffers[AUDIO_OUT_5A][i] = input_buffers[AUDIO_IN_5][i];
			output_buffers[AUDIO_OUT_5B][i] = input_buffers[AUDIO_IN_5][i];
			output_buffers[AUDIO_OUT_5C][i] = input_buffers[AUDIO_IN_5][i];
			output_buffers[AUDIO_OUT_5D][i] = input_buffers[AUDIO_IN_5][i];
			if (properties->d_inverted) {
				output_buffers[AUDIO_OUT_5D][i] *= -1;
			}
			if (properties->audio_out_5a_connected) audio_out_5a_silent = false;
			if (properties->audio_out_5b_connected) audio_out_5b_silent = false;
			if (properties->audio_out_5c_connected) audio_out_5c_silent = false;
			if (properties->audio_out_5d_connected) audio_out_5d_silent = false;
		}
		else {
			output_buffers[AUDIO_OUT_5A][i] = 0.0;
			output_buffers[AUDIO_OUT_5B][i] = 0.0;
			output_buffers[AUDIO_OUT_5C][i] = 0.0;
			output_buffers[AUDIO_OUT_5D][i] = 0.0;
		}
		// Group 6
		if (properties->audio_in_6_connected && my_fabs(input_buffers[AUDIO_IN_6][i]) > kJBox_SilentThreshold) {
			output_buffers[AUDIO_OUT_6A][i] = input_buffers[AUDIO_IN_6][i];
			output_buffers[AUDIO_OUT_6B][i] = input_buffers[AUDIO_IN_6][i];
			output_buffers[AUDIO_OUT_6C][i] = input_buffers[AUDIO_IN_6][i];
			output_buffers[AUDIO_OUT_6D][i] = input_buffers[AUDIO_IN_6][i];
			if (properties->d_inverted) {
				output_buffers[AUDIO_OUT_6D][i] *= -1;
			}
			if (properties->audio_out_6a_connected) audio_out_6a_silent = false;
			if (properties->audio_out_6b_connected) audio_out_6b_silent = false;
			if (properties->audio_out_6c_connected) audio_out_6c_silent = false;
			if (properties->audio_out_6d_connected) audio_out_6d_silent = false;
		}
		else {
			output_buffers[AUDIO_OUT_6A][i] = 0.0;
			output_buffers[AUDIO_OUT_6B][i] = 0.0;
			output_buffers[AUDIO_OUT_6C][i] = 0.0;
			output_buffers[AUDIO_OUT_6D][i] = 0.0;
		}
		// Group 7
		if (properties->audio_in_7_connected && my_fabs(input_buffers[AUDIO_IN_7][i]) > kJBox_SilentThreshold) {
			output_buffers[AUDIO_OUT_7A][i] = input_buffers[AUDIO_IN_7][i];
			output_buffers[AUDIO_OUT_7B][i] = input_buffers[AUDIO_IN_7][i];
			output_buffers[AUDIO_OUT_7C][i] = input_buffers[AUDIO_IN_7][i];
			output_buffers[AUDIO_OUT_7D][i] = input_buffers[AUDIO_IN_7][i];
			if (properties->d_inverted) {
				output_buffers[AUDIO_OUT_7D][i] *= -1;
			}
			if (properties->audio_out_7a_connected) audio_out_7a_silent = false;
			if (properties->audio_out_7b_connected) audio_out_7b_silent = false;
			if (properties->audio_out_7c_connected) audio_out_7c_silent = false;
			if (properties->audio_out_7d_connected) audio_out_7d_silent = false;
		}
		else {
			output_buffers[AUDIO_OUT_7A][i] = 0.0;
			output_buffers[AUDIO_OUT_7B][i] = 0.0;
			output_buffers[AUDIO_OUT_7C][i] = 0.0;
			output_buffers[AUDIO_OUT_7D][i] = 0.0;
		}
		// Group 8
		if (properties->audio_in_8_connected && my_fabs(input_buffers[AUDIO_IN_8][i]) > kJBox_SilentThreshold) {
			output_buffers[AUDIO_OUT_8A][i] = input_buffers[AUDIO_IN_8][i];
			output_buffers[AUDIO_OUT_8B][i] = input_buffers[AUDIO_IN_8][i];
			output_buffers[AUDIO_OUT_8C][i] = input_buffers[AUDIO_IN_8][i];
			output_buffers[AUDIO_OUT_8D][i] = input_buffers[AUDIO_IN_8][i];
			if (properties->d_inverted) {
				output_buffers[AUDIO_OUT_8D][i] *= -1;
			}
			if (properties->audio_out_8a_connected) audio_out_8a_silent = false;
			if (properties->audio_out_8b_connected) audio_out_8b_silent = false;
			if (properties->audio_out_8c_connected) audio_out_8c_silent = false;
			if (properties->audio_out_8d_connected) audio_out_8d_silent = false;
		}
		else {
			output_buffers[AUDIO_OUT_8A][i] = 0.0;
			output_buffers[AUDIO_OUT_8B][i] = 0.0;
			output_buffers[AUDIO_OUT_8C][i] = 0.0;
			output_buffers[AUDIO_OUT_8D][i] = 0.0;
		}
	}
	// Set LEDs
	outputs->led_1a = 0;
	outputs->led_1b = 0;
	outputs->led_1c = 0;
	outputs->led_1d = 0;
	outputs->led_2a = 0;
	outputs->led_2b = 0;
	outputs->led_2c = 0;
	outputs->led_2d = 0;
	outputs->led_3a = 0;
	outputs->led_3b = 0;
	outputs->led_3c = 0;
	outputs->led_3d = 0;
	outputs->led_4a = 0;
	outputs->led_4b = 0;
	outputs->led_4c = 0;
	outputs->led_4d = 0;
	outputs->led_5a = 0;
	outputs->led_5b = 0;
	outputs->led_5c = 0;
	outputs->led_5d = 0;
	outputs->led_6a = 0;
	outputs->led_6b = 0;
	outputs->led_6c = 0;
	outputs->led_6d = 0;
	outputs->led_7a = 0;
	outputs->led_7b = 0;
	outputs->led_7c = 0;
	outputs->led_7d = 0;
	outputs->led_8a = 0;
	outputs->led_8b = 0;
	outputs->led_8c = 0;
	outputs->led_8d = 0;
	if (!audio_out_1a_silent) outputs->led_1a = 10;
	if (!audio_out_1b_silent) outputs->led_1b = 10;
	if (!audio_out_1c_silent) outputs->led_1c = 10;
	if (!audio_out_1d_silent) outputs->led_1d = 10;
	if (!audio_out_2a_silent) outputs->led_2a = 10;
	if (!audio_out_2b_silent) outputs->led_2b = 10;
	if (!audio_out_2c_silent) outputs->led_2c = 10;
	if (!audio_out_2d_silent) outputs->led_2d = 10;
	if (!audio_out_3a_silent) outputs->led_3a = 10;
	if (!audio_out_3b_silent) outputs->led_3b = 10;
	if (!audio_out_3c_silent) outputs->led_3c = 10;
	if (!audio_out_3d_silent) outputs->led_3d = 10;
	if (!audio_out_4a_silent) outputs->led_4a = 10;
	if (!audio_out_4b_silent) outputs->led_4b = 10;
	if (!audio_out_4c_silent) outputs->led_4c = 10;
	if (!audio_out_4d_silent) outputs->led_4d = 10;
	if (!audio_out_5a_silent) outputs->led_5a = 10;
	if (!audio_out_5b_silent) outputs->led_5b = 10;
	if (!audio_out_5c_silent) outputs->led_5c = 10;
	if (!audio_out_5d_silent) outputs->led_5d = 10;
	if (!audio_out_6a_silent) outputs->led_6a = 10;
	if (!audio_out_6b_silent) outputs->led_6b = 10;
	if (!audio_out_6c_silent) outputs->led_6c = 10;
	if (!audio_out_6d_silent) outputs->led_6d = 10;
	if (!audio_out_7a_silent) outputs->led_7a = 10;
	if (!audio_out_7b_silent) outputs->led_7b = 10;
	if (!audio_out_7c_silent) outputs->led_7c = 10;
	if (!audio_out_7d_silent) outputs->led_7d = 10;
	if (!audio_out_8a_silent) outputs->led_8a = 10;
	if (!audio_out_8b_silent) outputs->led_8b = 10;
	if (!audio_out_8c_silent) outputs->led_8c = 10;
	if (!audio_out_8d_silent) outputs->led_8d = 10;
}
