#include "ClassificationYard.h"
#include <iostream>

ClassificationYard::ClassificationYard() {}
ClassificationYard::~ClassificationYard() { clear(); }

WagonList &ClassificationYard::getBlockTrain(int destination, int cargoType)
{
    return blockTrains[destination][cargoType];
}

WagonList *ClassificationYard::getBlocksFor(Destination dest)
{
    return blockTrains[static_cast<int>(dest)];
}

// Inserts vagon to the corract place at the yard
void ClassificationYard::insertWagon(Wagon *w)
{
    if (!w)
        return;
    int dest = static_cast<int>(w->getDestination());
    int cargo = static_cast<int>(w->getCargoType());
    blockTrains[dest][cargo].insertSorted(w);
}

// Merges multiple blocks into a train while keeping blocks grouped
Train *ClassificationYard::assembleTrain(Destination dest, const std::string &trainName)
{
    // TODO: Collect wagons of the same destination and assemble them into a single Train.

    /**
     * - Blocks of the same cargo type must remain grouped together.
     * - These groups must be appended to the train in descending order
     *   based on their heaviest wagon.
     * - Hazardous cargo (e.g., OIL) must always be placed at the very end of the train,
     *   and only one hazardous block can be included per train.*/
    Train* newTrain=new Train(trainName,dest);

    WagonList* wagonsInDest=getBlocksFor(dest);
    int destInt=static_cast<int>(dest);

    int hazardInt=static_cast<int>(CargoType::HAZARDOUS);
    WagonList& hazardWagons=blockTrains[destInt][hazardInt];

    for(int i=0; i<NUM_CARGOTYPES_INT; ++i){
        WagonList* heaviestWagons=nullptr;
        int maxWeight=-1;
        int heaviestInt=-1;

        for(int j=0;j<NUM_CARGOTYPES_INT;++j){
            if(j==hazardInt){ 
                continue;
            }
             WagonList& currentWagons=wagonsInDest[j];
            if(!(currentWagons.isEmpty()) && currentWagons.getFront()->getWeight()>maxWeight){
                maxWeight=currentWagons.getFront()->getWeight();
                heaviestWagons=&currentWagons;
                heaviestInt=j;
            }
        }
        
        if(heaviestWagons!=nullptr){
            newTrain->appendWagonList(*heaviestWagons);
            maxWeight=-1;
        }else{
            break;
        }
    }

    if(!(hazardWagons.isEmpty())){
        Wagon* hazardWagon=hazardWagons.detachById(hazardWagons.getFront()->getID());
        newTrain->addWagonToRear(hazardWagon);
    }

    if(newTrain->getWagons().isEmpty()){
        delete newTrain;
        return nullptr;
    }
    else{
        return newTrain;
    }
}

bool ClassificationYard::isEmpty() const
{
    /** TODO: Check if the entire classification yard is empty.
     *
     * The yard is empty if every blockTrain list for all destination-cargo pairs is empty.
     */
    for(int i=0;i<NUM_DESTINATIONS_INT;++i){
        for(int j=0; j<NUM_CARGOTYPES_INT;++j){
            const WagonList& list=blockTrains[i][j];
            if(!(list.isEmpty())){
                return false;
            }
        }
    }
    return true;
}

void ClassificationYard::clear()
{
    /** TODO: Clear all wagons from the classification yard.
     *
     * Used when resetting or ending the simulation.
     */
    for(int i=0; i<NUM_DESTINATIONS_INT;++i){
        for(int j=0;j<NUM_CARGOTYPES_INT;++j){
            blockTrains[i][j].clear();
        }
    }
}

// Print function is already implemented to keep output uniform
void ClassificationYard::print() const //printYardda kullancan
{
    for (int i = 0; i < static_cast<int>(Destination::NUM_DESTINATIONS); ++i)
    {
        auto dest = destinationToString(static_cast<Destination>(i));
        std::cout << "Destination " << dest << ":\n";
        for (int j = 0; j < static_cast<int>(CargoType::NUM_CARGOTYPES); ++j)
        {
            if (!blockTrains[i][j].isEmpty())
            {
                auto type = cargoTypeToString(static_cast<CargoType>(j));
                std::cout << "  CargoType " << type << ": ";
                blockTrains[i][j].print();
            }
        }
    }
}



