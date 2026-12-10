// Audio Splitter Main
// Copyright 2013 Blamsoft, Inc.
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Jukebox.h"
#include "debug.h"
#include "properties.h"
#include "outputs.h"
#include "dsp.h"

enum tagIndex {
    // custom_properties
    instance,
    d_inverted,
    led_1a,
    led_1b,
    led_1c,
    led_1d,
    led_2a,
    led_2b,
    led_2c,
    led_2d,
    led_3a,
    led_3b,
    led_3c,
    led_3d,
    led_4a,
    led_4b,
    led_4c,
    led_4d,
    led_5a,
    led_5b,
    led_5c,
    led_5d,
    led_6a,
    led_6b,
    led_6c,
    led_6d,
    led_7a,
    led_7b,
    led_7c,
    led_7d,
    led_8a,
    led_8b,
    led_8c,
    led_8d,
    sizeofTags,
};

static void CreateTagTable(int *tags) {
    // Custom Properties
    TJBox_ObjectRef customPropertiesRef = JBox_GetMotherboardObjectRef("/custom_properties");
    // Instance
    TJBox_PropertyRef propertyRef = JBox_MakePropertyRef(customPropertiesRef, "instance");
    TJBox_Tag propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[instance] = (int)propertyTag;
    // D Inverted
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "d_inverted");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[d_inverted] = (int)propertyTag;
    // LED 1-A
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_1a");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_1a] = (int)propertyTag;
    // LED 1-B
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_1b");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_1b] = (int)propertyTag;
    // LED 1-C
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_1c");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_1c] = (int)propertyTag;
    // LED 1-D
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_1d");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_1d] = (int)propertyTag;
    // LED 2-A
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_2a");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_2a] = (int)propertyTag;
    // LED 2-B
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_2b");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_2b] = (int)propertyTag;
    // LED 2-C
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_2c");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_2c] = (int)propertyTag;
    // LED 2-D
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_2d");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_2d] = (int)propertyTag;
    // LED 3-A
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_3a");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_3a] = (int)propertyTag;
    // LED 3-B
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_3b");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_3b] = (int)propertyTag;
    // LED 3-C
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_3c");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_3c] = (int)propertyTag;
    // LED 3-D
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_3d");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_3d] = (int)propertyTag;
    // LED 4-A
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_4a");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_4a] = (int)propertyTag;
    // LED 4-B
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_4b");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_4b] = (int)propertyTag;
    // LED 4-C
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_4c");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_4c] = (int)propertyTag;
    // LED 4-D
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_4d");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_4d] = (int)propertyTag;
    // LED 5-A
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_5a");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_5a] = (int)propertyTag;
    // LED 5-B
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_5b");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_5b] = (int)propertyTag;
    // LED 5-C
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_5c");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_5c] = (int)propertyTag;
    // LED 5-D
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_5d");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_5d] = (int)propertyTag;
    // LED 6-A
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_6a");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_6a] = (int)propertyTag;
    // LED 6-B
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_6b");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_6b] = (int)propertyTag;
    // LED 6-C
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_6c");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_6c] = (int)propertyTag;
    // LED 6-D
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_6d");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_6d] = (int)propertyTag;
    // LED 7-A
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_7a");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_7a] = (int)propertyTag;
    // LED 7-B
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_7b");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_7b] = (int)propertyTag;
    // LED 7-C
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_7c");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_7c] = (int)propertyTag;
    // LED 7-D
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_7d");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_7d] = (int)propertyTag;
    // LED 8-A
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_8a");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_8a] = (int)propertyTag;
    // LED 8-B
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_8b");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_8b] = (int)propertyTag;
    // LED 8-C
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_8c");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_8c] = (int)propertyTag;
    // LED 8-D
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_8d");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_8d] = (int)propertyTag;
}

typedef struct buffers {
    // buffers
    TJBox_AudioSample *audio_in_1_samples;
    TJBox_AudioSample *audio_in_1_samples_prev;
    TJBox_AudioSample *audio_in_2_samples;
    TJBox_AudioSample *audio_in_2_samples_prev;
    TJBox_AudioSample *audio_in_3_samples;
    TJBox_AudioSample *audio_in_3_samples_prev;
    TJBox_AudioSample *audio_in_4_samples;
    TJBox_AudioSample *audio_in_4_samples_prev;
    TJBox_AudioSample *audio_in_5_samples;
    TJBox_AudioSample *audio_in_5_samples_prev;
    TJBox_AudioSample *audio_in_6_samples;
    TJBox_AudioSample *audio_in_6_samples_prev;
    TJBox_AudioSample *audio_in_7_samples;
    TJBox_AudioSample *audio_in_7_samples_prev;
    TJBox_AudioSample *audio_in_8_samples;
    TJBox_AudioSample *audio_in_8_samples_prev;
    TJBox_AudioSample *audio_out_1a_samples;
    TJBox_AudioSample *audio_out_1a_samples_prev;
    TJBox_AudioSample *audio_out_1b_samples;
    TJBox_AudioSample *audio_out_1b_samples_prev;
    TJBox_AudioSample *audio_out_1c_samples;
    TJBox_AudioSample *audio_out_1c_samples_prev;
    TJBox_AudioSample *audio_out_1d_samples;
    TJBox_AudioSample *audio_out_1d_samples_prev;
    TJBox_AudioSample *audio_out_2a_samples;
    TJBox_AudioSample *audio_out_2a_samples_prev;
    TJBox_AudioSample *audio_out_2b_samples;
    TJBox_AudioSample *audio_out_2b_samples_prev;
    TJBox_AudioSample *audio_out_2c_samples;
    TJBox_AudioSample *audio_out_2c_samples_prev;
    TJBox_AudioSample *audio_out_2d_samples;
    TJBox_AudioSample *audio_out_2d_samples_prev;
    TJBox_AudioSample *audio_out_3a_samples;
    TJBox_AudioSample *audio_out_3a_samples_prev;
    TJBox_AudioSample *audio_out_3b_samples;
    TJBox_AudioSample *audio_out_3b_samples_prev;
    TJBox_AudioSample *audio_out_3c_samples;
    TJBox_AudioSample *audio_out_3c_samples_prev;
    TJBox_AudioSample *audio_out_3d_samples;
    TJBox_AudioSample *audio_out_3d_samples_prev;
    TJBox_AudioSample *audio_out_4a_samples;
    TJBox_AudioSample *audio_out_4a_samples_prev;
    TJBox_AudioSample *audio_out_4b_samples;
    TJBox_AudioSample *audio_out_4b_samples_prev;
    TJBox_AudioSample *audio_out_4c_samples;
    TJBox_AudioSample *audio_out_4c_samples_prev;
    TJBox_AudioSample *audio_out_4d_samples;
    TJBox_AudioSample *audio_out_4d_samples_prev;
    TJBox_AudioSample *audio_out_5a_samples;
    TJBox_AudioSample *audio_out_5a_samples_prev;
    TJBox_AudioSample *audio_out_5b_samples;
    TJBox_AudioSample *audio_out_5b_samples_prev;
    TJBox_AudioSample *audio_out_5c_samples;
    TJBox_AudioSample *audio_out_5c_samples_prev;
    TJBox_AudioSample *audio_out_5d_samples;
    TJBox_AudioSample *audio_out_5d_samples_prev;
    TJBox_AudioSample *audio_out_6a_samples;
    TJBox_AudioSample *audio_out_6a_samples_prev;
    TJBox_AudioSample *audio_out_6b_samples;
    TJBox_AudioSample *audio_out_6b_samples_prev;
    TJBox_AudioSample *audio_out_6c_samples;
    TJBox_AudioSample *audio_out_6c_samples_prev;
    TJBox_AudioSample *audio_out_6d_samples;
    TJBox_AudioSample *audio_out_6d_samples_prev;
    TJBox_AudioSample *audio_out_7a_samples;
    TJBox_AudioSample *audio_out_7a_samples_prev;
    TJBox_AudioSample *audio_out_7b_samples;
    TJBox_AudioSample *audio_out_7b_samples_prev;
    TJBox_AudioSample *audio_out_7c_samples;
    TJBox_AudioSample *audio_out_7c_samples_prev;
    TJBox_AudioSample *audio_out_7d_samples;
    TJBox_AudioSample *audio_out_7d_samples_prev;
    TJBox_AudioSample *audio_out_8a_samples;
    TJBox_AudioSample *audio_out_8a_samples_prev;
    TJBox_AudioSample *audio_out_8b_samples;
    TJBox_AudioSample *audio_out_8b_samples_prev;
    TJBox_AudioSample *audio_out_8c_samples;
    TJBox_AudioSample *audio_out_8c_samples_prev;
    TJBox_AudioSample *audio_out_8d_samples;
    TJBox_AudioSample *audio_out_8d_samples_prev;
    TJBox_Value audio_in_1_buffer;
    TJBox_Value audio_in_2_buffer;
    TJBox_Value audio_in_3_buffer;
    TJBox_Value audio_in_4_buffer;
    TJBox_Value audio_in_5_buffer;
    TJBox_Value audio_in_6_buffer;
    TJBox_Value audio_in_7_buffer;
    TJBox_Value audio_in_8_buffer;
    TJBox_Value audio_out_1a_buffer;
    TJBox_Value audio_out_1b_buffer;
    TJBox_Value audio_out_1c_buffer;
    TJBox_Value audio_out_1d_buffer;
    TJBox_Value audio_out_2a_buffer;
    TJBox_Value audio_out_2b_buffer;
    TJBox_Value audio_out_2c_buffer;
    TJBox_Value audio_out_2d_buffer;
    TJBox_Value audio_out_3a_buffer;
    TJBox_Value audio_out_3b_buffer;
    TJBox_Value audio_out_3c_buffer;
    TJBox_Value audio_out_3d_buffer;
    TJBox_Value audio_out_4a_buffer;
    TJBox_Value audio_out_4b_buffer;
    TJBox_Value audio_out_4c_buffer;
    TJBox_Value audio_out_4d_buffer;
    TJBox_Value audio_out_5a_buffer;
    TJBox_Value audio_out_5b_buffer;
    TJBox_Value audio_out_5c_buffer;
    TJBox_Value audio_out_5d_buffer;
    TJBox_Value audio_out_6a_buffer;
    TJBox_Value audio_out_6b_buffer;
    TJBox_Value audio_out_6c_buffer;
    TJBox_Value audio_out_6d_buffer;
    TJBox_Value audio_out_7a_buffer;
    TJBox_Value audio_out_7b_buffer;
    TJBox_Value audio_out_7c_buffer;
    TJBox_Value audio_out_7d_buffer;
    TJBox_Value audio_out_8a_buffer;
    TJBox_Value audio_out_8b_buffer;
    TJBox_Value audio_out_8c_buffer;
    TJBox_Value audio_out_8d_buffer;
    int audio_in_1_sample_count;
    int audio_in_2_sample_count;
    int audio_in_3_sample_count;
    int audio_in_4_sample_count;
    int audio_in_5_sample_count;
    int audio_in_6_sample_count;
    int audio_in_7_sample_count;
    int audio_in_8_sample_count;
    int audio_out_1a_sample_count;
    int audio_out_1b_sample_count;
    int audio_out_1c_sample_count;
    int audio_out_1d_sample_count;
    int audio_out_2a_sample_count;
    int audio_out_2b_sample_count;
    int audio_out_2c_sample_count;
    int audio_out_2d_sample_count;
    int audio_out_3a_sample_count;
    int audio_out_3b_sample_count;
    int audio_out_3c_sample_count;
    int audio_out_3d_sample_count;
    int audio_out_4a_sample_count;
    int audio_out_4b_sample_count;
    int audio_out_4c_sample_count;
    int audio_out_4d_sample_count;
    int audio_out_5a_sample_count;
    int audio_out_5b_sample_count;
    int audio_out_5c_sample_count;
    int audio_out_5d_sample_count;
    int audio_out_6a_sample_count;
    int audio_out_6b_sample_count;
    int audio_out_6c_sample_count;
    int audio_out_6d_sample_count;
    int audio_out_7a_sample_count;
    int audio_out_7b_sample_count;
    int audio_out_7c_sample_count;
    int audio_out_7d_sample_count;
    int audio_out_8a_sample_count;
    int audio_out_8b_sample_count;
    int audio_out_8c_sample_count;
    int audio_out_8d_sample_count;
} buffers_t;

typedef struct instance {
    int tags[sizeofTags];
    data_t *data_cur;
    data_t *data_prev;
    outputs_t *outputs_cur;
    outputs_t *outputs_prev;
    buffers_t *buffers;
    dsp_t *dsp_cur;
    dsp_t *dsp_prev;
    bool crossfade;
    double crossfade_counter;
    double crossfade_increment;
} instance_t;

void *JBox_Export_CreateNativeObject(const char iOperation[], const TJBox_Value iParams[], TJBox_UInt32 iParamCount) {
    if (iParams) {} // unused
    SetupDebug();
    WriteDebug("CreateNativeObject: %s\n", iOperation);
    instance_t *myInstance = NULL;
    if (*iOperation == 'I' && iParamCount == 0) {
        // instance
        myInstance = new instance_t;
        CreateTagTable(myInstance->tags);
        myInstance->data_cur = new data_t();
        myInstance->data_prev = new data_t();
        myInstance->outputs_cur = new outputs_t();
        myInstance->outputs_prev = new outputs_t();
        myInstance->buffers = new buffers_t;
        #if BLAM_MALLOC
        int alignment = JBox_GetMemoryAlignment();
        #endif
        myInstance->buffers->audio_in_1_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_1_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_1_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_1_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_2_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_2_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_2_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_2_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_3_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_3_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_3_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_3_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_4_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_4_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_4_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_4_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_5_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_5_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_5_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_5_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_6_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_6_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_6_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_6_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_7_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_7_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_7_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_7_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_8_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_8_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_8_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_8_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_1a_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_1a_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_1a_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_1a_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_1b_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_1b_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_1b_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_1b_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_1c_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_1c_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_1c_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_1c_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_1d_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_1d_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_1d_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_1d_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_2a_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_2a_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_2a_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_2a_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_2b_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_2b_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_2b_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_2b_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_2c_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_2c_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_2c_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_2c_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_2d_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_2d_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_2d_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_2d_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_3a_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_3a_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_3a_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_3a_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_3b_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_3b_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_3b_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_3b_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_3c_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_3c_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_3c_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_3c_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_3d_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_3d_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_3d_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_3d_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_4a_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_4a_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_4a_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_4a_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_4b_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_4b_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_4b_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_4b_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_4c_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_4c_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_4c_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_4c_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_4d_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_4d_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_4d_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_4d_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_5a_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_5a_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_5a_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_5a_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_5b_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_5b_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_5b_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_5b_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_5c_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_5c_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_5c_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_5c_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_5d_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_5d_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_5d_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_5d_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_6a_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_6a_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_6a_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_6a_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_6b_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_6b_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_6b_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_6b_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_6c_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_6c_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_6c_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_6c_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_6d_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_6d_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_6d_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_6d_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_7a_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_7a_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_7a_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_7a_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_7b_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_7b_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_7b_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_7b_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_7c_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_7c_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_7c_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_7c_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_7d_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_7d_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_7d_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_7d_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_8a_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_8a_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_8a_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_8a_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_8b_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_8b_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_8b_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_8b_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_8c_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_8c_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_8c_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_8c_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_8d_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_8d_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_8d_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_8d_samples_prev, 0, BATCH_SIZE);
        myInstance->dsp_cur = new dsp_t(myInstance->data_cur, myInstance->outputs_cur);
        myInstance->dsp_prev = new dsp_t(myInstance->data_prev, myInstance->outputs_prev);
        myInstance->crossfade = false;
        WriteDebug("Created instance! myInstance @ %x\n", myInstance);
    }
    else {
        WriteDebug("CreateNativeObject: iOperation = %s, iParamCount = %d\n", iOperation, iParamCount);
    }
    return myInstance;
}

const char *const bool_names[] = {
    "False",
    "True",
};

const char* const d_inverted_names[] = {
    "Off",
    "On",
};

void JBox_Export_RenderRealtime(void *iInstanceData, const TJBox_PropertyDiff iPropertyDiffs[], TJBox_UInt32 iDiffCount) {
    // receive the instance struct
    instance_t *myInstance = (instance_t*)iInstanceData;
    if (!myInstance) {
        WriteDebug("myInstance @ NULL\n");
        return;
    }
    data_t *curData = myInstance->data_cur;
    data_t *prevData = myInstance->data_prev;
    outputs_t *curOutputs = myInstance->outputs_cur;
    outputs_t *prevOutputs = myInstance->outputs_prev;
    buffers_t *myBuffers = myInstance->buffers;
    dsp_t *curDSP = myInstance->dsp_cur;
    dsp_t *prevDSP = myInstance->dsp_prev;
    // process incoming property changes
    if (iDiffCount > 0) {
        for (int i = 0; i < (int)iDiffCount; i++) {
            // update note states
            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/note_states")) {
                continue;
            }
            // update curData
            if (myInstance->tags[instance] == (int)iPropertyDiffs[i].fPropertyTag) {
                WriteDebug("Instance! myInstance @ %x\n", myInstance);
            }
            else if (kJBox_EnvironmentMasterTune == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value master_tune = iPropertyDiffs[i].fCurrentValue;
                curData->master_tune = (int)JBox_GetNumber(master_tune);
                curData->master_tune_value = 440*(double)pow(2, curData->master_tune/1200.0);
                WriteDebug("Master Tune Value: %f\n", curData->master_tune_value);
            }
            else if (kJBox_EnvironmentSystemSampleRate == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value system_sample_rate = iPropertyDiffs[i].fCurrentValue;
                curData->system_sample_rate = (int)JBox_GetNumber(system_sample_rate);
                WriteDebug("System Sample Rate: %d\n", curData->system_sample_rate);
            }
            else if (kJBox_EnvironmentInstanceID == (int)iPropertyDiffs[i].fPropertyTag) {
                WriteDebug("Instance ID!\n");
            }
            else if (kJBox_TransportPlayPos == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                double play_pos = (double)JBox_GetNumber(value);
                curDSP->transport(play_pos);
            }
            else if (kJBox_TransportTempo == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value tempo = iPropertyDiffs[i].fCurrentValue;
                curData->tempo = (double)JBox_GetNumber(tempo);
                WriteDebug("Tempo: %f\n", curData->tempo);
            }
            else if (kJBox_TransportRequestResetAudio == (int)iPropertyDiffs[i].fPropertyTag) {
                curDSP->reset();
            }
            else if (myInstance->tags[d_inverted] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)20;
                }
                TJBox_Value d_inverted = iPropertyDiffs[i].fCurrentValue;
                curData->d_inverted = JBox_GetBoolean(d_inverted) != 0;
                WriteDebug("D Inverted: %s\n", bool_names[curData->d_inverted]);
            }
            else if (myInstance->tags[led_1a] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_1b] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_1c] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_1d] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_2a] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_2b] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_2c] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_2d] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_3a] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_3b] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_3c] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_3d] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_4a] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_4b] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_4c] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_4d] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_5a] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_5b] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_5c] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_5d] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_6a] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_6b] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_6c] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_6d] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_7a] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_7b] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_7c] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_7d] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_8a] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_8b] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_8c] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_8d] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (kJBox_AudioInputBuffer == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input 1 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_1_buffer = value;
                    myBuffers->audio_in_1_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input 2 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_2_buffer = value;
                    myBuffers->audio_in_2_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input 3 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_3_buffer = value;
                    myBuffers->audio_in_3_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input 4 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_4_buffer = value;
                    myBuffers->audio_in_4_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input 5 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_5_buffer = value;
                    myBuffers->audio_in_5_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input 6 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_6_buffer = value;
                    myBuffers->audio_in_6_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input 7 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_7_buffer = value;
                    myBuffers->audio_in_7_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input 8 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_8_buffer = value;
                    myBuffers->audio_in_8_sample_count = (int)info.fSampleCount;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioInputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_1_connected = JBox_GetBoolean(audio_in_1_connected) != 0;
                    WriteDebug("Audio Input 1 Connected: %s\n", bool_names[curData->audio_in_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_2_connected = JBox_GetBoolean(audio_in_2_connected) != 0;
                    WriteDebug("Audio Input 2 Connected: %s\n", bool_names[curData->audio_in_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_3_connected = JBox_GetBoolean(audio_in_3_connected) != 0;
                    WriteDebug("Audio Input 3 Connected: %s\n", bool_names[curData->audio_in_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_4_connected = JBox_GetBoolean(audio_in_4_connected) != 0;
                    WriteDebug("Audio Input 4 Connected: %s\n", bool_names[curData->audio_in_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_5_connected = JBox_GetBoolean(audio_in_5_connected) != 0;
                    WriteDebug("Audio Input 5 Connected: %s\n", bool_names[curData->audio_in_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_6_connected = JBox_GetBoolean(audio_in_6_connected) != 0;
                    WriteDebug("Audio Input 6 Connected: %s\n", bool_names[curData->audio_in_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_7_connected = JBox_GetBoolean(audio_in_7_connected) != 0;
                    WriteDebug("Audio Input 7 Connected: %s\n", bool_names[curData->audio_in_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_8_connected = JBox_GetBoolean(audio_in_8_connected) != 0;
                    WriteDebug("Audio Input 8 Connected: %s\n", bool_names[curData->audio_in_8_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputBuffer == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1a");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 1-A Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_1a_buffer = value;
                    myBuffers->audio_out_1a_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1b");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 1-B Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_1b_buffer = value;
                    myBuffers->audio_out_1b_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1c");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 1-C Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_1c_buffer = value;
                    myBuffers->audio_out_1c_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1d");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 1-D Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_1d_buffer = value;
                    myBuffers->audio_out_1d_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2a");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 2-A Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_2a_buffer = value;
                    myBuffers->audio_out_2a_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2b");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 2-B Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_2b_buffer = value;
                    myBuffers->audio_out_2b_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2c");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 2-C Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_2c_buffer = value;
                    myBuffers->audio_out_2c_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2d");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 2-D Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_2d_buffer = value;
                    myBuffers->audio_out_2d_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3a");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 3-A Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_3a_buffer = value;
                    myBuffers->audio_out_3a_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3b");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 3-B Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_3b_buffer = value;
                    myBuffers->audio_out_3b_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3c");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 3-C Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_3c_buffer = value;
                    myBuffers->audio_out_3c_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3d");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 3-D Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_3d_buffer = value;
                    myBuffers->audio_out_3d_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4a");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 4-A Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_4a_buffer = value;
                    myBuffers->audio_out_4a_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4b");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 4-B Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_4b_buffer = value;
                    myBuffers->audio_out_4b_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4c");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 4-C Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_4c_buffer = value;
                    myBuffers->audio_out_4c_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4d");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 4-D Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_4d_buffer = value;
                    myBuffers->audio_out_4d_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5a");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 5-A Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_5a_buffer = value;
                    myBuffers->audio_out_5a_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5b");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 5-B Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_5b_buffer = value;
                    myBuffers->audio_out_5b_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5c");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 5-C Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_5c_buffer = value;
                    myBuffers->audio_out_5c_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5d");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 5-D Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_5d_buffer = value;
                    myBuffers->audio_out_5d_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6a");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 6-A Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_6a_buffer = value;
                    myBuffers->audio_out_6a_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6b");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 6-B Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_6b_buffer = value;
                    myBuffers->audio_out_6b_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6c");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 6-C Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_6c_buffer = value;
                    myBuffers->audio_out_6c_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6d");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 6-D Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_6d_buffer = value;
                    myBuffers->audio_out_6d_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7a");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 7-A Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_7a_buffer = value;
                    myBuffers->audio_out_7a_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7b");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 7-B Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_7b_buffer = value;
                    myBuffers->audio_out_7b_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7c");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 7-C Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_7c_buffer = value;
                    myBuffers->audio_out_7c_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7d");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 7-D Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_7d_buffer = value;
                    myBuffers->audio_out_7d_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8a");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 8-A Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_8a_buffer = value;
                    myBuffers->audio_out_8a_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8b");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 8-B Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_8b_buffer = value;
                    myBuffers->audio_out_8b_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8c");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 8-C Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_8c_buffer = value;
                    myBuffers->audio_out_8c_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8d");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 8-D Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_8d_buffer = value;
                    myBuffers->audio_out_8d_sample_count = (int)info.fSampleCount;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1a");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_1a_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_1a_connected = JBox_GetBoolean(audio_out_1a_connected) != 0;
                    WriteDebug("Audio Output 1-A Connected: %s\n", bool_names[curData->audio_out_1a_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1b");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_1b_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_1b_connected = JBox_GetBoolean(audio_out_1b_connected) != 0;
                    WriteDebug("Audio Output 1-B Connected: %s\n", bool_names[curData->audio_out_1b_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1c");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_1c_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_1c_connected = JBox_GetBoolean(audio_out_1c_connected) != 0;
                    WriteDebug("Audio Output 1-C Connected: %s\n", bool_names[curData->audio_out_1c_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1d");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_1d_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_1d_connected = JBox_GetBoolean(audio_out_1d_connected) != 0;
                    WriteDebug("Audio Output 1-D Connected: %s\n", bool_names[curData->audio_out_1d_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2a");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_2a_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_2a_connected = JBox_GetBoolean(audio_out_2a_connected) != 0;
                    WriteDebug("Audio Output 2-A Connected: %s\n", bool_names[curData->audio_out_2a_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2b");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_2b_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_2b_connected = JBox_GetBoolean(audio_out_2b_connected) != 0;
                    WriteDebug("Audio Output 2-B Connected: %s\n", bool_names[curData->audio_out_2b_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2c");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_2c_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_2c_connected = JBox_GetBoolean(audio_out_2c_connected) != 0;
                    WriteDebug("Audio Output 2-C Connected: %s\n", bool_names[curData->audio_out_2c_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2d");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_2d_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_2d_connected = JBox_GetBoolean(audio_out_2d_connected) != 0;
                    WriteDebug("Audio Output 2-D Connected: %s\n", bool_names[curData->audio_out_2d_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3a");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_3a_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_3a_connected = JBox_GetBoolean(audio_out_3a_connected) != 0;
                    WriteDebug("Audio Output 3-A Connected: %s\n", bool_names[curData->audio_out_3a_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3b");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_3b_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_3b_connected = JBox_GetBoolean(audio_out_3b_connected) != 0;
                    WriteDebug("Audio Output 3-B Connected: %s\n", bool_names[curData->audio_out_3b_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3c");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_3c_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_3c_connected = JBox_GetBoolean(audio_out_3c_connected) != 0;
                    WriteDebug("Audio Output 3-C Connected: %s\n", bool_names[curData->audio_out_3c_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3d");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_3d_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_3d_connected = JBox_GetBoolean(audio_out_3d_connected) != 0;
                    WriteDebug("Audio Output 3-D Connected: %s\n", bool_names[curData->audio_out_3d_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4a");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_4a_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_4a_connected = JBox_GetBoolean(audio_out_4a_connected) != 0;
                    WriteDebug("Audio Output 4-A Connected: %s\n", bool_names[curData->audio_out_4a_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4b");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_4b_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_4b_connected = JBox_GetBoolean(audio_out_4b_connected) != 0;
                    WriteDebug("Audio Output 4-B Connected: %s\n", bool_names[curData->audio_out_4b_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4c");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_4c_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_4c_connected = JBox_GetBoolean(audio_out_4c_connected) != 0;
                    WriteDebug("Audio Output 4-C Connected: %s\n", bool_names[curData->audio_out_4c_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4d");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_4d_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_4d_connected = JBox_GetBoolean(audio_out_4d_connected) != 0;
                    WriteDebug("Audio Output 4-D Connected: %s\n", bool_names[curData->audio_out_4d_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5a");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_5a_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_5a_connected = JBox_GetBoolean(audio_out_5a_connected) != 0;
                    WriteDebug("Audio Output 5-A Connected: %s\n", bool_names[curData->audio_out_5a_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5b");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_5b_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_5b_connected = JBox_GetBoolean(audio_out_5b_connected) != 0;
                    WriteDebug("Audio Output 5-B Connected: %s\n", bool_names[curData->audio_out_5b_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5c");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_5c_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_5c_connected = JBox_GetBoolean(audio_out_5c_connected) != 0;
                    WriteDebug("Audio Output 5-C Connected: %s\n", bool_names[curData->audio_out_5c_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5d");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_5d_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_5d_connected = JBox_GetBoolean(audio_out_5d_connected) != 0;
                    WriteDebug("Audio Output 5-D Connected: %s\n", bool_names[curData->audio_out_5d_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6a");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_6a_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_6a_connected = JBox_GetBoolean(audio_out_6a_connected) != 0;
                    WriteDebug("Audio Output 6-A Connected: %s\n", bool_names[curData->audio_out_6a_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6b");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_6b_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_6b_connected = JBox_GetBoolean(audio_out_6b_connected) != 0;
                    WriteDebug("Audio Output 6-B Connected: %s\n", bool_names[curData->audio_out_6b_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6c");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_6c_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_6c_connected = JBox_GetBoolean(audio_out_6c_connected) != 0;
                    WriteDebug("Audio Output 6-C Connected: %s\n", bool_names[curData->audio_out_6c_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6d");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_6d_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_6d_connected = JBox_GetBoolean(audio_out_6d_connected) != 0;
                    WriteDebug("Audio Output 6-D Connected: %s\n", bool_names[curData->audio_out_6d_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7a");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_7a_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_7a_connected = JBox_GetBoolean(audio_out_7a_connected) != 0;
                    WriteDebug("Audio Output 7-A Connected: %s\n", bool_names[curData->audio_out_7a_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7b");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_7b_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_7b_connected = JBox_GetBoolean(audio_out_7b_connected) != 0;
                    WriteDebug("Audio Output 7-B Connected: %s\n", bool_names[curData->audio_out_7b_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7c");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_7c_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_7c_connected = JBox_GetBoolean(audio_out_7c_connected) != 0;
                    WriteDebug("Audio Output 7-C Connected: %s\n", bool_names[curData->audio_out_7c_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7d");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_7d_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_7d_connected = JBox_GetBoolean(audio_out_7d_connected) != 0;
                    WriteDebug("Audio Output 7-D Connected: %s\n", bool_names[curData->audio_out_7d_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8a");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_8a_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_8a_connected = JBox_GetBoolean(audio_out_8a_connected) != 0;
                    WriteDebug("Audio Output 8-A Connected: %s\n", bool_names[curData->audio_out_8a_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8b");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_8b_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_8b_connected = JBox_GetBoolean(audio_out_8b_connected) != 0;
                    WriteDebug("Audio Output 8-B Connected: %s\n", bool_names[curData->audio_out_8b_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8c");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_8c_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_8c_connected = JBox_GetBoolean(audio_out_8c_connected) != 0;
                    WriteDebug("Audio Output 8-C Connected: %s\n", bool_names[curData->audio_out_8c_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8d");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_8d_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_8d_connected = JBox_GetBoolean(audio_out_8d_connected) != 0;
                    WriteDebug("Audio Output 8-D Connected: %s\n", bool_names[curData->audio_out_8d_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1a");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 1-A DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1b");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 1-B DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1c");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 1-C DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1d");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 1-D DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2a");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 2-A DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2b");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 2-B DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2c");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 2-C DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2d");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 2-D DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3a");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 3-A DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3b");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 3-B DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3c");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 3-C DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3d");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 3-D DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4a");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 4-A DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4b");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 4-B DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4c");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 4-C DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4d");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 4-D DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5a");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 5-A DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5b");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 5-B DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5c");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 5-C DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5d");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 5-D DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6a");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 6-A DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6b");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 6-B DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6c");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 6-C DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6d");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 6-D DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7a");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 7-A DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7b");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 7-B DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7c");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 7-C DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7d");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 7-D DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8a");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 8-A DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8b");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 8-B DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8c");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 8-C DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8d");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 8-D DSP Latency!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else {
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
        }
    }
    // Apply CV In
    // Unfiltered Values
    // Get Buffer Data
    if (curData->audio_in_1_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_1_buffer, 0, myBuffers->audio_in_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_1_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_1_buffer, 0, myBuffers->audio_in_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_1_samples_prev);
        }
    }
    if (curData->audio_in_2_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_2_buffer, 0, myBuffers->audio_in_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_2_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_2_buffer, 0, myBuffers->audio_in_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_2_samples_prev);
        }
    }
    if (curData->audio_in_3_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_3_buffer, 0, myBuffers->audio_in_3_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_3_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_3_buffer, 0, myBuffers->audio_in_3_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_3_samples_prev);
        }
    }
    if (curData->audio_in_4_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_4_buffer, 0, myBuffers->audio_in_4_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_4_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_4_buffer, 0, myBuffers->audio_in_4_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_4_samples_prev);
        }
    }
    if (curData->audio_in_5_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_5_buffer, 0, myBuffers->audio_in_5_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_5_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_5_buffer, 0, myBuffers->audio_in_5_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_5_samples_prev);
        }
    }
    if (curData->audio_in_6_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_6_buffer, 0, myBuffers->audio_in_6_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_6_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_6_buffer, 0, myBuffers->audio_in_6_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_6_samples_prev);
        }
    }
    if (curData->audio_in_7_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_7_buffer, 0, myBuffers->audio_in_7_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_7_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_7_buffer, 0, myBuffers->audio_in_7_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_7_samples_prev);
        }
    }
    if (curData->audio_in_8_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_8_buffer, 0, myBuffers->audio_in_8_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_8_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_8_buffer, 0, myBuffers->audio_in_8_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_8_samples_prev);
        }
    }
    // DSP Processing
    TJBox_AudioSample *in_samples[] = {
        myBuffers->audio_in_1_samples,
        myBuffers->audio_in_2_samples,
        myBuffers->audio_in_3_samples,
        myBuffers->audio_in_4_samples,
        myBuffers->audio_in_5_samples,
        myBuffers->audio_in_6_samples,
        myBuffers->audio_in_7_samples,
        myBuffers->audio_in_8_samples,
    };
    TJBox_AudioSample *out_samples[] = {
        myBuffers->audio_out_1a_samples,
        myBuffers->audio_out_1b_samples,
        myBuffers->audio_out_1c_samples,
        myBuffers->audio_out_1d_samples,
        myBuffers->audio_out_2a_samples,
        myBuffers->audio_out_2b_samples,
        myBuffers->audio_out_2c_samples,
        myBuffers->audio_out_2d_samples,
        myBuffers->audio_out_3a_samples,
        myBuffers->audio_out_3b_samples,
        myBuffers->audio_out_3c_samples,
        myBuffers->audio_out_3d_samples,
        myBuffers->audio_out_4a_samples,
        myBuffers->audio_out_4b_samples,
        myBuffers->audio_out_4c_samples,
        myBuffers->audio_out_4d_samples,
        myBuffers->audio_out_5a_samples,
        myBuffers->audio_out_5b_samples,
        myBuffers->audio_out_5c_samples,
        myBuffers->audio_out_5d_samples,
        myBuffers->audio_out_6a_samples,
        myBuffers->audio_out_6b_samples,
        myBuffers->audio_out_6c_samples,
        myBuffers->audio_out_6d_samples,
        myBuffers->audio_out_7a_samples,
        myBuffers->audio_out_7b_samples,
        myBuffers->audio_out_7c_samples,
        myBuffers->audio_out_7d_samples,
        myBuffers->audio_out_8a_samples,
        myBuffers->audio_out_8b_samples,
        myBuffers->audio_out_8c_samples,
        myBuffers->audio_out_8d_samples,
    };
    curDSP->process(in_samples, out_samples, BATCH_SIZE);
    if (myInstance->crossfade) {
        // cross fade
        TJBox_AudioSample *in_samples_prev[] = {
            myBuffers->audio_in_1_samples_prev,
            myBuffers->audio_in_2_samples_prev,
            myBuffers->audio_in_3_samples_prev,
            myBuffers->audio_in_4_samples_prev,
            myBuffers->audio_in_5_samples_prev,
            myBuffers->audio_in_6_samples_prev,
            myBuffers->audio_in_7_samples_prev,
            myBuffers->audio_in_8_samples_prev,
        };
        TJBox_AudioSample *out_samples_prev[] = {
            myBuffers->audio_out_1a_samples_prev,
            myBuffers->audio_out_1b_samples_prev,
            myBuffers->audio_out_1c_samples_prev,
            myBuffers->audio_out_1d_samples_prev,
            myBuffers->audio_out_2a_samples_prev,
            myBuffers->audio_out_2b_samples_prev,
            myBuffers->audio_out_2c_samples_prev,
            myBuffers->audio_out_2d_samples_prev,
            myBuffers->audio_out_3a_samples_prev,
            myBuffers->audio_out_3b_samples_prev,
            myBuffers->audio_out_3c_samples_prev,
            myBuffers->audio_out_3d_samples_prev,
            myBuffers->audio_out_4a_samples_prev,
            myBuffers->audio_out_4b_samples_prev,
            myBuffers->audio_out_4c_samples_prev,
            myBuffers->audio_out_4d_samples_prev,
            myBuffers->audio_out_5a_samples_prev,
            myBuffers->audio_out_5b_samples_prev,
            myBuffers->audio_out_5c_samples_prev,
            myBuffers->audio_out_5d_samples_prev,
            myBuffers->audio_out_6a_samples_prev,
            myBuffers->audio_out_6b_samples_prev,
            myBuffers->audio_out_6c_samples_prev,
            myBuffers->audio_out_6d_samples_prev,
            myBuffers->audio_out_7a_samples_prev,
            myBuffers->audio_out_7b_samples_prev,
            myBuffers->audio_out_7c_samples_prev,
            myBuffers->audio_out_7d_samples_prev,
            myBuffers->audio_out_8a_samples_prev,
            myBuffers->audio_out_8b_samples_prev,
            myBuffers->audio_out_8c_samples_prev,
            myBuffers->audio_out_8d_samples_prev,
        };
        prevDSP->process(in_samples_prev, out_samples_prev, BATCH_SIZE);
        for (int i = 0; i < BATCH_SIZE; i++) {
            double cross_fader = (double)myInstance->crossfade_counter/curData->system_sample_rate;
            myBuffers->audio_out_1a_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_1a_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_1a_samples_prev[i]);
            myBuffers->audio_out_1b_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_1b_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_1b_samples_prev[i]);
            myBuffers->audio_out_1c_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_1c_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_1c_samples_prev[i]);
            myBuffers->audio_out_1d_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_1d_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_1d_samples_prev[i]);
            myBuffers->audio_out_2a_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_2a_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_2a_samples_prev[i]);
            myBuffers->audio_out_2b_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_2b_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_2b_samples_prev[i]);
            myBuffers->audio_out_2c_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_2c_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_2c_samples_prev[i]);
            myBuffers->audio_out_2d_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_2d_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_2d_samples_prev[i]);
            myBuffers->audio_out_3a_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_3a_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_3a_samples_prev[i]);
            myBuffers->audio_out_3b_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_3b_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_3b_samples_prev[i]);
            myBuffers->audio_out_3c_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_3c_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_3c_samples_prev[i]);
            myBuffers->audio_out_3d_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_3d_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_3d_samples_prev[i]);
            myBuffers->audio_out_4a_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_4a_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_4a_samples_prev[i]);
            myBuffers->audio_out_4b_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_4b_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_4b_samples_prev[i]);
            myBuffers->audio_out_4c_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_4c_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_4c_samples_prev[i]);
            myBuffers->audio_out_4d_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_4d_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_4d_samples_prev[i]);
            myBuffers->audio_out_5a_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_5a_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_5a_samples_prev[i]);
            myBuffers->audio_out_5b_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_5b_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_5b_samples_prev[i]);
            myBuffers->audio_out_5c_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_5c_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_5c_samples_prev[i]);
            myBuffers->audio_out_5d_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_5d_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_5d_samples_prev[i]);
            myBuffers->audio_out_6a_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_6a_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_6a_samples_prev[i]);
            myBuffers->audio_out_6b_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_6b_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_6b_samples_prev[i]);
            myBuffers->audio_out_6c_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_6c_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_6c_samples_prev[i]);
            myBuffers->audio_out_6d_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_6d_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_6d_samples_prev[i]);
            myBuffers->audio_out_7a_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_7a_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_7a_samples_prev[i]);
            myBuffers->audio_out_7b_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_7b_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_7b_samples_prev[i]);
            myBuffers->audio_out_7c_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_7c_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_7c_samples_prev[i]);
            myBuffers->audio_out_7d_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_7d_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_7d_samples_prev[i]);
            myBuffers->audio_out_8a_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_8a_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_8a_samples_prev[i]);
            myBuffers->audio_out_8b_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_8b_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_8b_samples_prev[i]);
            myBuffers->audio_out_8c_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_8c_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_8c_samples_prev[i]);
            myBuffers->audio_out_8d_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_8d_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_8d_samples_prev[i]);
            if (myInstance->crossfade_counter < curData->system_sample_rate) {
                myInstance->crossfade_counter += myInstance->crossfade_increment;
            }
        }
        if (myInstance->crossfade_counter >= curData->system_sample_rate) {
            myInstance->crossfade = false;
        }
    }
    // Silence Detection
    bool audio_out_1a_silent = true;
    for (int i = 0; i < myBuffers->audio_out_1a_sample_count; i++) {
        if (myBuffers->audio_out_1a_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_1a_samples[i] > kJBox_SilentThreshold) {
            audio_out_1a_silent = false;
            break;
        }
    }
    if (!audio_out_1a_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_1a_buffer, 0, myBuffers->audio_out_1a_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_1a_samples);
    }
    bool audio_out_1b_silent = true;
    for (int i = 0; i < myBuffers->audio_out_1b_sample_count; i++) {
        if (myBuffers->audio_out_1b_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_1b_samples[i] > kJBox_SilentThreshold) {
            audio_out_1b_silent = false;
            break;
        }
    }
    if (!audio_out_1b_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_1b_buffer, 0, myBuffers->audio_out_1b_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_1b_samples);
    }
    bool audio_out_1c_silent = true;
    for (int i = 0; i < myBuffers->audio_out_1c_sample_count; i++) {
        if (myBuffers->audio_out_1c_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_1c_samples[i] > kJBox_SilentThreshold) {
            audio_out_1c_silent = false;
            break;
        }
    }
    if (!audio_out_1c_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_1c_buffer, 0, myBuffers->audio_out_1c_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_1c_samples);
    }
    bool audio_out_1d_silent = true;
    for (int i = 0; i < myBuffers->audio_out_1d_sample_count; i++) {
        if (myBuffers->audio_out_1d_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_1d_samples[i] > kJBox_SilentThreshold) {
            audio_out_1d_silent = false;
            break;
        }
    }
    if (!audio_out_1d_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_1d_buffer, 0, myBuffers->audio_out_1d_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_1d_samples);
    }
    bool audio_out_2a_silent = true;
    for (int i = 0; i < myBuffers->audio_out_2a_sample_count; i++) {
        if (myBuffers->audio_out_2a_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_2a_samples[i] > kJBox_SilentThreshold) {
            audio_out_2a_silent = false;
            break;
        }
    }
    if (!audio_out_2a_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_2a_buffer, 0, myBuffers->audio_out_2a_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_2a_samples);
    }
    bool audio_out_2b_silent = true;
    for (int i = 0; i < myBuffers->audio_out_2b_sample_count; i++) {
        if (myBuffers->audio_out_2b_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_2b_samples[i] > kJBox_SilentThreshold) {
            audio_out_2b_silent = false;
            break;
        }
    }
    if (!audio_out_2b_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_2b_buffer, 0, myBuffers->audio_out_2b_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_2b_samples);
    }
    bool audio_out_2c_silent = true;
    for (int i = 0; i < myBuffers->audio_out_2c_sample_count; i++) {
        if (myBuffers->audio_out_2c_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_2c_samples[i] > kJBox_SilentThreshold) {
            audio_out_2c_silent = false;
            break;
        }
    }
    if (!audio_out_2c_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_2c_buffer, 0, myBuffers->audio_out_2c_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_2c_samples);
    }
    bool audio_out_2d_silent = true;
    for (int i = 0; i < myBuffers->audio_out_2d_sample_count; i++) {
        if (myBuffers->audio_out_2d_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_2d_samples[i] > kJBox_SilentThreshold) {
            audio_out_2d_silent = false;
            break;
        }
    }
    if (!audio_out_2d_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_2d_buffer, 0, myBuffers->audio_out_2d_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_2d_samples);
    }
    bool audio_out_3a_silent = true;
    for (int i = 0; i < myBuffers->audio_out_3a_sample_count; i++) {
        if (myBuffers->audio_out_3a_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_3a_samples[i] > kJBox_SilentThreshold) {
            audio_out_3a_silent = false;
            break;
        }
    }
    if (!audio_out_3a_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_3a_buffer, 0, myBuffers->audio_out_3a_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_3a_samples);
    }
    bool audio_out_3b_silent = true;
    for (int i = 0; i < myBuffers->audio_out_3b_sample_count; i++) {
        if (myBuffers->audio_out_3b_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_3b_samples[i] > kJBox_SilentThreshold) {
            audio_out_3b_silent = false;
            break;
        }
    }
    if (!audio_out_3b_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_3b_buffer, 0, myBuffers->audio_out_3b_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_3b_samples);
    }
    bool audio_out_3c_silent = true;
    for (int i = 0; i < myBuffers->audio_out_3c_sample_count; i++) {
        if (myBuffers->audio_out_3c_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_3c_samples[i] > kJBox_SilentThreshold) {
            audio_out_3c_silent = false;
            break;
        }
    }
    if (!audio_out_3c_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_3c_buffer, 0, myBuffers->audio_out_3c_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_3c_samples);
    }
    bool audio_out_3d_silent = true;
    for (int i = 0; i < myBuffers->audio_out_3d_sample_count; i++) {
        if (myBuffers->audio_out_3d_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_3d_samples[i] > kJBox_SilentThreshold) {
            audio_out_3d_silent = false;
            break;
        }
    }
    if (!audio_out_3d_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_3d_buffer, 0, myBuffers->audio_out_3d_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_3d_samples);
    }
    bool audio_out_4a_silent = true;
    for (int i = 0; i < myBuffers->audio_out_4a_sample_count; i++) {
        if (myBuffers->audio_out_4a_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_4a_samples[i] > kJBox_SilentThreshold) {
            audio_out_4a_silent = false;
            break;
        }
    }
    if (!audio_out_4a_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_4a_buffer, 0, myBuffers->audio_out_4a_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_4a_samples);
    }
    bool audio_out_4b_silent = true;
    for (int i = 0; i < myBuffers->audio_out_4b_sample_count; i++) {
        if (myBuffers->audio_out_4b_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_4b_samples[i] > kJBox_SilentThreshold) {
            audio_out_4b_silent = false;
            break;
        }
    }
    if (!audio_out_4b_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_4b_buffer, 0, myBuffers->audio_out_4b_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_4b_samples);
    }
    bool audio_out_4c_silent = true;
    for (int i = 0; i < myBuffers->audio_out_4c_sample_count; i++) {
        if (myBuffers->audio_out_4c_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_4c_samples[i] > kJBox_SilentThreshold) {
            audio_out_4c_silent = false;
            break;
        }
    }
    if (!audio_out_4c_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_4c_buffer, 0, myBuffers->audio_out_4c_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_4c_samples);
    }
    bool audio_out_4d_silent = true;
    for (int i = 0; i < myBuffers->audio_out_4d_sample_count; i++) {
        if (myBuffers->audio_out_4d_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_4d_samples[i] > kJBox_SilentThreshold) {
            audio_out_4d_silent = false;
            break;
        }
    }
    if (!audio_out_4d_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_4d_buffer, 0, myBuffers->audio_out_4d_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_4d_samples);
    }
    bool audio_out_5a_silent = true;
    for (int i = 0; i < myBuffers->audio_out_5a_sample_count; i++) {
        if (myBuffers->audio_out_5a_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_5a_samples[i] > kJBox_SilentThreshold) {
            audio_out_5a_silent = false;
            break;
        }
    }
    if (!audio_out_5a_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_5a_buffer, 0, myBuffers->audio_out_5a_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_5a_samples);
    }
    bool audio_out_5b_silent = true;
    for (int i = 0; i < myBuffers->audio_out_5b_sample_count; i++) {
        if (myBuffers->audio_out_5b_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_5b_samples[i] > kJBox_SilentThreshold) {
            audio_out_5b_silent = false;
            break;
        }
    }
    if (!audio_out_5b_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_5b_buffer, 0, myBuffers->audio_out_5b_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_5b_samples);
    }
    bool audio_out_5c_silent = true;
    for (int i = 0; i < myBuffers->audio_out_5c_sample_count; i++) {
        if (myBuffers->audio_out_5c_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_5c_samples[i] > kJBox_SilentThreshold) {
            audio_out_5c_silent = false;
            break;
        }
    }
    if (!audio_out_5c_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_5c_buffer, 0, myBuffers->audio_out_5c_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_5c_samples);
    }
    bool audio_out_5d_silent = true;
    for (int i = 0; i < myBuffers->audio_out_5d_sample_count; i++) {
        if (myBuffers->audio_out_5d_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_5d_samples[i] > kJBox_SilentThreshold) {
            audio_out_5d_silent = false;
            break;
        }
    }
    if (!audio_out_5d_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_5d_buffer, 0, myBuffers->audio_out_5d_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_5d_samples);
    }
    bool audio_out_6a_silent = true;
    for (int i = 0; i < myBuffers->audio_out_6a_sample_count; i++) {
        if (myBuffers->audio_out_6a_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_6a_samples[i] > kJBox_SilentThreshold) {
            audio_out_6a_silent = false;
            break;
        }
    }
    if (!audio_out_6a_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_6a_buffer, 0, myBuffers->audio_out_6a_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_6a_samples);
    }
    bool audio_out_6b_silent = true;
    for (int i = 0; i < myBuffers->audio_out_6b_sample_count; i++) {
        if (myBuffers->audio_out_6b_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_6b_samples[i] > kJBox_SilentThreshold) {
            audio_out_6b_silent = false;
            break;
        }
    }
    if (!audio_out_6b_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_6b_buffer, 0, myBuffers->audio_out_6b_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_6b_samples);
    }
    bool audio_out_6c_silent = true;
    for (int i = 0; i < myBuffers->audio_out_6c_sample_count; i++) {
        if (myBuffers->audio_out_6c_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_6c_samples[i] > kJBox_SilentThreshold) {
            audio_out_6c_silent = false;
            break;
        }
    }
    if (!audio_out_6c_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_6c_buffer, 0, myBuffers->audio_out_6c_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_6c_samples);
    }
    bool audio_out_6d_silent = true;
    for (int i = 0; i < myBuffers->audio_out_6d_sample_count; i++) {
        if (myBuffers->audio_out_6d_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_6d_samples[i] > kJBox_SilentThreshold) {
            audio_out_6d_silent = false;
            break;
        }
    }
    if (!audio_out_6d_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_6d_buffer, 0, myBuffers->audio_out_6d_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_6d_samples);
    }
    bool audio_out_7a_silent = true;
    for (int i = 0; i < myBuffers->audio_out_7a_sample_count; i++) {
        if (myBuffers->audio_out_7a_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_7a_samples[i] > kJBox_SilentThreshold) {
            audio_out_7a_silent = false;
            break;
        }
    }
    if (!audio_out_7a_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_7a_buffer, 0, myBuffers->audio_out_7a_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_7a_samples);
    }
    bool audio_out_7b_silent = true;
    for (int i = 0; i < myBuffers->audio_out_7b_sample_count; i++) {
        if (myBuffers->audio_out_7b_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_7b_samples[i] > kJBox_SilentThreshold) {
            audio_out_7b_silent = false;
            break;
        }
    }
    if (!audio_out_7b_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_7b_buffer, 0, myBuffers->audio_out_7b_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_7b_samples);
    }
    bool audio_out_7c_silent = true;
    for (int i = 0; i < myBuffers->audio_out_7c_sample_count; i++) {
        if (myBuffers->audio_out_7c_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_7c_samples[i] > kJBox_SilentThreshold) {
            audio_out_7c_silent = false;
            break;
        }
    }
    if (!audio_out_7c_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_7c_buffer, 0, myBuffers->audio_out_7c_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_7c_samples);
    }
    bool audio_out_7d_silent = true;
    for (int i = 0; i < myBuffers->audio_out_7d_sample_count; i++) {
        if (myBuffers->audio_out_7d_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_7d_samples[i] > kJBox_SilentThreshold) {
            audio_out_7d_silent = false;
            break;
        }
    }
    if (!audio_out_7d_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_7d_buffer, 0, myBuffers->audio_out_7d_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_7d_samples);
    }
    bool audio_out_8a_silent = true;
    for (int i = 0; i < myBuffers->audio_out_8a_sample_count; i++) {
        if (myBuffers->audio_out_8a_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_8a_samples[i] > kJBox_SilentThreshold) {
            audio_out_8a_silent = false;
            break;
        }
    }
    if (!audio_out_8a_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_8a_buffer, 0, myBuffers->audio_out_8a_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_8a_samples);
    }
    bool audio_out_8b_silent = true;
    for (int i = 0; i < myBuffers->audio_out_8b_sample_count; i++) {
        if (myBuffers->audio_out_8b_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_8b_samples[i] > kJBox_SilentThreshold) {
            audio_out_8b_silent = false;
            break;
        }
    }
    if (!audio_out_8b_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_8b_buffer, 0, myBuffers->audio_out_8b_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_8b_samples);
    }
    bool audio_out_8c_silent = true;
    for (int i = 0; i < myBuffers->audio_out_8c_sample_count; i++) {
        if (myBuffers->audio_out_8c_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_8c_samples[i] > kJBox_SilentThreshold) {
            audio_out_8c_silent = false;
            break;
        }
    }
    if (!audio_out_8c_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_8c_buffer, 0, myBuffers->audio_out_8c_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_8c_samples);
    }
    bool audio_out_8d_silent = true;
    for (int i = 0; i < myBuffers->audio_out_8d_sample_count; i++) {
        if (myBuffers->audio_out_8d_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_8d_samples[i] > kJBox_SilentThreshold) {
            audio_out_8d_silent = false;
            break;
        }
    }
    if (!audio_out_8d_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_8d_buffer, 0, myBuffers->audio_out_8d_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_8d_samples);
    }
    bool outDiff = false;
    // Write RT Owner
    if (curOutputs->led_1a != prevOutputs->led_1a) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_1a > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_1a], 10);
        }
        else if (curOutputs->led_1a < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_1a], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_1a], curOutputs->led_1a);
        }
        outDiff = true;
    }
    if (curOutputs->led_1b != prevOutputs->led_1b) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_1b > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_1b], 10);
        }
        else if (curOutputs->led_1b < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_1b], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_1b], curOutputs->led_1b);
        }
        outDiff = true;
    }
    if (curOutputs->led_1c != prevOutputs->led_1c) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_1c > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_1c], 10);
        }
        else if (curOutputs->led_1c < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_1c], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_1c], curOutputs->led_1c);
        }
        outDiff = true;
    }
    if (curOutputs->led_1d != prevOutputs->led_1d) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_1d > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_1d], 10);
        }
        else if (curOutputs->led_1d < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_1d], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_1d], curOutputs->led_1d);
        }
        outDiff = true;
    }
    if (curOutputs->led_2a != prevOutputs->led_2a) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_2a > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_2a], 10);
        }
        else if (curOutputs->led_2a < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_2a], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_2a], curOutputs->led_2a);
        }
        outDiff = true;
    }
    if (curOutputs->led_2b != prevOutputs->led_2b) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_2b > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_2b], 10);
        }
        else if (curOutputs->led_2b < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_2b], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_2b], curOutputs->led_2b);
        }
        outDiff = true;
    }
    if (curOutputs->led_2c != prevOutputs->led_2c) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_2c > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_2c], 10);
        }
        else if (curOutputs->led_2c < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_2c], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_2c], curOutputs->led_2c);
        }
        outDiff = true;
    }
    if (curOutputs->led_2d != prevOutputs->led_2d) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_2d > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_2d], 10);
        }
        else if (curOutputs->led_2d < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_2d], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_2d], curOutputs->led_2d);
        }
        outDiff = true;
    }
    if (curOutputs->led_3a != prevOutputs->led_3a) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_3a > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_3a], 10);
        }
        else if (curOutputs->led_3a < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_3a], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_3a], curOutputs->led_3a);
        }
        outDiff = true;
    }
    if (curOutputs->led_3b != prevOutputs->led_3b) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_3b > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_3b], 10);
        }
        else if (curOutputs->led_3b < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_3b], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_3b], curOutputs->led_3b);
        }
        outDiff = true;
    }
    if (curOutputs->led_3c != prevOutputs->led_3c) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_3c > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_3c], 10);
        }
        else if (curOutputs->led_3c < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_3c], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_3c], curOutputs->led_3c);
        }
        outDiff = true;
    }
    if (curOutputs->led_3d != prevOutputs->led_3d) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_3d > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_3d], 10);
        }
        else if (curOutputs->led_3d < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_3d], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_3d], curOutputs->led_3d);
        }
        outDiff = true;
    }
    if (curOutputs->led_4a != prevOutputs->led_4a) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_4a > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_4a], 10);
        }
        else if (curOutputs->led_4a < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_4a], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_4a], curOutputs->led_4a);
        }
        outDiff = true;
    }
    if (curOutputs->led_4b != prevOutputs->led_4b) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_4b > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_4b], 10);
        }
        else if (curOutputs->led_4b < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_4b], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_4b], curOutputs->led_4b);
        }
        outDiff = true;
    }
    if (curOutputs->led_4c != prevOutputs->led_4c) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_4c > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_4c], 10);
        }
        else if (curOutputs->led_4c < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_4c], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_4c], curOutputs->led_4c);
        }
        outDiff = true;
    }
    if (curOutputs->led_4d != prevOutputs->led_4d) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_4d > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_4d], 10);
        }
        else if (curOutputs->led_4d < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_4d], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_4d], curOutputs->led_4d);
        }
        outDiff = true;
    }
    if (curOutputs->led_5a != prevOutputs->led_5a) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_5a > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_5a], 10);
        }
        else if (curOutputs->led_5a < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_5a], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_5a], curOutputs->led_5a);
        }
        outDiff = true;
    }
    if (curOutputs->led_5b != prevOutputs->led_5b) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_5b > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_5b], 10);
        }
        else if (curOutputs->led_5b < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_5b], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_5b], curOutputs->led_5b);
        }
        outDiff = true;
    }
    if (curOutputs->led_5c != prevOutputs->led_5c) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_5c > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_5c], 10);
        }
        else if (curOutputs->led_5c < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_5c], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_5c], curOutputs->led_5c);
        }
        outDiff = true;
    }
    if (curOutputs->led_5d != prevOutputs->led_5d) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_5d > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_5d], 10);
        }
        else if (curOutputs->led_5d < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_5d], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_5d], curOutputs->led_5d);
        }
        outDiff = true;
    }
    if (curOutputs->led_6a != prevOutputs->led_6a) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_6a > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_6a], 10);
        }
        else if (curOutputs->led_6a < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_6a], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_6a], curOutputs->led_6a);
        }
        outDiff = true;
    }
    if (curOutputs->led_6b != prevOutputs->led_6b) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_6b > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_6b], 10);
        }
        else if (curOutputs->led_6b < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_6b], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_6b], curOutputs->led_6b);
        }
        outDiff = true;
    }
    if (curOutputs->led_6c != prevOutputs->led_6c) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_6c > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_6c], 10);
        }
        else if (curOutputs->led_6c < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_6c], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_6c], curOutputs->led_6c);
        }
        outDiff = true;
    }
    if (curOutputs->led_6d != prevOutputs->led_6d) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_6d > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_6d], 10);
        }
        else if (curOutputs->led_6d < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_6d], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_6d], curOutputs->led_6d);
        }
        outDiff = true;
    }
    if (curOutputs->led_7a != prevOutputs->led_7a) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_7a > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_7a], 10);
        }
        else if (curOutputs->led_7a < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_7a], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_7a], curOutputs->led_7a);
        }
        outDiff = true;
    }
    if (curOutputs->led_7b != prevOutputs->led_7b) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_7b > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_7b], 10);
        }
        else if (curOutputs->led_7b < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_7b], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_7b], curOutputs->led_7b);
        }
        outDiff = true;
    }
    if (curOutputs->led_7c != prevOutputs->led_7c) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_7c > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_7c], 10);
        }
        else if (curOutputs->led_7c < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_7c], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_7c], curOutputs->led_7c);
        }
        outDiff = true;
    }
    if (curOutputs->led_7d != prevOutputs->led_7d) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_7d > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_7d], 10);
        }
        else if (curOutputs->led_7d < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_7d], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_7d], curOutputs->led_7d);
        }
        outDiff = true;
    }
    if (curOutputs->led_8a != prevOutputs->led_8a) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_8a > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_8a], 10);
        }
        else if (curOutputs->led_8a < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_8a], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_8a], curOutputs->led_8a);
        }
        outDiff = true;
    }
    if (curOutputs->led_8b != prevOutputs->led_8b) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_8b > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_8b], 10);
        }
        else if (curOutputs->led_8b < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_8b], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_8b], curOutputs->led_8b);
        }
        outDiff = true;
    }
    if (curOutputs->led_8c != prevOutputs->led_8c) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_8c > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_8c], 10);
        }
        else if (curOutputs->led_8c < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_8c], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_8c], curOutputs->led_8c);
        }
        outDiff = true;
    }
    if (curOutputs->led_8d != prevOutputs->led_8d) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_8d > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_8d], 10);
        }
        else if (curOutputs->led_8d < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_8d], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_8d], curOutputs->led_8d);
        }
        outDiff = true;
    }
    // Write CV Output
    if (outDiff) {
        // Swap Outputs
        outputs_t *swapOutputs = prevOutputs;
        prevOutputs = curOutputs;
        curOutputs = swapOutputs;
        // Initialize
        curOutputs->copy(prevOutputs);
    }
    // Store Data pointers
    myInstance->data_cur = curData;
    myInstance->data_prev = prevData;
    myInstance->outputs_cur = curOutputs;
    myInstance->outputs_prev = prevOutputs;
    // Store DSP pointers
    myInstance->dsp_cur = curDSP;
    myInstance->dsp_prev = prevDSP;
}


