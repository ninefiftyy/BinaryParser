#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
#include <vector>
#include <string>

// REMEMBER, HEADER/MAGIC BYTE IS CALLED GPDA !!!!


// FileEntry is a struct that holds the information in the table (after reading
// the header (or the first line)), it will hold data, name, size, and the padding of 0

typedef struct {
    uint32_t dataOffset; // This is where the data starts, in bytes
    uint32_t grabPadding; // Grabs the bytes that are padding (bytes that have no use, just to align the data)
    uint32_t fileSize; // This is the size of the file, in bytes
    uint32_t nameOffset; // This is where the name starts, in bytes
    uint32_t nameLength; // This is the length of the name, in bytes
    std::string name;
    char* bufferName;

    // char name[100]; // Buffer of 100 because im lazy 
} FileEntry;

typedef struct {
    char magic[4]; // GPDA
    uint32_t fileSize; // Size of the entire file
    uint32_t grabPadding; // Grabs the bytes that are padding (bytes that have no use, just to align the data)
    uint32_t fileCount; // Number of files that are stored in the .dat
} Header;


int main(){

    std::ifstream file("resource.dat", std::ios::binary); // Reads file in binary

    if(!file.is_open()){
        std::cerr << "Couldn't open file\n"; // If file couldn't be open, close the program
        return -1;
    }

    // Header
    Header header;

    // Vector that will hold the file entries
    std::vector<FileEntry> fileEntries; 

    file.read(header.magic, 4); // Read 4 bytes, starting at 0x0000)

    std::string magic(header.magic, 4); // Convert to string (just for testing that we're reading the file)

    // Cursor is positioned at 0x0004, so we read the file sizeOfFile (casting from char* because read() requires a string (or char* xd))
    file.read(reinterpret_cast<char*>(&header.fileSize), sizeof(uint32_t)); 

    // Cursor is positioned at 0x0008, so we grab the padding
    file.read(reinterpret_cast<char*>(&header.grabPadding), sizeof(uint32_t));

    // Cursor is positioned at 0x000C, so we read the file count (how many files are in the .dat)
    file.read(reinterpret_cast<char*>(&header.fileCount), sizeof(uint32_t));
    
    for(int i = 0; i < header.fileCount; i++){

        // tellg() returns the current position of the cursor in the file
        std::streampos returnPos = file.tellg();
        std::cout << "Cursor in: " << returnPos << std::endl;

        FileEntry entry;
        file.read(reinterpret_cast<char*>(&entry.dataOffset), sizeof(uint32_t)); // Read the data offset
        // std::cout << "Data Offset: " << entry.dataOffset << std::endl;
        file.read(reinterpret_cast<char*>(&entry.grabPadding), sizeof(uint32_t)); // Read the padding
        file.read(reinterpret_cast<char*>(&entry.fileSize), sizeof(uint32_t)); // Read the file size
        file.read(reinterpret_cast<char*>(&entry.nameOffset), sizeof(uint32_t)); // Read the name offset

        

        // Move the cursor to the name offset, so we can read the name
        // seekg() works this way, the name offset is a pointer (or position) that indicates where the name is written
        // so, nameOffset is a number (for example 336), that indicates, at byte 336, the name is located
        file.seekg(entry.nameOffset);
        std::cout << "Cursor in (nameOffset): " << file.tellg()<< std::endl;

        // Before the actual name, there are 4 bytes that indicate the length of the name
        file.read(reinterpret_cast<char*>(&entry.nameLength), sizeof(uint32_t)); 

        entry.bufferName = new char[entry.nameLength + 1]; // Allocate memory for the name, +1 for the null terminator

        file.read(entry.bufferName, entry.nameLength); // Read the name, using the length we just read
        entry.name = std::string(entry.bufferName, entry.nameLength); // Convert to string (just for testing that we're reading the file)

        // Reads the file
        /* char ch;
        int index = 0;
        while(ch != 32){ // Reads the name until it finds a null terminator
            file.get(ch); // Gets the character at the current position of the cursor
            entry.name[index] = ch; // Assigns the character to the name array
            std::cout << "char: " << ch << std::endl; // Just for testing
            index++;
        } 

        char tmp;
        file.get(tmp);
        */
        



        fileEntries.push_back(entry); // Push the entry to the vector

        // Returns the cursor to the position where we left it
        returnPos += 16;
        file.seekg(returnPos);

    }


    // This warns us if we found GDPA Header
    if(magic == "GPDA"){ 
        std::cout << "GPDA found\n" << "File Size: " << header.fileSize << std::endl; 
        std::cout << "File Count: " << header.fileCount << std::endl;

        for(int i = 0; i < fileEntries.size(); i++){
            std::cout << "\nFile Entry " << i << ": " << std::endl;
            std::cout << "Data Offset: " << fileEntries[i].dataOffset << std::endl;
            // std::cout << "File Size: " << fileEntries[i].fileSize << std::endl;
            // std::cout << "Name Offset: " << fileEntries[i].nameOffset << std::endl;
            std::cout << "Name Length: " << fileEntries[i].nameLength << std::endl;
            std::cout << "Name: " << fileEntries[i].name << std::endl;
        }


        std::cout << "Cursor in: " << file.tellg() << std::endl;
    } else {
        std::cout << "Couldn't found GPDA Header\n";
        std::cout << "This was found: " << magic << std::endl;
        return -1;
    }

    file.close();


    return 0;
}
