#include "analysis.h"
#include <stdio.h>
#include <string.h>

#define MAX_CHANNELS 14

void analyze_channel_congestion(const WifiNetwork *networks, int num_networks) {
    int channel_usage[MAX_CHANNELS + 1] = {0};

    for (int i = 0; i < num_networks; i++) {
        int channel = networks[i].channel;
        if (channel > 0 && channel <= MAX_CHANNELS) {
            channel_usage[channel]++;
        }
    }

    printf("\n--- Channel Congestion Analysis (2.4 GHz) ---\n");
    printf("----------------------------------------------\n");
    printf("Ch | APs | Visualization\n");
    printf("----------------------------------------------\n");

    for (int i = 1; i <= MAX_CHANNELS; i++) {
        if (channel_usage[i] > 0) {
            printf("%-2d | %-3d | ", i, channel_usage[i]);
            for (int j = 0; j < channel_usage[i]; j++) {
                printf("#");
            }
            printf("\n");
        }
    }
    printf("----------------------------------------------\n");
}