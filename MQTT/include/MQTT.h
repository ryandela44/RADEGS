#ifndef MQTT_H
#define MQTT_H

#ifdef __cplusplus
extern "C" {
#endif

int MQTT_Init(const char* clientID) ;
int MQTT_Subscribe(const char* topic);
int MQTT_Publish(const char* topic, const char* payload);
int MQTT_Close();

#ifdef  __cplusplus
}
#endif

#endif //MQTT_H