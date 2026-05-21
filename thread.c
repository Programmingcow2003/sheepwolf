// -----------------------------------------------------------
// NAME : Michael Dennis User ID: mjdennis
// DUE DATE : 04/03/2026
// PROGRAM ASSIGNMENT #5
// FILE NAME : thread.c
// PROGRAM PURPOSE :
// This file defines delay thread and the general functions
// the wolves, sheep and boats will follow. It also gives
// them a smooth way to exit when done
// -----------------------------------------------------------


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include "thread.h"
#include <sched.h>
#include "boat-monitor.h"

//Delay thread from our class
void delay_thread()
{
    for(int i = 0; i < (rand()%2000) + 1; i++)
        sched_yield();
}

//Defines wolf behavor
void *wolf_func(void *args)
{

    //Gets wolf info
    WolfInfo *info = (WolfInfo*) args;

    int wolf_id = info->wolf_id;
    //Struggled to figure out how to prevent memory leaks, but info is only really used for id
    free(info);
    //Threads will exit inside so this will be fine
    while(1)
    {

        //Prints when the wizard moves the wolf to sout bank
        char buffer[500];
        int len = snprintf(buffer, sizeof(buffer), "%*sWolf %d teleports south.\n",wolf_id, "", wolf_id);
        write(1, buffer, len);

        delay_thread();

        //Handles the wolf waiting to go north and then its hunting in the north
        WolfArrives(wolf_id);
        len = snprintf(buffer, sizeof(buffer), "%*sWolf %d is hunting in the north.\n", wolf_id, "", wolf_id);
        write(1, buffer, len);
        delay_thread();
    }

    pthread_exit(NULL);

}

//Defines sheep behavior
void *sheep_func(void *args)
{

    //Gets sheep info
    SheepInfo *info = (SheepInfo*) args;

    int sheep_id = info->sheep_id;
    free(info);
    //Threads will exit inside so while(1) is fine
    while(1)
    {

        //Prints that the sheep has been teleported
        char buffer[500];
        int len = snprintf(buffer, sizeof(buffer), "%*sSheep %d teleports south.\n",sheep_id, "", sheep_id);
        write(1, buffer, len);
        delay_thread();

        //This handles the sheet waiting and traveling on the boat
        SheepArrives(sheep_id);

        //Sheep writes that it is north
        len = snprintf(buffer, sizeof(buffer), "%*sSheep %d is grazing in the north.\n",sheep_id, "", sheep_id);
        write(1, buffer, len);
        delay_thread();
    }

    pthread_exit(NULL);
}

void *boat_func()
{

    //This will write to consol that the boat thread has started
    char buffer[256];
    int len = snprintf(buffer, sizeof(buffer), "***** BOAT thread starts\n");
    write(1, buffer, len);

    //Threads will exit inside so while(1) is fine
    while(1)
    {
        delay_thread();

        //Gets the load and then starts travel
        BoatReady();
        delay_thread();

        //Handles the animals leaving the boat and its return
        BoatDone();
    }

    //Once at this point it is done so it will change bit and release all threads
    tm_monitor_enter(&(boatMon.mon));
    boatMon.done = 1;
    tm_monitor_exit(&(boatMon.mon));

    pthread_exit(NULL);


}
