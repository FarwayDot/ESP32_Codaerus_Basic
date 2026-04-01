
#ifndef USER_WIFI_H
#define USER_WIFI_H

#ifdef __cplusplus      
extern "C" {            
#endif

#define WIFI_CONNECTED_BIT BIT0
#define WIFI_FAIL_BIT      BIT1

#define WIFI_SSID "yoshiro"
#define WIFI_PASS "advincula"

void wifi_init_station(void);

#ifdef __cplusplus      
}
#endif

#endif  