#include "MQTT.h"
#include "MQTTClient.h"
#include <stdio.h>
#include <string.h>

#define ADDRESS "tcp://localhost:1883"
#define TIMEOUT 10000L
#define QOS 1
#define ERROR_CODE (-1)

static MQTTClient client;
static MQTTClient_message msg =  MQTTClient_message_initializer;
static MQTTClient_token token;

int MQTT_Init(const char* clientID) {
    int rc = ERROR_CODE;
    MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
    MQTTClient_create(&client, ADDRESS, clientID, MQTTCLIENT_PERSISTENCE_NONE, NULL);
    conn_opts.keepAliveInterval = 20;
    conn_opts.cleansession = 1;

    rc = MQTTClient_connect(client, &conn_opts);

    if (rc != MQTTCLIENT_SUCCESS) {
        printf("Failed to connect, return code %d\n", rc);
        return ERROR_CODE;
    }

    return rc;
}

int MQTT_Subscribe(const char* topic) {
    int rc = ERROR_CODE;

    rc = MQTTClient_subscribe(client, topic, QOS);

    if (rc != MQTTCLIENT_SUCCESS) {
        printf("Failed to subscribe, return code %d\n", rc);
        return ERROR_CODE;
    }

    return rc;

}

int MQTT_Publish(const char* topic, const char* payload) {
    int rc = ERROR_CODE;
    msg.payload = (void*)payload;
    msg.payloadlen = strlen(payload);
    msg.qos = QOS;
    msg.retained = 0;

    rc = MQTTClient_publishMessage(client, topic, &msg, &token);

    if (rc != MQTTCLIENT_SUCCESS) {
        printf("Failed to publish message, return code %d\n", rc);
        return ERROR_CODE;
    }

    rc = MQTTClient_waitForCompletion(client, token, TIMEOUT);

    if (rc != MQTTCLIENT_SUCCESS) {
        printf("Failed to wait for completion, return code %d\n", rc);
        return ERROR_CODE;
    }

    return rc;
}

int MQTT_Close() {
    int rc = ERROR_CODE;

    rc = MQTTClient_disconnect(client, TIMEOUT);

    if (rc != MQTTCLIENT_SUCCESS) {
        printf("Failed to disconnect, return code %d\n", rc);
        return ERROR_CODE;
    }

    MQTTClient_destroy(&client);

    return rc;
}
