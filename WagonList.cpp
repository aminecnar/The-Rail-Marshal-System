#include "WagonList.h"

#include <iostream>

WagonList::~WagonList() { clear(); }

void WagonList::clear()
{
    // TODO: Delete all Wagon objects in this list and reset pointers.
    Wagon* current=front;
    Wagon* nextWagon=nullptr;
    while(current!=nullptr){
        nextWagon=current->getNext();
        delete current;
        current=nextWagon;
    }
    front=nullptr;
    rear=nullptr;
    totalWeight=0;
}

WagonList::WagonList(WagonList &&other) noexcept
{
    front=other.front;
    rear=other.rear;
    other.front=nullptr;
    other.rear=nullptr;
    other.totalWeight=0;
    // TODO: Implement move constructor.
    // Transfer ownership of 'other' list’s nodes into this list
    // and leave 'other' in an empty but valid state.
}

WagonList &WagonList::operator=(WagonList &&other) noexcept
{
    if(this != &other){
        this->clear();
        this->front=other.front;
        this->rear=other.rear;
        this->totalWeight=other.totalWeight;
        other.front=nullptr;
        other.rear=nullptr;
        other.totalWeight=0;
    }
    // Operation version of the move constructor.
    // TODO: Implement it.
    return *this;
}

Wagon *WagonList::findById(int id)
{
    // TODO: Find and return the Wagon with given ID.
    // Return nullptr if not found.
    Wagon* current=front;
    while(current!=nullptr){
        if(current->getID()==id){
            return current;
        }
        else{
            current=current->getNext();
        }
    }
    return nullptr;
}

void WagonList::addWagonToRear(Wagon *w)
{
    // TODO: Add a Wagon to the rear (end) of the list.
    // This function does not respect the weight order
    // it inserts to end regardless of the weight
    if(w==nullptr){
        return;
    }
    w->setNext(nullptr);
    if(isEmpty()){
        w->setPrev(nullptr);
        this->front=w;
        this->rear=w;
    }else{
        this->rear->setNext(w);
        w->setPrev(this->rear);
        this->rear=w;
    }
    this->totalWeight+=w->getWeight();
}

int WagonList::getTotalWeight() const { return totalWeight; }

bool WagonList::isEmpty() const
{
    // TODO: Return true if the list has no wagons.
    if(front==nullptr ){
        return true;
    }
    return false;
}

void WagonList::insertSorted(Wagon *wagon){
    totalWeight +=wagon->getWeight();
    // TODO: Insert wagon into this list in descending order of weight.
    if(front==nullptr && rear==nullptr){
        front=wagon;
        rear=wagon;
        return;
    }
     if(wagon->getWeight() > front->getWeight()){
            wagon->setNext(front);
            front->setPrev(wagon);
            front=wagon;
            return;
        }
    
    Wagon* current=front;
    while(current->getNext()!=nullptr && current->getNext()->getWeight()>wagon->getWeight()){
        current=current->getNext();
    }
    
    wagon->setPrev(current);
    wagon->setNext(current->getNext());
    
    if(current->getNext()==nullptr){
        rear=wagon;
    }
    else{
        wagon->getNext()->setPrev(wagon);
    }
     current->setNext(wagon);
}

void WagonList::appendList(WagonList &&other)
{
   // TODO: Append another WagonList to this one (merge them).
   // Use move semantics to avoid deep copies. (Double && at the parameter already makes it so)
   // 'other' should end up empty after this operation
   // At merge lists (blocks) will be protected 
   // But the one with heavier wagon at the front will be before the other list
   if(other.isEmpty()){
        return;
   }

   if(this->isEmpty()){
        this->front=other.getFront();
        this->rear=other.getRear();
        this->totalWeight+=other.getTotalWeight();
   }
   else{
        this->rear->setNext(other.getFront());
        other.getFront()->setPrev(this->rear);
        this->rear=other.getRear();
        this->totalWeight+=other.getTotalWeight();
   }
   other.front=nullptr;
   other.rear=nullptr;
   other.totalWeight=0;
}

Wagon *WagonList::detachById(int id)
{
    // TODO: Remove a specific wagon (by ID) from this list and return it.
    // Use: std::cout << "Wagon " << toRemove->id << " detached from Wagon List. " << std::endl;
    // Return nullptr if wagon not found.
    Wagon *toRemove=findById(id);
    if(toRemove!=nullptr){
        if(toRemove==front){
            front=toRemove->getNext();
        }else{
             toRemove->getPrev()->setNext(toRemove->getNext());
        }

        if(toRemove==rear){
            rear=toRemove->getPrev();
        }
        else{
           
            toRemove->getNext()->setPrev(toRemove->getPrev());
        }
        totalWeight-=toRemove->getWeight();
        toRemove->setPrev(nullptr);
        toRemove->setNext(nullptr);
        
        std::cout << "Wagon " << toRemove->getID() << " detached from Wagon List. " << std::endl;
        return toRemove;
    }
    return nullptr; 
}


WagonList WagonList::splitAtById(int id)
{
    WagonList newList; // return-by-value (will be moved automatically)
    // TODO: Split this list into two lists at the wagon with given ID.
    // The wagon with 'id' becomes the start of the new list.
    // Return the new WagonList (move return).
    // If 'id' not found, return an empty list.

    Wagon* splitWagon=findById(id);
    if(splitWagon==nullptr){
        return newList;
    }

    if(splitWagon==this->front){
        newList=std::move(*this);
        return newList;
    }

    newList.front=splitWagon;
    newList.rear=this->rear;

    Wagon* newBack= splitWagon->getPrev();
    this->rear=newBack;
    newBack->setNext(nullptr);
    splitWagon->setPrev(nullptr);

    newList.totalWeight=0;
    Wagon* current=newList.front;
    while(current!=nullptr){
        newList.totalWeight+=current->getWeight();
        current=current->getNext();
    }

    this->totalWeight-=newList.totalWeight;
    
    return newList; // moved, not copied
}

// Print is already implemented
void WagonList::print() const
{
    std::cout << *this << std::endl;
    return;
}

// << operator is already implemented
std::ostream &operator<<(std::ostream &os, const WagonList &list)
{
    if (list.isEmpty())
        return os;
    Wagon *current = list.front;
    
    while (current)
    {
        os << "W" << current->getID() << "(" << current->getWeight() << "ton)";
        if (current->getNext())
            os << " - ";
        current = current->getNext();
    }
    return os;
}
