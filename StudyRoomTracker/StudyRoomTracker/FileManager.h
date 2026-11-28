#pragma once
#include "PersonInformation.h"
#include "ReservationManager.h"
class FileManager {
private:
    ReservationManager& object;
    

    public:
        FileManager(ReservationManager& reservation_manager_object);
        void writingToFile();
        void readingFromFile();

        



};
