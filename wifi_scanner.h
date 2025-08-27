#ifndef WIFI_SCANNER_H
#define WIFI_SCANNER_H

typedef struct {
    char ssid[33];
    char mac_address[18];
    int channel;
    int signal_strength; // in dBm
} WifiNetwork;

int perform_wifi_scan(const char *interface, WifiNetwork *networks, int max_networks);

#endif 