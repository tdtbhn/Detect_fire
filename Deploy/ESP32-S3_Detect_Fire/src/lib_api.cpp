/* Simple API: run Edge Impulse classifier directly on static images in image.h
 * This file implements a minimal, easy-to-follow flow:
 * - expose Run_Inference(image_rgb888, w, h) for callers who have an RGB888 buffer
 * - expose Run_Inference_ImageH_Samples() which runs the 3 arrays in image.h (Fire/Open/Close)
 * - use a tiny get_data callback that reads packed 24-bit RGB values from a const unsigned long array
 */

#include "lib_api.h"
#include <fire_detect_inferencing.h>
#include "image.h"

static const unsigned long *g_current_image_pixels = nullptr;
static size_t g_current_image_pixel_count = 0;

static int imageh_get_data(size_t offset, size_t length, float *out_ptr)
{
    if (!g_current_image_pixels || !out_ptr) return -1;
    if ((offset + length) > g_current_image_pixel_count) return -1;

    for (size_t i = 0; i < length; i++) {
        const uint32_t pix = static_cast<uint32_t>(g_current_image_pixels[offset + i]);
        out_ptr[i] = static_cast<float>(pix);
    }

    return 0;
}

static void print_result(const ei_impulse_result_t &r)
{
    ei_printf("Predictions (DSP: %d ms., Classification: %d ms., Anomaly: %d ms.): \n",
              r.timing.dsp, r.timing.classification, r.timing.anomaly);

#if EI_CLASSIFIER_OBJECT_DETECTION == 1
    ei_printf("Object detection not supported by this simple helper\n");
#else
    for (uint16_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++) {
        ei_printf("  %s: ", ei_classifier_inferencing_categories[i]);
        ei_printf("%.5f\n", r.classification[i].value);
    }
#endif

#if EI_CLASSIFIER_HAS_ANOMALY
    ei_printf("Anomaly prediction: %.3f\n", r.anomaly);
#endif
}

void Run_Inference_Packed(const unsigned long *pixels, size_t count)
{
    if (!pixels) {
        ei_printf("[ERROR] Run_Inference_Packed: pixels pointer is null\n");
        return;
    }

    const int expected_pixels = EI_CLASSIFIER_INPUT_WIDTH * EI_CLASSIFIER_INPUT_HEIGHT;
    if (count != expected_pixels) {
        ei_printf("[ERROR] Run_Inference_Packed: pixel count mismatch (got %u, expected %u)\n",
                  (unsigned)count, (unsigned)expected_pixels);
        return;
    }

    g_current_image_pixels = pixels;
    g_current_image_pixel_count = count;

    ei::signal_t signal;
    signal.total_length = expected_pixels;
    signal.get_data = &imageh_get_data;

    ei_impulse_result_t result = {0};
    EI_IMPULSE_ERROR err = run_classifier(&signal, &result, false);
    if (err != EI_IMPULSE_OK) {
        ei_printf("ERR: Failed to run classifier (%d)\n", err);
        g_current_image_pixels = nullptr;
        g_current_image_pixel_count = 0;
        return;
    }

    print_result(result);

    g_current_image_pixels = nullptr;
    g_current_image_pixel_count = 0;
}

void Run_Inference_ImageH_Samples(void)
{
    struct Sample { const char *name; const unsigned long *arr; size_t count; };

    const Sample samples[] = {
        { "Fire", Fire, sizeof(Fire) / sizeof(Fire[0]) },
        { "Open", Open, sizeof(Open) / sizeof(Open[0]) },
        { "Close", Close, sizeof(Close) / sizeof(Close[0]) },
    };

    const int expected = EI_CLASSIFIER_INPUT_WIDTH * EI_CLASSIFIER_INPUT_HEIGHT;

    for (const auto &s : samples) {
        if (s.count != expected) {
            ei_printf("[WARN] Skipping %s: pixel count %u != expected %u\n",
                      s.name, (unsigned)s.count, (unsigned)expected);
            continue;
        }

        ei_printf("[EI] Running sample: %s\n", s.name);

        g_current_image_pixels = s.arr;
        g_current_image_pixel_count = s.count;

        ei::signal_t signal;
        signal.total_length = expected;
        signal.get_data = &imageh_get_data;

        ei_impulse_result_t result = { 0 };
        EI_IMPULSE_ERROR err = run_classifier(&signal, &result, false);
        if (err != EI_IMPULSE_OK) {
            ei_printf("ERR: Failed to run classifier on %s (%d)\n", s.name, err);
        }
        else {
            print_result(result);
        }

        g_current_image_pixels = nullptr;
        g_current_image_pixel_count = 0;
    }
}
