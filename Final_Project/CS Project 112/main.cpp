#include "user.h"
#include "cli_engine.h"
#include "command_handler.h"             //header files

#include <iostream>
#include <string>

using namespace std;

int main(){

    string input;
    cout<<endl;

    ASCII();  //shows ASCII art for ral estate


    cout<<endl<<"Type \"user_commands\" to see User Commands!"<<endl;
    cout<<"Type \"property_commands\" to see Property Commands!"<<endl;
    cout<<"Type \"market_commands\" to see Market Commands!"<<endl;

    cout<<"Type \"chatbot\" or \"Help\" to open AI Chatbot!"<<endl;

    while(true){

        setupDirectories();
        
        cout<<endl;
        cout << "Enter your Command:-> ";
        getline(cin, input);

        if (input.empty()){
            continue;
        }

        vector<string> cmd = parse(input);    //parsing of input

        handle(cmd);
    }

    return 0;
}

/* ===== Compile and Run Command =====

g++ main.cpp user.cpp market_system.cpp tcp_client.cpp cli_engine.cpp command_handler.cpp -o main -lws2_32
.\mains

*/


/* ====== USER Commands =====

create_account buyer Ali aligmail.com
create_account seller Ahmed ahmed@gmail.com
create_account agent Sara sara@gmail.com
show 1001
update_profile 1001 Ali_new  ali.khan(new)@gmail.com
transaction_history 1001
deposit 1001 100000
withdraw 1001 50000
transfer 1001 2001 1000
list_property 2001 3001 100
remove_listing 2002 103
view_my_listings 2001
buy_property 1001 101
update_property_price 2001 101 7600000
search_property_by_filter 1001 SectorA House
exit

*/

/*  ===== Property Commands =====

add_property House DHA 5000000 2500 5 Bad 2001
add_property Apartment Bahria 3000000 1200 3 Excellent 2001
add_property Commercial Gulberg 10000000 5000 2 Good 2001
list_properties
display_property 101
house_details 101
renovate 101 200000
upgrade_room 101 50000
price_per_sqft 101
calculate_price 101
yearly_maintenance 102
yearly_maintenance 103
list_sectors

*/

/*   ===== Market Commands =====

add_sector SECTOR-H
display_sectors
simulate_market
market_sectors
apply_shock
show_market
help

*/