#include "web_server.h"
#include "../../system/rtos_handles.h"
#include <ESPAsyncWebServer.h>

AsyncWebServer server(80);

static String build_json(){
    String json;

    xSemaphoreTake(g_data_mutex, portMAX_DELAY);

    json = "{";
    json += "\"mpu\":{";
    json += "\"ax\":" + String(g_system_data.mpu.ax) + ",";
    json += "\"ay\":" + String(g_system_data.mpu.ay) + ",";
    json += "\"az\":" + String(g_system_data.mpu.az) + "},";

    json += "\"dht\":{";
    json += "\"temp\":" + String(g_system_data.dht.temp) + ",";
    json += "\"humidity\":" + String(g_system_data.dht.humidity) + "}";
    json += "}";

    xSemaphoreGive(g_data_mutex);

    return json;
}

void web_server_init(){

    // server.on("/data", HTTP_GET, [](AsyncWebServerRequest *request){
    //     request->send(200, "application/json", build_json());
    // });

    Serial.println("[WebServer] Initializing...");

    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        Serial.println("[WebServer] Root requested");
        request->send(200, "text/plain", "ESP32 Web Server Working");
    });
    
    server.begin();
    
    Serial.println("[WebServer] Started");
}