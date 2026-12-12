idf_component_register(SRCS "http_server.c" "wifi_app.c" "main.c" "rgb_led.c"
                    INCLUDE_DIRS "."
                    REQUIRES driver esp_event esp_netif esp_wifi freertos lwip nvs_flash app_update esp_timer esp_partition
                    PRIV_REQUIRES esp_http_server
                    EMBED_FILES webpage/app.css webpage/app.js webpage/favicon.ico webpage/index.html webpage/jquery-3.3.1.min.js)
