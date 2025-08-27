# Wi-Fi Scanner in C

A command-line utility for scanning 802.11 networks on Linux and analyzing channel congestion. This tool is written in pure C and interfaces directly with the Linux wireless extensions.

## Features

*   Lists nearby Wi-Fi networks with their SSID, BSSID, channel, and signal strength (RSSI).
*   Performs and displays a channel congestion analysis for the 2.4 GHz band.
*   Directly interfaces with kernel wireless drivers via `iwlib`.


*   **Language:** Written in C (C11) 
*   **System Interfacing:** Utilizes the `iwlib` library to communicate with the kernel via `ioctl` system calls. This approach was chosen over parsing the output of external tools (like `nmcli` or `iw`) for greater robustness and efficiency.
*   **Modular Design:** The code is structured with a clear separation of concerns:
    *   `wifi_scanner.c`: Handles the low-level data acquisition from the wireless hardware.
    *   `analysis.c`: Responsible for processing the raw scan data to generate insights.
    *   `main.c`: Serves as the application entry point and handles user-facing output.

## System Requirements

*   A Linux-based operating system.
*   `gcc` and `make`.
*   `libiw-dev` (development headers for the wireless tools library).

## Building and Running

1.  **Install Dependencies (Debian/Ubuntu):**
    ```bash
    sudo apt-get update
    sudo apt-get install build-essential libiw-dev
    ```

2.  **Clone the Repository:**
    ```bash
    git clone Wifi-Scanner
    cd Wifi-Scanner 
    ```

3.  **Configure the Network Interface:**
    Before compiling, you may need to edit `main.c` and change the `interface` variable from `"wlan0"` to your system's wireless interface name. You can find the correct name by running `iwconfig`.

4.  **Compile:**
    Simply run `make`.
    ```bash
    make
    ```

5.  **Run:**
    Network scanning requires root privileges.
    ```bash
    sudo ./scanner
    ```
    Alternatively, you can use the provided Makefile rule:
    ```bash
    make run
    ```
