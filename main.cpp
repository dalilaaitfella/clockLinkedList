#include <iostream>
#include <fstream>
#include "clock.h"
#include "orderedLinkedList.h"

int main()
{
    orderedLinkedList<clockType> clockList;

    std::ifstream infile("input1.txt");
    if (!infile)
    {
        std::cout << "Error opening input file." << std::endl;
        return 1;
    }

    int h, m, s;
    int typeInt;
    std::string ampmStr;
    hourType hType;
    amPmType tod;

    for (int i = 0; i < 5; i++)
    {
        infile >> h >> m >> s >> typeInt >> ampmStr;

        hType = (typeInt == 12) ? TWELVE : TWENTYFOUR;
        tod = (ampmStr == "AM") ? AM : PM;

        clockType c(h, m, s, hType, tod);

        clockList.insert(c);
    }

    std::cout << "Ordered clocks:" << std::endl;
    clockList.print(std::cout);

    infile.close();
    return 0;
}