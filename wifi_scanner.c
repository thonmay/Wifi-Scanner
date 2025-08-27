#include "wifi_scanner.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <iwlib.h>
#include <unistd.h> 
#include <errno.h>

int perform_wifi_scan(const char *interface, WifiNetwork *networks, int max_networks) {
    int sock;
    struct iwreq wrq;
    struct iw_range range;
    char buffer[IW_SCAN_MAX_DATA];
    int networks_found = 0;

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        return -1;
    }

    strncpy(wrq.ifr_name, interface, IFNAMSIZ - 1);

    if (ioctl(sock, SIOCSIWSCAN, &wrq) < 0) {
        if (errno != EBUSY) {
            perror("ioctl(SIOCSIWSCAN)");
            close(sock);
            return -1;
        }
    }

    sleep(2);

    wrq.u.data.pointer = buffer;
    wrq.u.data.length = IW_SCAN_MAX_DATA;
    wrq.u.data.flags = 0;
    if (ioctl(sock, SIOCGIWSCAN, &wrq) < 0) {
        perror("ioctl(SIOCGIWSCAN)");
        close(sock);
        return -1;
    }

    close(sock); 

    struct iw_event iwe;
    struct stream_descr stream;
    iw_init_event_stream(&stream, buffer, wrq.u.data.length);

    while (iw_extract_event_from_stream(&stream, &iwe, IW_WIRELESS_EVS_VERSION) > 0) {
        if (iwe.cmd == SIOCGIWAP) {
            if (networks_found < max_networks) {
                sprintf(networks[networks_found].mac_address, "%02X:%02X:%02X:%02X:%02X:%02X",
                        (unsigned char)iwe.u.ap_addr.sa_data[0], (unsigned char)iwe.u.ap_addr.sa_data[1],
                        (unsigned char)iwe.u.ap_addr.sa_data[2], (unsigned char)iwe.u.ap_addr.sa_data[3],
                        (unsigned char)iwe.u.ap_addr.sa_data[4], (unsigned char)iwe.u.ap_addr.sa_data[5]);
                networks_found++;
            }
        }
        else if (iwe.cmd == SIOCGIWESSID) {
            if (networks_found > 0) {
                char ssid[IW_ESSID_MAX_SIZE + 1];
                if (iwe.u.essid.pointer && iwe.u.essid.length) {
                    memcpy(ssid, iwe.u.essid.pointer, iwe.u.essid.length);
                    ssid[iwe.u.essid.length] = '\0';
                    strncpy(networks[networks_found - 1].ssid, ssid, 32);
                    networks[networks_found - 1].ssid[32] = '\0';
                }
            }
        }
        else if (iwe.cmd == SIOCGIWFREQ) {
            if (networks_found > 0) {
                networks[networks_found - 1].channel = iw_freq2int(&(iwe.u.freq));
            }
        }
        else if (iwe.cmd == IWEVQUAL) {
            if (networks_found > 0) {
                if (iwe.u.qual.updated & IW_QUAL_DBM) {
                    networks[networks_found - 1].signal_strength = iwe.u.qual.level - 256;
                }
            }
        }
    }
    return networks_found;
}