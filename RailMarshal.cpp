#include "RailMarshal.h"
#include <iostream>
#include <sstream>
#include <algorithm>

RailMarshal::RailMarshal()
{
    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i) {
        departureYard[i] = TrainTrack(static_cast<Destination>(i));
    }
    // TODO: Initialize each track in the departure yard.
    // Each TrainTrack corresponds to one Destination.
}

RailMarshal::~RailMarshal()
{
    // TODO: Cleanup remaining trains, prevent memory leaks
    getClassificationYard().clear();
    for(int i=0; i<NUM_DESTINATIONS_INT; ++i){
        TrainTrack& track=departureYard[i];
        while(!track.isEmpty()){
            Train* trainToClear=track.departTrain();
            delete trainToClear;
        }
    }
}

// Getter (ready)
ClassificationYard &RailMarshal::getClassificationYard()
{
    return classificationYard;
}

// Getter (ready)
TrainTrack &RailMarshal::getDepartureYard(Destination dest)
{
    int idx = static_cast<int>(dest);
    return departureYard[idx];
}

void RailMarshal::processCommand(const std::string &line)
{
    // TODO: Parse user commands from input lines.
    std::string command;
    std::istringstream iss(line);
    iss>> command;

    if(command=="ADD_WAGON"){
        std::string  cargoStr, destStr;
        int id, weight, maxCouplerLoad;
        if(iss>>id >> cargoStr >>  destStr >> weight >> maxCouplerLoad){
            CargoType cargo=parseCargo(cargoStr);
            Destination dest=parseDestination(destStr);
            Wagon* wagon=new Wagon(id,cargo,dest,weight,maxCouplerLoad);
            getClassificationYard().insertWagon(wagon);
            std::cout <<"Wagon "<< *wagon << " added to yard."<<std::endl;
        } 
        else{
           
            std::cout << "Error: Invalid ADD_WAGON parameters.\n";
        }
    } 
    else if(command=="REMOVE_WAGON")
    {
        int id;
        if(!(iss>> id)){
            std::cout << "Error: Invalid REMOVE_WAGON parameters.\n";
            return;
        }
        for (int i = 0; i < static_cast<int>(Destination::NUM_DESTINATIONS); ++i){
             for (int j = 0; j < static_cast<int>(CargoType::NUM_CARGOTYPES); ++j){
                WagonList& list=getClassificationYard().getBlockTrain(i,j);
                if(!list.isEmpty()){
                    Wagon* toRemove=list.detachById(id);
                    if(toRemove!=nullptr){
                        delete toRemove;
                        std::cout<< "Wagon "<< id << " removed."<<std::endl;
                        return;
                    }
                }
             }
        }
        std::cout<<"Error: Wagon "<<id<< " not found in yard."<<std::endl;
    }
    else if(command=="ASSEMBLE_TRAIN"){
        std::string destStr;
        if(!(iss>>destStr)){
            std::cout << "Error: Invalid ASSEMBLE_TRAIN parameters.\n";
            return;
        }
        Destination dest=parseDestination(destStr);
        TrainTrack& track=getDepartureYard(dest);

        std::string trainName=track.generateTrainName();
        Train* newTrain=getClassificationYard().assembleTrain(dest,trainName);
        
        if (newTrain == nullptr) { 
            std::cout << "No wagons to assemble for " << destStr << std::endl; //
            return;
        }
        int splitCounter = 1; //
        Train* trainToCheck = newTrain; //
        Train* nextTrainToCheck = nullptr; 

        while (trainToCheck != nullptr) {
            Train* splitTrain = trainToCheck->verifyCouplersAndSplit(splitCounter); 
            if (splitTrain != nullptr) {
                splitCounter++;
                trainToCheck->setNext(nextTrainToCheck); //
                nextTrainToCheck = trainToCheck;
                trainToCheck = splitTrain;
            }
            else {
                track.addTrain(trainToCheck); 
                if (trainToCheck->getName().find("_split_") != std::string::npos) {
                    std::cout << "Train " << trainToCheck->getName() << " assembled after split with " << trainToCheck->getWagons() << " wagons." << std::endl; 
                } else {
                    std::cout << "Train " << trainToCheck->getName() << " assembled with " << trainToCheck->getWagons() << " wagons." << std::endl; 
                }
                trainToCheck = nextTrainToCheck;
                if (nextTrainToCheck != nullptr) {
                    nextTrainToCheck = nextTrainToCheck->getNext(); 
                }
            }
        }
    }else if(command=="DISPATCH_TRAIN"){
        std::string destStr;
        if(!(iss>>destStr)){
            std::cout << "Error: Invalid DISPATCH parameters.\n";
            return;
        }
        Destination dest=parseDestination(destStr);
        dispatchFromTrack(dest);
    }
    else if(command=="PRINT_YARD"){
        std::cout << "--- classification Yard ---\n";
        getClassificationYard().print();
    }
    else if(command=="PRINT_TRACK"){
        std::string destStr;
        if(!(iss>>destStr)){
            std::cout << "Error: Invalid PRINT_TRACK parameters.\n";
            return;
        }
        Destination dest=parseDestination(destStr);
        TrainTrack& track=getDepartureYard(dest);
        track.printTrack();
    }else if(command=="AUTO_DISPATCH"){
        std::string status;
        if(!(iss>>status) ){
            std::cout << "Error: Invalid AUTO_DISPATCH parameters.\n";
            return;
        } 
        if(status!="ON" && status!= "OFF"){
            std::cout << "Error: Invalid AUTO_DISPATCH parameters.\n";
            return;
        }
        if(status=="ON"){
            TrainTrack::autoDispatch=true;
            std::cout << "Auto dispatch enabled\n";
        }else {
            TrainTrack::autoDispatch=false;
            std::cout << "Auto dispatch disabled\n";
        }
    }else if(command=="CLEAR"){
        getClassificationYard().clear();
        for(int i=0; i<NUM_DESTINATIONS_INT; ++i){
            TrainTrack& track=departureYard[i];
            while(!track.isEmpty()){
                Train* trainToClear=track.departTrain();
                delete trainToClear;
            }
        }
        std::cout << "System cleared." << std::endl;
    }else{
        std::cout << "Error: Unknown command '" << command << "'" << std::endl;
    }
    
    // if ADD_WAGON
    // Use: std::cout << "Error: Invalid ADD_WAGON parameters.\n";
    // Use: std::cout << "Wagon " << *w << " added to yard." << std::endl;

    // if REMOVE_WAGON
    // Use: std::cout << "Error: Invalid REMOVE_WAGON parameters.\n";
    // Use: std::cout << "Wagon " << id << " removed." << std::endl;
    // Use: std::cout << "Error: Wagon " << id << " not found." << std::endl;

    // if ASSEMBLE_TRAIN
    //  Use: std::cout << "Error: Invalid ASSEMBLE_TRAIN parameters.\n";
    //  Use: std::cout << "No wagons to assemble for " << destStr << std::endl;
    //  verify couplers and possibly split (deterministic)
    //  Keep splitting the *front* train until no more overloaded couplers found
    //  create new train with same destination and name suffix
    //  use std::cout << "Train " << newTrain->getName() << " assembled after split with "
    //  << newTrain->getWagons()<< " wagons." << std::endl;
    // use std::cout << "Train " << t->getName() << " assembled with " << t->getWagons() << " wagons." << std::endl;

    // if DISPATCH_TRAIN
    //  use: std::cout << "Error: Invalid DISPATCH parameters.\n";
    //  use: std::cout << "Error: No trains to dispatch from track " << destStr << ".\n";
    //  use:  std::cout << "Dispatching " << train->getName() << " (" << t->getTotalWeight() << " tons)." << std::endl;

    // if PRINT_YARD
    //  use std::cout << "--- classification Yard ---\n";

    // if PRINT_TRACK
    //  use std::cout << "Error: Invalid PRINT_TRACK parameters.\n";

    // if AUTO_DISPATCH <ON/OFF>
    // Enable or disable automatic dispatch when weight exceeds limits.
    // std::cout << "Error: Invalid AUTO_DISPATCH parameters.\n";
    // print "Auto dispatch "enabled" / "disabled"

    // if CLEAR
    // Completely reset the system (yard + departure tracks).
    // std::cout << "System cleared." << std::endl;

    // else std::cout << "Error: Unknown command '" << cmd << "'" << std::endl;
}

void RailMarshal::dispatchFromTrack(Destination dest)
{
    // TODO: Dispatch the next train (frontmost) from the specified track.
    // std::cout << "Error: No trains to dispatch from Track " << destIndex << ".\n";
    /*std::cout << "Train " << t->getName()
              << " departed from Track " << destIndex
              << " (" << destinationToString(static_cast<Destination>(destIndex)) << ").\n";
     */
    TrainTrack& track=getDepartureYard(dest);
    if(track.isEmpty()){
        std::string destStr=destinationToString(dest);
        std::cout << "Error: No trains to dispatch from track " << destStr << ".\n";
        return;
    }
    Train* departedTrain=track.departTrain();
    if(departedTrain!=nullptr){
        std::cout << "Dispatching " << departedTrain->getName() << " (" << departedTrain->getTotalWeight() << " tons)." << std::endl;
        delete departedTrain;
    }
}

void RailMarshal::printDepartureYard() const
{
    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
    {
        std::cout << "Track " << i << " ("
                  << destinationToString(static_cast<Destination>(i)) << "):\n";
        departureYard[i].printTrack();
    }
}

// Debug helper functions
void RailMarshal::printStatus() const
{
    std::cout << "--- classification Yard ---\n";
    classificationYard.print();

    std::cout << "--- Departure Yard ---\n";
    for (int i = 0; i < static_cast<int>(Destination::NUM_DESTINATIONS); ++i)
    {
        departureYard[i].printTrack();
    }
}
