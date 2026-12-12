#ifndef MAIN_WIFI_APP_H
#define MAIN_WIFI_APP_H

//To list network interface objects

#include "esp_netif.h"
#include "freertos/FreeRTOS.h"

//wifi application settings
#define WIFI_AP_SSID            "ESP32-AP" //AP mode SSID
#define WIFI_AP_PASSWORD        "esp32ap123" /* WPA2-PSK requires at least 8 chars */
#define WIFI_AP_CHANNEL         1
#define WIFI_AP_SSID_HIDDEN     0 //AP visible
#define WIFI_AP_MAX_CONNECTIONS 5 //AP mode max connections

#define WIFI_AP_BEACON_INTERVAL 100 //AP mode beacon interval in ms
#define WIFI_AP_IP             "192.168.0.1" //AP default IP address 
#define WIFI_AP_GATEWAY        "192.168.0.1" //AP default gateway
#define WIFI_AP_NETMASK        "255.255.255.0" //AP default netmask
#define WIFI_AP_BANDWIDTH      WIFI_BW_HT20 //bandwidth in MH
#define WIFI_STA_POWER_SAVE    WIFI_PS_NONE //STA mode power save mode
#define MAX_SSID_LENGTH        32   //IEEE 802.11 standard maximum SSID length
#define MAX_CONNECTIONS_RETRIES 5 //Maximum number of connection retries

//netif object for the station and acess point interfaces
extern esp_netif_t *esp_netif_sta;
extern esp_netif_t *esp_netif_ap;

/**
 * Message IDs for the WiFi application task
 */
typedef enum wifi_app_message
{
    WIFI_APP_MSG_START_HTTP_SERVER = 0, //Start the HTTP server
    WIFI_APP_MSG_CONNECTING_FROM_HTTP_SERVER, //Connecting from the HTTP server
    WIFI_APP_MSG_STA_CONNECTED_GOT_IP //Station connected to the AP and got IP
} wifi_app_message_e;

/**
 * Structure for the message queue of the WiFi application task
 */
typedef struct wifi_app_queue_message
{
    wifi_app_message_e msg_id; //Message ID
} wifi_app_queue_message_t;

/**
 * sends a message to the queue
 * @param msg_id message ID to from the wifi_app_message_e enum
 * @return true if the message was sent successfully, false otherwise   
*/
BaseType_t wifi_app_send_message(wifi_app_message_e msg_id);
/**
 * start the wifi RTOS task
 * @return true if the task was created successfully, false otherwise
 */
void wifi_app_start(void);

#endif // MAIN_WIFI_APP_H