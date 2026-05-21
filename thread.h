void *wolf_func(void *args);
void *sheep_func(void *args);
void *boat_func();
void delay_thread();


typedef struct{
    int sheep_id;
} SheepInfo;

typedef struct {
    int wolf_id;
} WolfInfo;

typedef struct{
    int placeholder;
} BoatInfo;