#include <iostream>
#include <fstream>
#include <string>
#include "ReservationManager.h"
#include<stdexcept>
#include<vector>
#include "FileManager.h"
#include "rapidcsv.h"
#include "ReservableLabRoom.h"
#include <filesystem>

FileManager::FileManager(ReservationManager& reservation_manager_object) :object{ reservation_manager_object } {
    //constructor body
}
void FileManager::writingToFile() {
    std::vector<Room*> rooms = object.getRooms();
    std::ofstream out("Study_room_tracker_data.csv", std::ios::trunc);
    if (!out) {
        throw std::runtime_error("Opening the file failed");
    }
    else {
        out << "RoomNumber,Floor,Capacity,IsReserved,StudentName,StudentType\n";
        for (int i = 0; i < rooms.size(); i++) {
            out << rooms[i]->getRoomNumber() << "," << rooms[i]->getFloor() << "," << rooms[i]->getCapacity() << "," << rooms[i]->getIsReserved() << "," << rooms[i]->getPersonName() << "," << rooms[i]->getPersonType() << "\n";
            if (!out) {
                throw std::runtime_error("Writing Failure");
            }
        }
    }
    out.close();
}

void FileManager::readingFromFile() {
    if (!std::filesystem::exists("Study_room_tracker_data.csv")) { //checks whetehr the file exists or not it not it returns before reading from the file. 

        return;
    }
    try {
        rapidcsv::Document doc("Study_room_tracker_data.csv");

        size_t rowCount = doc.GetRowCount();

        for (size_t i = 0; i < rowCount; ++i) {
            int roomNumber = doc.GetCell<int>("RoomNumber", i);
            int isReserved = doc.GetCell<int>("IsReserved", i);

            std::string studentName =
                doc.GetCell<std::string>("StudentName", i);

            std::string studentType =
                doc.GetCell<std::string>("StudentType", i);

            if (isReserved == 1) {
                object.reserveRoom(roomNumber, studentName, studentType);
            }
        }
    }
    catch (const std::exception& e) {
        throw std::runtime_error(
            std::string("Reading from file failed: ") + e.what()); // goes back to the function who called this method and from their it tries to find the catch.. 
    }
}

   
//rapidcsv::Document → Loads the CSV file.
//GetCell() → Retrieves one cell.
//GetColumn() → Retrieves an entire column. It returns a vector.
//GetRowCount() → Returns the number of data rows.
