#include <stdio.h>
#include "wifi_scanner.h"
#include "analysis.h"

#define MAX_NETWORKS 50

int main() {
    WifiNetwork networks[MAX_NETWORKS];
    const char *interface = "wlan0";    // Change to your system's wireless interface name

    printf("Starting Wi-Fi scan on interface %s...\n", interface);

    int num_networks = perform_wifi_scan(interface, networks, MAX_NETWORKS);

    if (num_networks < 0) {
        fprintf(stderr, "Scan failed. Ensure you are running with sudo and the interface name is correct.\n");
        return 1;
    }

    printf("Scan complete. Found %d networks:\n", num_networks);
    printf("-------------------------------------------------------------------\n");
    printf("%-34s %-18s %-8s %-8s\n", "SSID", "MAC Address", "Channel", "Signal (dBm)");
    printf("-------------------------------------------------------------------\n");

    for (int i = 0; i < num_networks; i++) {
        printf("%-34s %-18s %-8d %-8d\n",
               networks[i].ssid,
               networks[i].mac_address,
               networks[i].channel,
               networks[i].signal_strength);
    }
    printf("-------------------------------------------------------------------\n");

    analyze_channel_congestion(networks, num_networks);

    return 0;
}