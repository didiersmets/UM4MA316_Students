#include <iostream>
#include <fstream>
#include <string>

int main(int argc,char* argv[])
{
    std::ifstream myfile;
    myfile.open(argv[1]);
    std::string line;

    if (myfile.is_open() == 0)
    {
        std::cout<<"Echec à l'ouverture";
    }
    
    while (std::getline(myfile,line))
    {
        std::cout<<line<<"\n";
    }
    myfile.close();

    return 0;
}
