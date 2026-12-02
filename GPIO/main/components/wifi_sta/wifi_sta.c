#include "esp_event.h"
#include "esp_wifi.h"
#include "esp_netif.h"
#include "esp_log.h"

#include "wifi_sta.h"

//debug message
static const char *TAG = "wifi_sta";

//global variable
static esp_netif_t *sta_netif = NULL;
static EventGroupHandle_t wifi_sta_event_group = NULL;
static wifi_netif_driver_t *sta_netif_driver = NULL;

//function prototypes
static void on_wifi_event(  void *arg, 
                            esp_event_base_t event_base, 
                            int32_t event_id,
                            void *event_data);

static void on_ip_event(    void *arg, 
                            esp_event_base_t event_base, 
                            int32_t event_id,
                            void *event_data);

static void wifi_start(     void *arg, 
                            esp_event_base_t event_base, 
                            int32_t event_id,
                            void *event_data);
    
//event Handler
static void on_wifi_event(void *arg,
                             esp_event_base_t event_base, 
                            int32_t event_id,
                            void *event_data)
{
    switch(event_id){
        case WIFI_EVENT_STA_START:
        if(s_wifi_netif != NULL){
            wifi_start(s_wifi_netif, event_base, event_id, event_data);
        } break;
        case WIFI_EVENT_STA_STOP:
        if(s_wifi_netif != NULL){
            esp_netif_stop(s_wifi_netif, event_base, event_id, event_data);
        } break;
        case WIFI_EVENT_STA_CONNECTED:
        if(s_wifi_netif == NULL){
            ESP_LOGE(TAG, "STA netif is NULL");
            return;
        }
        //print AP information
        wifi_event_sta_connected_t *event_sta_connected = (wifi_event_sta_connected_t *)event_data;
        ESP_LOGI(TAG, "Connected to AP");
        ESP_LOGI(TAG, "SSID: %s", event_sta_connected->ssid);
        ESP_LOGI(TAG, "Channel: %d", event_sta_connected->channel);
        ESP_LOGI(TAG, "Authmode: %d", event_sta_connected->authmode);
        ESPLOGI(TAG, "AID: %d", event_sta_connected->aid);

    }
}
