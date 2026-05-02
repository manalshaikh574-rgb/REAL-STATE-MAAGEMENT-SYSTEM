#ifndef MARKET_SYSTEM_H
#define MARKET_SYSTEM_H

#include <string>
using namespace std;

class Sector {
public:
    void addSector(string sector_name);
    void displayAll();
};

class Market {

    private:
    Sector sectorManager;   //composition(Market owns a sector obj)

    public:
    Market();
    void saveMarketData(double demand, double supply, double interest);
    void simulateMarket();
    void applyEconomicShock();                  //functions of markket ans sector model 
    void showMarket();
    void showMarketwithSectors();
};



#endif