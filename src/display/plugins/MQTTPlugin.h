#ifndef MQTTPLUGIN_H
#define MQTTPLUGIN_H
#include "../core/Plugin.h"
#include <MQTT.h>
#include <WiFi.h>

constexpr int MQTT_CONNECTION_RETRIES = 5;
constexpr int MQTT_CONNECTION_DELAY = 1000;
constexpr unsigned long MQTT_RECONNECT_INTERVAL_MS = 30000;

class MQTTPlugin : public Plugin {
  public:
    void setup(Controller *controller, PluginManager *pluginManager) override;
    bool connect(Controller *controller, int attempts = MQTT_CONNECTION_RETRIES);
    void loop() override;

  private:
    void publish(const std::string &topic, const std::string &message);
    void publishBrewState(const char *state);
    void publishDiscovery(Controller *controller);
    Controller *controller = nullptr;
    unsigned long lastReconnect = 0;
    MQTTClient client;
    WiFiClient net;

    float lastTemperature = 0;
};

#endif // MQTTPLUGIN_H
