#include "wifi_manager.h"
#include <WiFi.h>

const char* ssid = "VMKB Reading Room";
const char* password = "VMKBConnect";

void wifi_init(){
    WiFi.begin(ssid, password);

    while(WiFi.status() != WL_CONNECTED){
        delay(500);
        printf(".");
    }

    Serial.println("WiFi Connected");
    Serial.println(WiFi.localIP());
}