#include <iostream>
#include "../inc/sepvio.hpp"
using namespace std;
using namespace sepvio;

#define FILE_PATH "data/logs.csv"
#define HEADER {"ID","Name","Gender","Address","Phone Number"}


int main(void){
    write(FILE_PATH, {"21", "Monda Swgan", "24", "Female", "New Cireo", "555-4343"});
    return 0;
}