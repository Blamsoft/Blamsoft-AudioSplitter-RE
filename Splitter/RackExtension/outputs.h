// Audio Splitter Outputs
// Copyright 2013 Blamsoft, Inc.
class outputs_t {
public:
    // custom_properties
    int led_1a;
    int led_1b;
    int led_1c;
    int led_1d;
    int led_2a;
    int led_2b;
    int led_2c;
    int led_2d;
    int led_3a;
    int led_3b;
    int led_3c;
    int led_3d;
    int led_4a;
    int led_4b;
    int led_4c;
    int led_4d;
    int led_5a;
    int led_5b;
    int led_5c;
    int led_5d;
    int led_6a;
    int led_6b;
    int led_6c;
    int led_6d;
    int led_7a;
    int led_7b;
    int led_7c;
    int led_7d;
    int led_8a;
    int led_8b;
    int led_8c;
    int led_8d;
    // cv out values
    // constructor
    outputs_t(void) :
        led_1a(0),
        led_1b(0),
        led_1c(0),
        led_1d(0),
        led_2a(0),
        led_2b(0),
        led_2c(0),
        led_2d(0),
        led_3a(0),
        led_3b(0),
        led_3c(0),
        led_3d(0),
        led_4a(0),
        led_4b(0),
        led_4c(0),
        led_4d(0),
        led_5a(0),
        led_5b(0),
        led_5c(0),
        led_5d(0),
        led_6a(0),
        led_6b(0),
        led_6c(0),
        led_6d(0),
        led_7a(0),
        led_7b(0),
        led_7c(0),
        led_7d(0),
        led_8a(0),
        led_8b(0),
        led_8c(0),
        led_8d(0)
    {}
    // copy
    void copy(outputs_t *newData) {
        led_1a = newData->led_1a;
        led_1b = newData->led_1b;
        led_1c = newData->led_1c;
        led_1d = newData->led_1d;
        led_2a = newData->led_2a;
        led_2b = newData->led_2b;
        led_2c = newData->led_2c;
        led_2d = newData->led_2d;
        led_3a = newData->led_3a;
        led_3b = newData->led_3b;
        led_3c = newData->led_3c;
        led_3d = newData->led_3d;
        led_4a = newData->led_4a;
        led_4b = newData->led_4b;
        led_4c = newData->led_4c;
        led_4d = newData->led_4d;
        led_5a = newData->led_5a;
        led_5b = newData->led_5b;
        led_5c = newData->led_5c;
        led_5d = newData->led_5d;
        led_6a = newData->led_6a;
        led_6b = newData->led_6b;
        led_6c = newData->led_6c;
        led_6d = newData->led_6d;
        led_7a = newData->led_7a;
        led_7b = newData->led_7b;
        led_7c = newData->led_7c;
        led_7d = newData->led_7d;
        led_8a = newData->led_8a;
        led_8b = newData->led_8b;
        led_8c = newData->led_8c;
        led_8d = newData->led_8d;
    }
};


