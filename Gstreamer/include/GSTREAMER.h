#ifndef GSTREAMER_H
#define GSTREAMER_H

#include <gst/gst.h>

#ifdef __cplusplus
extern "C" {
#endif

// Initialize GStreamer
int GSTREAMER_Init();

// Initialize sender pipeline
int GSTREAMER_Init_Sender(const char* host, int port);

// Initialize receiver pipeline
int GSTREAMER_Init_Receiver(int port);

// Start sending video
void GSTREAMER_Send();

// Start receiving video
void GSTREAMER_Rcv();

// Pull a single frame from receiver
GstSample* GSTREAMER_Pull_Frame();

// Stop pipelines
void GSTREAMER_Stop_Sender();
void GSTREAMER_Stop_Receiver();

// Cleanup
void GSTREAMER_Close();

#ifdef __cplusplus
}
#endif

#endif //GSTREAMER_H