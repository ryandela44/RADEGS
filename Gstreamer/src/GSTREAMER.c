#include "GSTREAMER.h"
#include <gst/app/gstappsink.h>
#include <gst/gst.h>
#include <stdio.h>

// Sender pipeline elements
static GstElement *send_pipeline;
static GstElement *video_source;
static GstElement *videoconvert;
static GstElement *encoder;
static GstElement *rtppay;
static GstElement *udpsink;

// Receiver pipeline elements
static GstElement *recv_pipeline;
static GstElement *udpsrc;
static GstElement *rtpdepay;
static GstElement *decoder;
static GstElement *videoconvert_rcv;
static GstElement *appsink;

static GstBus *bus;
static GstMessage *msg;

int GSTREAMER_Init() {
    gst_init(NULL, NULL);
    return 0;
}

int GSTREAMER_Init_Sender(const char* host, int port) {
    send_pipeline = gst_pipeline_new("sender-pipeline");
    
    // Create elements for sender
    video_source = gst_element_factory_make("videotestsrc", "source");
    videoconvert = gst_element_factory_make("videoconvert", "convert");

#ifdef NVIDIA
    encoder = gst_element_factory_make("nvv4l2h264enc", "encoder");
#else
    encoder = gst_element_factory_make("x264enc", "encoder");
#endif

    rtppay = gst_element_factory_make("rtph264pay", "rtppay");
    udpsink = gst_element_factory_make("udpsink", "sink");
    
    if (!send_pipeline || !video_source || !videoconvert || !encoder || !rtppay || !udpsink) {
        g_printerr("Failed to create sender elements.\n");
        return -1;
    }
    
    // Configure elements
    g_object_set(G_OBJECT(video_source), "pattern", 0, NULL);  // SMPTE test pattern
    g_object_set(G_OBJECT(encoder), 
                 "tune", "zerolatency", //zerolatency
                 "speed-preset", 1,    // ultrafast
                 "key-int-max", 5,     // GOP size
                 "bitrate", 2000,      // 2 Mbps
                 NULL);
    g_object_set(G_OBJECT(rtppay), 
                 "config-interval", 1,
                 "pt", 96,
                 NULL);
    g_object_set(G_OBJECT(udpsink), 
                 "host", host, 
                 "port", port, 
                 NULL);
    
    // Add elements to pipeline
    gst_bin_add_many(GST_BIN(send_pipeline), video_source, videoconvert, 
                     encoder, rtppay, udpsink, NULL);
    
    // Link elements
    if (!gst_element_link_many(video_source, videoconvert, encoder, rtppay, udpsink, NULL)) {
        g_printerr("Sender elements could not be linked.\n");
        gst_object_unref(send_pipeline);
        return -1;
    }
    
    printf("Sender pipeline created: %s:%d\n", host, port);
    return 0;
}

int GSTREAMER_Init_Receiver(int port) {
    recv_pipeline = gst_pipeline_new("receiver-pipeline");
    
    // Create elements for receiver
    udpsrc = gst_element_factory_make("udpsrc", "source");
    rtpdepay = gst_element_factory_make("rtph264depay", "depay");

#ifdef NVIDIA
    decoder = gst_element_factory_make("nvv4l2decoder", "decoder");
#else
    decoder = gst_element_factory_make("avdec_h264", "decoder");
#endif
    videoconvert_rcv = gst_element_factory_make("videoconvert", "convert");
    appsink = gst_element_factory_make("appsink", "sink");
    
    if (!recv_pipeline || !udpsrc || !rtpdepay || !decoder || !videoconvert_rcv || !appsink) {
        g_printerr("Failed to create receiver elements.\n");
        return -1;
    }
    
    // Configure elements
    GstCaps *caps = gst_caps_new_simple("application/x-rtp",
                                        "media", G_TYPE_STRING, "video",
                                        "encoding-name", G_TYPE_STRING, "H264",
                                        "payload", G_TYPE_INT, 96,
                                        NULL);
    g_object_set(G_OBJECT(udpsrc), 
                 "port", port, 
                 "caps", caps,
                 NULL);
    gst_caps_unref(caps);
    
    g_object_set(G_OBJECT(appsink), 
                 "emit-signals", TRUE,
                 "max-buffers", 1,      // Keep only latest frame
                 "drop", TRUE,          // Drop old frames
                 NULL);
    
    // Add elements to pipeline
    gst_bin_add_many(GST_BIN(recv_pipeline), udpsrc, rtpdepay, 
                     decoder, videoconvert_rcv, appsink, NULL);
    
    // Link elements
    if (!gst_element_link_many(udpsrc, rtpdepay, decoder, videoconvert_rcv, appsink, NULL)) {
        g_printerr("Receiver elements could not be linked.\n");
        gst_object_unref(recv_pipeline);
        return -1;
    }
    
    printf("Receiver pipeline created on port %d\n", port);
    return 0;
}

void GSTREAMER_Send() {
    if (!send_pipeline) {
        g_printerr("Sender pipeline not initialized.\n");
        return;
    }
    
    // Start playing
    GstStateChangeReturn ret = gst_element_set_state(send_pipeline, GST_STATE_PLAYING);
    if (ret == GST_STATE_CHANGE_FAILURE) {
        g_printerr("Unable to set sender pipeline to playing state.\n");
        return;
    }
    
    printf("Sender pipeline started.\n");
}

void GSTREAMER_Rcv() {
    if (!recv_pipeline) {
        g_printerr("Receiver pipeline not initialized.\n");
        return;
    }
    
    // Start playing
    GstStateChangeReturn ret = gst_element_set_state(recv_pipeline, GST_STATE_PLAYING);
    if (ret == GST_STATE_CHANGE_FAILURE) {
        g_printerr("Unable to set receiver pipeline to playing state.\n");
        return;
    }
    
    printf("Receiver pipeline started.\n");
}

GstSample* GSTREAMER_Pull_Frame() {
    if (!appsink) {
        g_printerr("AppSink not initialized.\n");
        return NULL;
    }
    
    // Pull a sample (frame) from appsink
    GstSample *sample = gst_app_sink_pull_sample(GST_APP_SINK(appsink));
    
    return sample;  // Caller must unref this
}

void GSTREAMER_Stop_Sender() {
    if (send_pipeline) {
        gst_element_set_state(send_pipeline, GST_STATE_NULL);
    }
}

void GSTREAMER_Stop_Receiver() {
    if (recv_pipeline) {
        gst_element_set_state(recv_pipeline, GST_STATE_NULL);
    }
}

void GSTREAMER_Close() {
    if (send_pipeline) {
        gst_element_set_state(send_pipeline, GST_STATE_NULL);
        gst_object_unref(send_pipeline);
    }
    if (recv_pipeline) {
        gst_element_set_state(recv_pipeline, GST_STATE_NULL);
        gst_object_unref(recv_pipeline);
    }
}

