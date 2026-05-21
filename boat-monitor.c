// -----------------------------------------------------------
// NAME : Michael Dennis User ID: mjdennis
// DUE DATE : 04/03/2026
// PROGRAM ASSIGNMENT #5
// FILE NAME : boat-monitor.c
// PROGRAM PURPOSE :
// This program defines functions that are inside of the monitor
// They are functions that handle how the wolf and sheep board and how the boat
// handles these animals.
// -----------------------------------------------------------


#include "boat-monitor.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <time.h>
boatMonitor boatMon;


void WolfArrives(int wolf_id)
{

    tm_monitor_enter(&(boatMon.mon));

    //First potential spot a thread can be when done is signaled to handles it leaving
    if(boatMon.done == 1)
    {
        tm_monitor_exit(&(boatMon.mon));
        pthread_exit(NULL);
    }

    //The wolf is now waiting
    printf("%*sWolf %d waits on the south bank.\n",wolf_id, "", wolf_id);
    fflush(stdout);
    boatMon.wolves_waiting++;

    //When the wolf is waiting, it checks if there is a valid boat load is available and if so tells the boat
    if((boatMon.sheep_waiting + boatMon.wolves_waiting >= 3) && !(boatMon.sheep_waiting == 1  && boatMon.wolves_waiting == 2))
    {
        boatMon.valid_boat_exists = 1;
        tm_monitor_signal_hoare(&(boatMon.mon), &(boatMon.boat_wait));

        //Second potential spot a wolf can be when done is flagged
        if(boatMon.done == 1)
        {
            tm_monitor_exit(&(boatMon.mon));
            pthread_exit(NULL);
        }
    } else {
        //If there is no valid boat load makes sure to update variable to  say so
        boatMon.valid_boat_exists = 0;
    }



    //Waits until boat is signaled to board
    if(boatMon.wtb == 0)
    {
        tm_monitor_wait_hoare(&(boatMon.mon), &(boatMon.wolf_board));
    }

    //Last place a thread can be when signal starts so leaves
    if(boatMon.done == 1)
    {
        tm_monitor_exit(&(boatMon.mon));
        pthread_exit(NULL);
    }


    //Boat is getting on the boat so updates infromation
    boatMon.wolves_waiting--;
    boatMon.wtb--;

    //Adds the wolf infromation into the travel roster
    snprintf(boatMon.travel_roster[boatMon.boarded], sizeof(boatMon.travel_roster[0]), "w%d", wolf_id);

    //Prints that the animal has boarded
    printf("%*sWolf %d boards.\n", wolf_id, "", wolf_id);
    fflush(stdout);

    boatMon.boarded++;

    //If the boat is full gets ready to leave
    if(boatMon.boarded == 3)
    {
        //Updates valid boat to make sure it is correct
        if(!((boatMon.sheep_waiting + boatMon.wolves_waiting >= 3) && !(boatMon.sheep_waiting == 1  && boatMon.wolves_waiting == 2)))
        {
            boatMon.valid_boat_exists = 0;
        }

        //Signals to the boat that it is ready to go
        tm_monitor_signal_hoare(&(boatMon.mon), &(boatMon.ready_to_leave));
    }

    //Now the threads must wait until the boat arrives
    tm_monitor_wait_hoare(&(boatMon.mon), &(boatMon.boat_has_arrived));

    //Now that they have arrived its time to fix the values;
    boatMon.boarded--;
    printf("%*sWolf %d deboards.\n",wolf_id, "", wolf_id);
    fflush(stdout);


    //If it is the last animal signal the boat that it is time to go
    if(boatMon.boarded == 0)
        tm_monitor_signal_hoare(&(boatMon.mon), &(boatMon.ready_to_return));
    
    tm_monitor_exit(&(boatMon.mon));
}

void SheepArrives(int sheep_id) 
{
    tm_monitor_enter(&(boatMon.mon));

    //First spot a sheep can be stuck
    if(boatMon.done == 1)
    {
        tm_monitor_exit(&(boatMon.mon));
        pthread_exit(NULL);
    }

    //Tells that the sheep is waiting and increments sheep waiting
    printf("%*sSheep %d waits on the south bank.\n", sheep_id, "", sheep_id);
    fflush(stdout);

    boatMon.sheep_waiting++;

    //If there is a valid boat load change the signal
    if((boatMon.sheep_waiting + boatMon.wolves_waiting >= 3) && !(boatMon.sheep_waiting == 1  && boatMon.wolves_waiting == 2))
    {
        boatMon.valid_boat_exists = 1;
        tm_monitor_signal_hoare(&(boatMon.mon), &(boatMon.boat_wait));

        //Second place a sheet can be stuck when boat is ready to leave
        if(boatMon.done == 1)
        {
            tm_monitor_exit(&(boatMon.mon));
            pthread_exit(NULL);
        }

    } else {

        //Otherwise tell the boat that there is no valid load
        boatMon.valid_boat_exists = 0;
    }


    //If there is not a place for a sheep to board wait
    if(boatMon.stb == 0)
    {
        tm_monitor_wait_hoare(&(boatMon.mon), &(boatMon.sheep_board));
    }

    //Last place a thread can get stuck
    if(boatMon.done == 1)
        {
            tm_monitor_exit(&(boatMon.mon));
            pthread_exit(NULL);
        }

    //Sheep is now on the boat! Change the values
    boatMon.sheep_waiting--;
    boatMon.stb--;

    //Adds the sheep infromation into the travel roster
    snprintf(boatMon.travel_roster[boatMon.boarded], sizeof(boatMon.travel_roster[0]), "s%d", sheep_id);

    //Prints the sheep has boarded
    printf("%*sSheep %d boards.\n", sheep_id, "", sheep_id);
    fflush(stdout);

    boatMon.boarded++;

    //If the sheep is the last animal to get one
    if(boatMon.boarded == 3)
    {

        //Before signaling makes sure there is still a valid load behind
        if(!((boatMon.sheep_waiting + boatMon.wolves_waiting >= 3) && !(boatMon.sheep_waiting == 1  && boatMon.wolves_waiting == 2)))
        {
            boatMon.valid_boat_exists = 0;
        }

        //Tell the boat its time to go
        tm_monitor_signal_hoare(&(boatMon.mon), &(boatMon.ready_to_leave));
    }

    //Now the threads must wait until the boat arrives
    tm_monitor_wait_hoare(&(boatMon.mon), &(boatMon.boat_has_arrived));

    //Now that they have arrived its time to fix the values;
    boatMon.boarded--;
    printf("%*sSheep %d deboards.\n", sheep_id, "", sheep_id);
    fflush(stdout);


    //If it is the last animal deboarding tell the boat it can return
    if(boatMon.boarded == 0)
        tm_monitor_signal_hoare(&(boatMon.mon), &(boatMon.ready_to_return));

    
    tm_monitor_exit(&(boatMon.mon));
}

void BoatReady()
{

    tm_monitor_enter(&(boatMon.mon));


    printf("***** The boat is ready to take new passengers.\n");
    fflush(stdout);


    //After this we know the load is valid because of logic of the sheep and wolves
    if(!(boatMon.valid_boat_exists))
    {
        tm_monitor_wait_hoare(&(boatMon.mon), &(boatMon.boat_wait));
    }

    //This part will select a valid boat load
    int selected_wolves = 2;
    int selected_sheep = 0;
    while(selected_wolves == 2)
    {

        //Selects the max and min possible values for sheep chosen
        int min = 3 - boatMon.sheep_waiting;
        int max = boatMon.wolves_waiting;
        if(min < 0)
            min = 0;
        if(max > 3)
            max = 3;
        selected_wolves = (rand() % (max - min + 1)) + min;
        selected_sheep = 3 - selected_wolves;
    }

    //Prints are protected by monitor already
    if(selected_wolves == 3)
    {
        printf("***** The boat starts boarding three wolves.\n");
        fflush(stdout);

    } else if(selected_wolves == 1) {
        printf("***** The boat starts boarding one wolf and two sheep.\n");
        fflush(stdout);

    } else {
        printf("***** The boat starts boarding three sheep.\n");
        fflush(stdout);

    }


    //This will wake up the correct waiting threads for their boat ride!!!
    for(int i = 0; i < selected_wolves; i++)
    {
        boatMon.wtb++;
        tm_monitor_signal_hoare(&(boatMon.mon), &(boatMon.wolf_board));

    }

    //This will wake the sheep for their ride!
    for(int i = 0; i < selected_sheep; i++)
    {
        boatMon.stb++;
        tm_monitor_signal_hoare(&(boatMon.mon), &(boatMon.sheep_board));
    }

    //Now the board will wait to board
    if(!(boatMon.boarded == 3))
    {
        tm_monitor_wait_hoare(&(boatMon.mon), &(boatMon.ready_to_leave));
    }

    //This will create the travel buffer
    char travel_buffer[2048];
    int len = snprintf(travel_buffer, sizeof(travel_buffer), "***** Boat load (%d): Passenger list (%s, %s, %s) sets off.\n",
    boatMon.boat_load, boatMon.travel_roster[0], boatMon.travel_roster[1], boatMon.travel_roster[2]);

    write(1, travel_buffer, len);
    

    tm_monitor_exit(&(boatMon.mon));
}

void BoatDone()
{
    
    tm_monitor_enter(&(boatMon.mon));

    //The boat has arrivedS
    printf("***** Boat load %d: Arrives at north bank, deboarding...\n", boatMon.boat_load);
    fflush(stdout);


    //Tell the animals they can leave
    for(int i = 0; i < 3; i++)
        tm_monitor_signal_hoare(&(boatMon.mon), &(boatMon.boat_has_arrived));

    //Wait until the last animal has left
    if(boatMon.boarded > 0)
        tm_monitor_wait_hoare(&(boatMon.mon), &(boatMon.ready_to_return));

    printf("***** Boat load %d: All passengers unloaded, returning to south bank.\n", boatMon.boat_load);
    fflush(stdout);



    //If this is the last trip tell the poor animals they can't leave :(

    if(boatMon.boat_load == boatMon.total_loads)
    {
        boatMon.done = 1;
    
        //Frees the sheep
        for(int i = 0; i < boatMon.sheep_waiting; i++)
        {
            tm_monitor_signal_hoare(&(boatMon.mon), &(boatMon.sheep_board));
        }

        //Frees the wolves
        for(int i = 0; i < boatMon.wolves_waiting; i++)
        {
            tm_monitor_signal_hoare(&(boatMon.mon), &(boatMon.wolf_board));
        }


        //Print final lines and exit
        printf("***** %d crosses have been made.\n", boatMon.boat_load);
        fflush(stdout);

        printf("***** This river cross is closed indefinitely for renovation.\n");
        fflush(stdout);


        tm_monitor_exit(&(boatMon.mon));
        pthread_exit(NULL);

    }


    //Increases boat_load for the next trip
    boatMon.boat_load++;
    tm_monitor_exit(&(boatMon.mon));
}