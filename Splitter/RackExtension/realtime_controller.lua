-- Audio Splitter Controller
-- Copyright 2014 Blamsoft, Inc.
format_version = "1.0"

sample_rate_setup = {
	native = {
		22050,
		44100,
		48000,
		88200,
		96000,
		192000
	}
}

rt_input_setup = {
	notify = {
		"/environment/*",
		"/transport/play_pos",
		"/transport/tempo",
		"/transport/request_reset_audio",
		"/custom_properties/*",
        "/audio_inputs/audio_in_1/*",
        "/audio_inputs/audio_in_2/*",
        "/audio_inputs/audio_in_3/*",
        "/audio_inputs/audio_in_4/*",
        "/audio_inputs/audio_in_5/*",
        "/audio_inputs/audio_in_6/*",
        "/audio_inputs/audio_in_7/*",
        "/audio_inputs/audio_in_8/*",
        "/audio_outputs/audio_out_1a/*",
        "/audio_outputs/audio_out_1b/*",
        "/audio_outputs/audio_out_1c/*",
        "/audio_outputs/audio_out_1d/*",
        "/audio_outputs/audio_out_2a/*",
        "/audio_outputs/audio_out_2b/*",
        "/audio_outputs/audio_out_2c/*",
        "/audio_outputs/audio_out_2d/*",
        "/audio_outputs/audio_out_3a/*",
        "/audio_outputs/audio_out_3b/*",
        "/audio_outputs/audio_out_3c/*",
        "/audio_outputs/audio_out_3d/*",
        "/audio_outputs/audio_out_4a/*",
        "/audio_outputs/audio_out_4b/*",
        "/audio_outputs/audio_out_4c/*",
        "/audio_outputs/audio_out_4d/*",
        "/audio_outputs/audio_out_5a/*",
        "/audio_outputs/audio_out_5b/*",
        "/audio_outputs/audio_out_5c/*",
        "/audio_outputs/audio_out_5d/*",
        "/audio_outputs/audio_out_6a/*",
        "/audio_outputs/audio_out_6b/*",
        "/audio_outputs/audio_out_6c/*",
        "/audio_outputs/audio_out_6d/*",
        "/audio_outputs/audio_out_7a/*",
        "/audio_outputs/audio_out_7b/*",
        "/audio_outputs/audio_out_7c/*",
        "/audio_outputs/audio_out_7d/*",
        "/audio_outputs/audio_out_8a/*",
        "/audio_outputs/audio_out_8b/*",
        "/audio_outputs/audio_out_8c/*",
        "/audio_outputs/audio_out_8d/*",
	}
}

