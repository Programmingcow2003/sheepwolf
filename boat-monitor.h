#include "ravel/monitor.h"

void WolfArrives(int wolf_id);
void SheepArrives(int sheep_id);
void BoatReady();
void BoatDone();

typedef struct {
    int sheep_waiting;
    int wolves_waiting;
    int stb;
    int wtb;
    int valid_boat_exists;
    int boarded;
    int boat_load;
    int total_loads;
    int done;
    char travel_roster[3][5];
    tm_monitor_t mon;
    tm_monitor_cond_t sheep_board;
    tm_monitor_cond_t wolf_board;
    tm_monitor_cond_t boat_wait;
    tm_monitor_cond_t ready_to_leave;
    tm_monitor_cond_t boat_has_arrived;
    tm_monitor_cond_t ready_to_return;

} boatMonitor;

extern boatMonitor boatMon;