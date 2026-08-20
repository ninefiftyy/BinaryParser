#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>

// REMEMBER, HEADER/MAGIC BYTE IS CALLED GPDA !!!!


int main(){

    std::ifstream file("resource.dat", std::ios::binary); // Reads file in binary

    if(!file.is_open()){
        std::cerr << "Couldn't open file\n"; // If file couldn't be open, close the program
        return -1;
    }

    // GPDA Header, doesn't matter if we dont make the char array with a size of 5 for \0, because we wont print anything in stdout
    char magicHeader[4]; 

    // Unsigned 32 bit integer that says the size (in bytes) of the .dat (or whatever we're extracting xd)
    uint32_t sizeOfFile = 0;


    file.read(magicHeader, 4); // Read 4 bytes, starting at 0x0000

    std::string magic(magicHeader, 4); // Convert to string (just for testing that we're reading the file)

    // Cursor is positioned at 0x0004, so we read the file sizeOfFile (casting from char* because read() requires a string (or char* xd))
    file.read(reinterpret_cast<char*>(&sizeOfFile), sizeof(uint32_t)); 
    
    // This warns us if we found GDPA Header
    if(magic == "GPDA"){ 
        std::cout << "GPDA found\n" << "File Size: " << sizeOfFile << std::endl; 
    } else {
        std::cout << "Couldn't found GPDA Header\n";
        std::cout << "This was found: " << magic << std::endl;
        return -1;
    }

    file.close();


    return 0;
}
