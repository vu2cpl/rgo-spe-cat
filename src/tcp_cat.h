#pragma once
// Kenwood CAT over TCP for Hamlib / WSJT-X. Call begin() once WiFi is up.
namespace tcpcat {
void begin();
int  clientCount();   // TCP CAT clients connected now (for the MQTT heartbeat)
}
