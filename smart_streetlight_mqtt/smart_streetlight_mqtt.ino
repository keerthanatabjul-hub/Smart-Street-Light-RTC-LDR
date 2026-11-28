#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

const char* mqtt_server = "broker.hivemq.com";
const char* topic = "esp32/a7a9f4/streetlight";

WiFiClient espClient;
PubSubClient client(espClient);

void setup()
{
    Serial.begin(9600);
    Serial.setTimeout(200);

    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);

    Serial.println("Connecting to WiFi...");

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nWiFi Connected");
    Serial.println(WiFi.localIP());

    client.setServer(mqtt_server, 1883);
    client.setBufferSize(1024);
}

void loop()
{
    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("WiFi Disconnected");
        delay(1000);
        return;
    }

    if (!client.connected())
    {
        Serial.println("Connecting to MQTT...");

        String clientID = "StreetLight-" +
            String((uint32_t)ESP.getEfuseMac(), HEX);

        if (client.connect(clientID.c_str()))
        {
            Serial.println("MQTT Connected");
        }
        else
        {
            Serial.print("MQTT Failed: ");
            Serial.println(client.state());
            delay(2000);
            return;
        }
    }

    client.loop();

    if (Serial.available())
    {
        String data = Serial.readStringUntil('\n');
        data.trim();

        if (data.length() > 0)
        {
            Serial.print("Received: ");
            Serial.println(data);

            if (client.publish(topic, data.c_str()))
            {
                Serial.println("Published Successfully");
            }
            else
            {
                Serial.println("Publish Failed");
            }
        }
    }
}
