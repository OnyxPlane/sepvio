#include <iostream>
#include "../inc/sepvio.hpp"
using namespace std;
using namespace sepvio;

#define FILE_PATH "data/logs.csv"
#define HEADER {"ID","Name","Gender","Address","Phone Number"}

int main(void){
    deleteFile(FILE_PATH);
    return 0;
}