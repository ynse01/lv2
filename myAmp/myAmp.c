#include "stddef.h"
#include "stdlib.h"
#include "lv2.h"

typedef struct {
    float *audioInPtr;
    float *audioOutPtr;
    float *controlPtr;
} MyAmp;

/* internal core methods */
static LV2_Handle instantiate(const struct LV2_Descriptor *descriptor, double sample_rate, const char *bundle_path, const LV2_Feature *const *features)
{
    MyAmp* m = (MyAmp*) calloc (1, sizeof (MyAmp));
    return m;
}

static void connect_port(LV2_Handle instance, uint32_t port, void *data_location)
{
    MyAmp* m = (MyAmp*) instance;
    if (!m) return;

    switch (port)
    {
    case 0:
        m->audioInPtr = (float*) data_location;
        break;

    case 1:
        m->audioOutPtr = (float*) data_location;
        break;

    case 2:
        m->controlPtr = (float*) data_location;
        break;
    
    default:
        break;
    }
}

static void activate(LV2_Handle instance)
{
    /* not needed here */
}

static void run (LV2_Handle instance, uint32_t sample_count)
{
    MyAmp* m = (MyAmp*) instance;
    if (!m) return;
    if ((!m->audioInPtr) || (!m->audioOutPtr) || (!m->controlPtr)) return;

    for (uint32_t i = 0; i < sample_count; ++i)
    {
        m->audioOutPtr[i] = m->audioInPtr[i] * *(m->controlPtr);
    }
}

static void deactivate(LV2_Handle instance)
{
    /* not needed here */
}

static void cleanup(LV2_Handle instance)
{
    MyAmp* m = (MyAmp*) instance;
    if (!m) return;
    free (m);
}

static const void* extension_data(const char *uri)
{
    return NULL;
}

/* descriptor */
static LV2_Descriptor const descriptor =
{
    "https://github.com/ynse01/lv2/myAmp",
    instantiate,
    connect_port,
    activate /* or NULL */,
    run,
    deactivate /* or NULL */,
    cleanup,
    extension_data /* or NULL */
};

/* interface */
const LV2_SYMBOL_EXPORT LV2_Descriptor* lv2_descriptor(uint32_t index)
{
    if (index == 0) return &descriptor;
    else return NULL;
}
