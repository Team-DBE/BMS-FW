idf_component_register(
    SRCS "websocket_client.c"
    INCLUDE_DIRS "."
    REQUIRES esp_event json esp_websocket_client
)