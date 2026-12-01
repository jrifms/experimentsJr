#include "Iothomeassistant.h"

HomeAssistant::HomeAssistant() : mqtt(espClient)
{
    if(DEBUG_MSG){
        Serial.println("[ - Begin the connection with mqtt");
    }
}

void HomeAssistant::setup()
{
   mqtt->setServer(MQTT_SERVER, PORT_MQTT);
}

// Conectar MQTT
void HomeAssistant::connectMQTT()
{
    while (!mqtt->connected())
    {
        if (mqtt->connect(NAME_DEVICE_HOMEASSISTANT, MQTT_USER, MQTT_PASSWORD))
        {
            if(DEBUG_MSG){
                Serial.println("MQTT conectado!");
            }
        }
        else
        {
            if(DEBUG_MSG){
                Serial.println("Falha MQTT!");
                delay(3000);
            }
        }
    }
}

//This code is responsable for putting in loop for running this project
void HomeAssistant::loop_()
{
    if(!mqtt->connected()){
        this->connectMQTT();
    }else{
        if(DEBUG_MSG){
            Serial.println("[ - Problems in connection mqtt!");
        }
    }

   mqtt->loop();
}

//This code is responsable for send data
void HomeAssistant::sendData(char buffer[MAX_BUFFER_SEND])
{
   mqtt->publish(NAME_DEVICE_SEND_DATA, buffer);
}

 