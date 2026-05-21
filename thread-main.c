// -----------------------------------------------------------
// NAME : Michael Dennis User ID: mjdennis
// DUE DATE : 04/03/2026
// PROGRAM ASSIGNMENT #5
// FILE NAME : thread-main.c
// PROGRAM PURPOSE :
// This file gets user input and creates the threads for wolves, sheep and the boat
// While also initalizing monitor conditions
// It also joins all the threads when it is done and then exits
// -----------------------------------------------------------


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "pthread.h"
#include "thread.h"
#include "ravel/monitor.h"
#include "boat-monitor.h"

extern boatMonitor boatMon;



int main(int argc, char* argv[])
{

    char buffer[300];
    int len;

    //Makes sure the input is correct
    if(argc < 4)
    {
        len = snprintf(buffer, sizeof(buffer), "./prog5 w s b\n");
        write(1, buffer, len);
        exit(-1);
    }

    //Gets the variables
    int wolves_amount = atoi(argv[1]);
    int sheep_amount = atoi(argv[2]);
    int boat_trips = atoi(argv[3]);

    //Initalizes monitor
    tm_monitor_init(&(boatMon.mon), "Monitor");
    tm_monitor_cond_init(&(boatMon.sheep_board), "Sheep Board");
    tm_monitor_cond_init(&(boatMon.wolf_board), "Wolves Board");
    tm_monitor_cond_init(&(boatMon.boat_wait), "Boat Wait");
    tm_monitor_cond_init(&(boatMon.ready_to_leave), "Ready to leave");
    tm_monitor_cond_init(&(boatMon.boat_has_arrived), "Boat has arrived");
    tm_monitor_cond_init(&(boatMon.ready_to_return), "Ready to return");
    boatMon.wolves_waiting = 0;
    boatMon.sheep_waiting = 0;
    boatMon.stb = 0;
    boatMon.wtb = 0;
    boatMon.valid_boat_exists = 0;
    boatMon.boarded = 0;
    boatMon.boat_load = 1;
    boatMon.total_loads = boat_trips;
    boatMon.done = 0;




    //This will create the threads
    pthread_t wolf_ids[wolves_amount];
    pthread_t sheep_ids[sheep_amount];
    pthread_t boat;


    //Creates the wolf threads
    for(int i = 0; i < wolves_amount; i++)
    {
        WolfInfo *info = malloc(sizeof(WolfInfo));
        info->wolf_id = i + 1;
        pthread_create(&wolf_ids[i], NULL, wolf_func, info);
    }

    //Creates sheep threads
    for(int i = 0; i < sheep_amount; i++)
    {
        SheepInfo *info = malloc(sizeof(SheepInfo));
        info->sheep_id = i + 1;
        pthread_create(&sheep_ids[i], NULL, sheep_func, info);
    }

    //Creates boat thread
    pthread_create(&boat, NULL, boat_func, NULL);

    //For wolves to exit
    for(int i = 0; i < wolves_amount; i++)
    {
        pthread_join(wolf_ids[i], NULL);
    }

    //For sheep to exit
    for(int i = 0; i < sheep_amount; i++)
    {
        pthread_join(sheep_ids[i], NULL);
    }

    //For boat to exit
    pthread_join(boat, NULL);

    //Cleans everything

    tm_monitor_cond_destroy(&(boatMon.sheep_board));
    tm_monitor_cond_destroy(&(boatMon.wolf_board));
    tm_monitor_cond_destroy(&(boatMon.boat_wait));
    tm_monitor_cond_destroy(&(boatMon.ready_to_leave));
    tm_monitor_cond_destroy(&(boatMon.boat_has_arrived));
    tm_monitor_cond_destroy(&(boatMon.ready_to_return));
    tm_monitor_destroy(&(boatMon.mon));
}