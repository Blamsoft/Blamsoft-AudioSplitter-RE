// Audio Splitter Properties
// Copyright 2013 Blamsoft, Inc.
#define AUDIO_IN_1 0
#define AUDIO_IN_2 1
#define AUDIO_IN_3 2
#define AUDIO_IN_4 3
#define AUDIO_IN_5 4
#define AUDIO_IN_6 5
#define AUDIO_IN_7 6
#define AUDIO_IN_8 7
#define AUDIO_OUT_1A 0
#define AUDIO_OUT_1B 1
#define AUDIO_OUT_1C 2
#define AUDIO_OUT_1D 3
#define AUDIO_OUT_2A 4
#define AUDIO_OUT_2B 5
#define AUDIO_OUT_2C 6
#define AUDIO_OUT_2D 7
#define AUDIO_OUT_3A 8
#define AUDIO_OUT_3B 9
#define AUDIO_OUT_3C 10
#define AUDIO_OUT_3D 11
#define AUDIO_OUT_4A 12
#define AUDIO_OUT_4B 13
#define AUDIO_OUT_4C 14
#define AUDIO_OUT_4D 15
#define AUDIO_OUT_5A 16
#define AUDIO_OUT_5B 17
#define AUDIO_OUT_5C 18
#define AUDIO_OUT_5D 19
#define AUDIO_OUT_6A 20
#define AUDIO_OUT_6B 21
#define AUDIO_OUT_6C 22
#define AUDIO_OUT_6D 23
#define AUDIO_OUT_7A 24
#define AUDIO_OUT_7B 25
#define AUDIO_OUT_7C 26
#define AUDIO_OUT_7D 27
#define AUDIO_OUT_8A 28
#define AUDIO_OUT_8B 29
#define AUDIO_OUT_8C 30
#define AUDIO_OUT_8D 31
#define D_INVERTED_MIN 0
#define D_INVERTED_MAX 1
#define D_INVERTED_OFF 0
#define D_INVERTED_ON 1

class data_t {
private:
    int counter;
public:
    // environment
    int master_tune;
    double master_tune_value;
    int system_sample_rate;
    // transport
    double tempo;
    // custom_properties
    int d_inverted;
    // connections
    bool audio_in_1_connected;
    bool audio_in_2_connected;
    bool audio_in_3_connected;
    bool audio_in_4_connected;
    bool audio_in_5_connected;
    bool audio_in_6_connected;
    bool audio_in_7_connected;
    bool audio_in_8_connected;
    bool audio_out_1a_connected;
    bool audio_out_1b_connected;
    bool audio_out_1c_connected;
    bool audio_out_1d_connected;
    bool audio_out_2a_connected;
    bool audio_out_2b_connected;
    bool audio_out_2c_connected;
    bool audio_out_2d_connected;
    bool audio_out_3a_connected;
    bool audio_out_3b_connected;
    bool audio_out_3c_connected;
    bool audio_out_3d_connected;
    bool audio_out_4a_connected;
    bool audio_out_4b_connected;
    bool audio_out_4c_connected;
    bool audio_out_4d_connected;
    bool audio_out_5a_connected;
    bool audio_out_5b_connected;
    bool audio_out_5c_connected;
    bool audio_out_5d_connected;
    bool audio_out_6a_connected;
    bool audio_out_6b_connected;
    bool audio_out_6c_connected;
    bool audio_out_6d_connected;
    bool audio_out_7a_connected;
    bool audio_out_7b_connected;
    bool audio_out_7c_connected;
    bool audio_out_7d_connected;
    bool audio_out_8a_connected;
    bool audio_out_8b_connected;
    bool audio_out_8c_connected;
    bool audio_out_8d_connected;
    // cv in values
    // processed values
    // constructor
    data_t(void) :
        counter(0),
        // environment
        master_tune(0),
        master_tune_value(0.0),
        system_sample_rate(44100),
        // transport
        tempo(128.0),
        // custom_properties
        d_inverted(0),
        // connections
        audio_in_1_connected(false),
        audio_in_2_connected(false),
        audio_in_3_connected(false),
        audio_in_4_connected(false),
        audio_in_5_connected(false),
        audio_in_6_connected(false),
        audio_in_7_connected(false),
        audio_in_8_connected(false),
        audio_out_1a_connected(false),
        audio_out_1b_connected(false),
        audio_out_1c_connected(false),
        audio_out_1d_connected(false),
        audio_out_2a_connected(false),
        audio_out_2b_connected(false),
        audio_out_2c_connected(false),
        audio_out_2d_connected(false),
        audio_out_3a_connected(false),
        audio_out_3b_connected(false),
        audio_out_3c_connected(false),
        audio_out_3d_connected(false),
        audio_out_4a_connected(false),
        audio_out_4b_connected(false),
        audio_out_4c_connected(false),
        audio_out_4d_connected(false),
        audio_out_5a_connected(false),
        audio_out_5b_connected(false),
        audio_out_5c_connected(false),
        audio_out_5d_connected(false),
        audio_out_6a_connected(false),
        audio_out_6b_connected(false),
        audio_out_6c_connected(false),
        audio_out_6d_connected(false),
        audio_out_7a_connected(false),
        audio_out_7b_connected(false),
        audio_out_7c_connected(false),
        audio_out_7d_connected(false),
        audio_out_8a_connected(false),
        audio_out_8b_connected(false),
        audio_out_8c_connected(false),
        audio_out_8d_connected(false)
    {}
    // copy
    void copy(data_t *newData) {
        master_tune = newData->master_tune;
        master_tune_value = newData->master_tune_value;
        system_sample_rate = newData->system_sample_rate;
        tempo = newData->tempo;
        d_inverted = newData->d_inverted;
        audio_in_1_connected = newData->audio_in_1_connected;
        audio_in_2_connected = newData->audio_in_2_connected;
        audio_in_3_connected = newData->audio_in_3_connected;
        audio_in_4_connected = newData->audio_in_4_connected;
        audio_in_5_connected = newData->audio_in_5_connected;
        audio_in_6_connected = newData->audio_in_6_connected;
        audio_in_7_connected = newData->audio_in_7_connected;
        audio_in_8_connected = newData->audio_in_8_connected;
        audio_out_1a_connected = newData->audio_out_1a_connected;
        audio_out_1b_connected = newData->audio_out_1b_connected;
        audio_out_1c_connected = newData->audio_out_1c_connected;
        audio_out_1d_connected = newData->audio_out_1d_connected;
        audio_out_2a_connected = newData->audio_out_2a_connected;
        audio_out_2b_connected = newData->audio_out_2b_connected;
        audio_out_2c_connected = newData->audio_out_2c_connected;
        audio_out_2d_connected = newData->audio_out_2d_connected;
        audio_out_3a_connected = newData->audio_out_3a_connected;
        audio_out_3b_connected = newData->audio_out_3b_connected;
        audio_out_3c_connected = newData->audio_out_3c_connected;
        audio_out_3d_connected = newData->audio_out_3d_connected;
        audio_out_4a_connected = newData->audio_out_4a_connected;
        audio_out_4b_connected = newData->audio_out_4b_connected;
        audio_out_4c_connected = newData->audio_out_4c_connected;
        audio_out_4d_connected = newData->audio_out_4d_connected;
        audio_out_5a_connected = newData->audio_out_5a_connected;
        audio_out_5b_connected = newData->audio_out_5b_connected;
        audio_out_5c_connected = newData->audio_out_5c_connected;
        audio_out_5d_connected = newData->audio_out_5d_connected;
        audio_out_6a_connected = newData->audio_out_6a_connected;
        audio_out_6b_connected = newData->audio_out_6b_connected;
        audio_out_6c_connected = newData->audio_out_6c_connected;
        audio_out_6d_connected = newData->audio_out_6d_connected;
        audio_out_7a_connected = newData->audio_out_7a_connected;
        audio_out_7b_connected = newData->audio_out_7b_connected;
        audio_out_7c_connected = newData->audio_out_7c_connected;
        audio_out_7d_connected = newData->audio_out_7d_connected;
        audio_out_8a_connected = newData->audio_out_8a_connected;
        audio_out_8b_connected = newData->audio_out_8b_connected;
        audio_out_8c_connected = newData->audio_out_8c_connected;
        audio_out_8d_connected = newData->audio_out_8d_connected;
    }
    // tick
    void tick(int divider) {
        if (counter == 0) {
            counter = divider;
            counter--;
        }
        else {
            counter--;
            return;
        }
        // Calculate filtered properties and ranged values
    }
};


