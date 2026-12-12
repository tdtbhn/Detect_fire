#ifndef API_H
#define API_H

#include <stddef.h>
#include <stdint.h>
#include <Arduino.h>

extern uint8_t *snapshot_buffer;

/* ---------------------- Camera API ---------------------- */
int Camera_Get_Data(size_t offset, size_t length, float *output_ptr);
bool Camera_Capture(uint32_t image_width, uint32_t image_height, uint8_t *output_buffer);

/* ---------------------- Classifier API ---------------------- */
#define MAX_CLASSIFICATION_LABELS 10 // Maximum number of labels to store
struct InferenceRequest
{
    String response_target;
    String request_id;
    float weight;
};

/**
 * @brief Run inference on an image matrix (RGB888)
 * @param image_rgb888 Pointer to RGB888 image buffer (width*height*3 bytes)
 * @param width Image width in pixels
 * @param height Image height in pixels
 *
 * This function runs the Edge Impulse classifier on the provided image
 * and prints timing (DSP, classification), top label and full predictions
 * to Serial. It does not perform any network or SD operations.
 */
/**
 * @brief Run inference on a packed 24-bit RGB image buffer
 * @param pixels Pointer to packed RGB pixels (each element is 0xRRGGBB)
 * @param count Number of pixels (should be EI_CLASSIFIER_INPUT_WIDTH * EI_CLASSIFIER_INPUT_HEIGHT)
 */
void Run_Inference_Packed(const unsigned long *pixels, size_t count);

/**
 * @brief Run inference for 3 static images in image.h: fire, Open, Close.
 */
void Run_Inference_ImageH_Samples(void);

#endif // API_H
