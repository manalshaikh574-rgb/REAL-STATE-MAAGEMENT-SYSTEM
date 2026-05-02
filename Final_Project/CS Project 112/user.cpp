#include "user.h"
 
#include <fstream>
#include <iostream>
#include <sstream>
#include <cstdlib>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
#include <string>
 
 
//=================== Helper Function ===================
 
string trim(string str){   //removes spaces
 
    while (!str.empty() && (str.front() == ' ' || str.front() == '\r' || str.front() == '\n'))
        str.erase(0, 1);
 
    while (!str.empty() && (str.back() == ' ' || str.back() == '\r' || str.back() == '\n'))
        str.pop_back();
 
    return str;
 
}
 
bool agentExists(int agent_id){   //check if the agent exists in the users database
 
    ifstream file("database/agents.csv");
 
    string id, name, email, sales, commission;
 
    while(getline(file,id,',') &&
          getline(file,name,',') &&
          getline(file,email,',') &&
          getline(file,sales,',') &&
          getline(file,commission)) {
 
        if(stoi(trim(id)) == agent_id){
            return true;
        }
    }
 
    return false;
}
 
string normalize(string str) {  //Uppercase to lowercase
    str=trim(str);
 
    for(char &c : str){
        if(c >= 'A' && c <= 'Z')
            c += ('a' - 'A');
 
    }
 
    return str;
}
 
//safe conversion of strings into int and double

bool toIntSafe(string str, int &result) {     
    str = trim(str);
 
    if (str.empty()) return false;
 
    try {
        result = stoi(str);
        return true;
    } catch (...) {
        return false;
    }
}
 
bool toDoubleSafe(string str, double &result) {
    str = trim(str);
 
    if (str.empty()) return false;
 
    try {
        result = stod(str);
        return true;
    } catch (...) {
        return false;
    }
}

//Gets last transactiuon id 
 
int getLastTransactionId() {
 
    ifstream file("database/transactions.csv");
 
    if (!file.is_open()) {
        return 0;
    }
 
    string tid, uid, type, amount,target;
    int last_tid = 0;
 
    while (getline(file,tid,',') &&
           getline(file,uid,',') &&
           getline(file,type,',') &&
           getline(file,amount,',') &&
           getline(file,target)) {
 
        try {
            last_tid = max(last_tid, stoi(trim(tid)));
        } catch (...) {
            continue; // skip corrupted data
        }
    }
 
    file.close();
    return last_tid;
}


//can view agents and their commison rayes and total number of sales they have done

void view_agents(){
 
    ifstream file("database/agents.csv");
 
    if(!file.is_open()){
        cout<<"Error: agents.csv not found!"<<endl;
        return;
    }
 
    string id, name, email, sales, commission;
 
    cout<<"------ Available Agents ------"<<endl;
 
    while(getline(file,id,',') &&
          getline(file,name,',') &&
          getline(file,email,',') &&
          getline(file,sales,',') &&
          getline(file,commission)){
 
        cout<<"Agent ID: "<<trim(id)<<endl;
        cout<<"Name: "<<trim(name)<<endl;
        cout<<"Total Sales: "<<trim(sales)<<endl;
        cout<<"Commission: "<<trim(commission)<<"%"<<endl;
        cout<<"-----------------------------"<<endl;
    }
 
    file.close();
}
 
 
User::User(string n, int i, double b, string e)
    : name(n), id(i), balance(b), email(e) {}


User& User::operator+=(double amount) {
    this->balance += amount;
    return *this;
}
 
////=== Deposit withdraw and transfer functions ====
 
void User::deposit(string entered_uid, double amount){

    bool found = false;

    int tid = getLastTransactionId() + 1;

    ifstream file("database/users.csv");
    ofstream temp("temp/temp.csv");
    ofstream trans("database/transactions.csv", ios::app);

    if(!file.is_open() || !temp.is_open() || !trans.is_open()){
        cout<<"Error: Could not open the file!"<<endl;
        return;
    }

    string id, role, name, email, pre_balance;

    while(getline(file,id,',') &&
          getline(file,role,',') &&
          getline(file,name,',') &&
          getline(file,email,',') &&
          getline(file,pre_balance)){

        if(trim(id) == entered_uid){

            int uid;
            double bal;


            if(!toIntSafe(id, uid) || !toDoubleSafe(pre_balance, bal)){
                continue;
            }

            // Use a dummy concrete object OR just apply logic
            bal += amount;   // ✔ simplest and correct

            found = true;

            temp << uid << "," << trim(role) << ","
                 << trim(name) << "," << trim(email) << ","
                 << bal << endl;

            trans << tid << "," << uid << ",Deposit," << amount << ",Self" << endl;
        }

        else{
            temp << id << "," << role << "," << name << "," << email << "," << pre_balance << endl;
        }
    }

    file.close();
    temp.close();
    trans.close();

    if(!found){
        cout<<"Account Not found for the entered ID!"<<endl;
        remove("temp/temp.csv");  
        return;
    }

    remove("database/users.csv");
    rename("temp/temp.csv", "database/users.csv");

    cout<<"Balance Updated for ID: "<<entered_uid<<endl;
}
 
void User::withdraw(string entered_uid, double amount){
 
        int tid=getLastTransactionId()+1;
 
        bool found=false;
 
        ifstream file("database/users.csv");
        ofstream temp("temp/temp.csv");
        ofstream trans("database/transactions.csv",ios::app);
 
        if(!file.is_open() || !temp.is_open() || !trans.is_open()){
            cout<<"Error: Could not open the file!"<<endl;
            return;
        }
 
        string id, role, name, email, pre_balance;
 
        // Checks the duplicate (EXCEPT same user)
    
        while(getline(file,id,',') &&
           getline(file,role,',') &&
           getline(file,name,',') &&
           getline(file,email,',') &&
           getline(file,pre_balance)){
 
            if(trim(id)==entered_uid){
 
                double this_acc_balance=stod(trim(pre_balance));
 
                if(amount<=this_acc_balance){
 
                    double new_balance=this_acc_balance-amount;
                    found=true;
 
                    temp<<id<<","<<trim(role)<<","
                    <<trim(name)<<","<<trim(email)<<","<<new_balance<<endl;
 
                    trans<<tid<<","<<id<<","<<"Withdraw"<<","<<amount<<","<<"Self"<<endl;
 
                }
 
                else{
                    cout<<"Error: Insufficient Balance!";
 
                    temp<<trim(id)<<","<<trim(role)<<","<<trim(name)<<","<<trim(email)<<","<<trim(pre_balance)<<endl;
                }
 
            }
 
            else{
                temp<<id<<","<<role<<","<<name<<","<<email<<","<<pre_balance<<endl;
            }
 
 
        }
 
        file.close();
        temp.close();
        trans.close();
 
        if(!found){
            cout<<"Account Not found for the entered ID!"<<endl;
            remove("temp/temp.csv");  
            return;
        }
 
        remove("database/users.csv");
        rename("temp/temp.csv", "database/users.csv");
 
        cout<<"Balnce Updated for ID: "<<entered_uid<<endl;
 
}
 
void User::transfer(string sender_id, string receiver_id, double amount){
 
        if(sender_id == receiver_id){
            cout << "Cannot transfer to same account!" << endl;
            return;
        }
 
        if(amount <= 0){
            cout<<"Invalid amount!"<<endl;
            return;
        }
 
        bool senderFound = false;
        bool receiverFound = false;
 
        int tid = getLastTransactionId()+1;
 
        ifstream file("database/users.csv");
        ofstream temp("temp/temp.csv");
        ofstream trans("database/transactions.csv", ios::app);
 
        if(!file.is_open() || !temp.is_open() || !trans.is_open()){
            cout << "Error opening file!" << endl;
            return;
        }
 
        vector<string> lines;
        string id, role, name, email, balance;
 
        while(getline(file,id,',') &&
          getline(file,role,',') &&
          getline(file,name,',') &&
          getline(file,email,',') &&
          getline(file,balance)){
 
            lines.push_back(id+","+role+","+name+","+email+","+balance);
        }
 
        file.close();
 
        for(string &line : lines){
 
            stringstream ss(line);
            string uid, r, n, e, bal;
 
            getline(ss, uid, ',');
            getline(ss, r, ',');
            getline(ss, n, ',');
            getline(ss, e, ',');
            getline(ss, bal);
 
            double current_balance = stod(trim(bal));
 
            if(trim(uid) == sender_id){
                senderFound = true;
 
            if(amount > current_balance){
                cout << "Insufficient balance!" << endl;
                remove("temp/temp.csv");
                return;
            }
 
            current_balance -= amount;
        }
 
        if(trim(uid) == receiver_id){
            receiverFound = true;
            current_balance += amount;
        }
 
            temp << uid << "," << r << "," << n << "," << e << "," << current_balance << endl;
        }
 
        temp.close();
 
        if(!senderFound || !receiverFound){
            cout << "Invalid sender or receiver ID!" << endl;
            remove("temp/temp.csv");
            return;
        }
 
    
        trans << tid << "," << sender_id << ",Transfer," << amount << "," << receiver_id << endl;
 
        trans << tid << "," << receiver_id << ",Received," << amount << "," << sender_id << endl;
 
        trans.close();
 
        remove("database/users.csv");
        rename("temp/temp.csv","database/users.csv");
 
        cout << "Transfer successful!" << endl;
 
}
 
 
//Reads the transaction files and gets all thhe transaction history of the user

void User::show_transactions(string uid){
 
        bool found=false;
 
        ifstream file("database/transactions.csv");
 
        if(!file.is_open()){
            cout<<"Error: Could not open the file!"<<endl;
            return;
        }
    
    
        string tid, id, type, amount, target;
    
 
        while (getline(file, tid, ',') &&
              getline(file, id, ',') &&
              getline(file, type, ',') &&
              getline(file, amount,',') &&
              getline(file,target)){
 
                if(uid==id){
                    found=true;
                    cout<<"User_id: "<<id<<endl;
                    cout<<"Transaction ID: "<<tid<<endl;
                    cout<<"Transaction Type: "<<type<<endl;
                    cout<<"Amount: "<<amount<<endl;
                    cout<<"Target: "<<target<<endl;
                    cout<<"------------------------------"<<endl;
                }
 
           }
 
           file.close();
 
           if(!found){
            cout<<"No Transaction with the User_Id: "<<uid<<endl;
            return;
           }
}
 
///Buyer class functions
 
Buyer::Buyer(string n,int i,double b,string e)
    : User(n,i,b,e){}
 
 
void Buyer::displayProfile(){
    cout<<"Buyer | ID: "<<id<<" | Name: "<<name<<" | Balance: "<<balance<<endl;
}
 
//search properties by the filters and budget

void Buyer::search_properties_by_filter(string prefered_sector, string prefered_type){
 
        ifstream file("database/listings.csv");
        ifstream database("database/users.csv");
 
        int acc_balance = 0;
        bool userFound = false;
 
        if(!file.is_open() || !database.is_open()){
            cout<<"Error: Could not open the files!"<<endl;
            return;
        }
 
        string id, role, name, email, balance;
 
        // Get correct user balance
        while(getline(database,id,',') &&
             getline(database,role,',') &&
             getline(database,name,',') &&
             getline(database,email,',') &&
             getline(database,balance)){
 
               if(stoi(trim(id)) == this->id){
                   acc_balance = stoi(balance);
                   userFound = true;
                   break;
                }
        }
 
        database.close();
 
        if(!userFound){
            cout<<"Error: User not found!"<<endl;
            return;
        }
 
        string prop_id, prop_owner, prop_type, sector, prop_price, status;
 
        bool found = false;
 
        while(getline(file,prop_id,',') &&
          getline(file,prop_owner,',') &&
          getline(file,prop_type,',') &&
          getline(file,sector,',') &&
          getline(file,prop_price,',') &&
          getline(file,status)){
 
            if(normalize(trim(prefered_sector)) == normalize(trim(sector)) &&
               normalize(trim(prefered_type)) == normalize(trim(prop_type)) &&
               trim(status) == "For_Sale"){
 
                int property_price=stoi(prop_price);
 
 
               if(acc_balance >= property_price){
 
                    found = true;
 
                    cout<<"Property_id: "<<prop_id<<endl;
                    cout<<"Property Owner_ID: "<<prop_owner<<endl;
                    cout<<"Property Type: "<<prop_type<<endl;
                    cout<<"Sector: "<<sector<<endl;
                    cout<<"Property Price: "<<prop_price<<endl;
                    cout<<"Current Status: "<<status<<endl;
                    cout<<"-----------------------------"<<endl;
                }
            }
        }
 
        file.close();
 
        if(!found){
            cout<<"No matching properties found based on your filters and budget."<<endl;
        }
}
 
void Buyer::buy_property(int property_id){
 
        int buyer_id = this->id;
        int seller_id = -1;
        int agent_id = -1;
        double price = 0;
        bool found = false;
 
    // ------------------ STEP 1: CHECK LISTING ------------------
        ifstream listFile("database/listings.csv");
        ofstream tempList("temp/temp_listings.csv");
 
        string pid, owner, aid, type, sector, pprice, status;
 
        while(getline(listFile,pid,',') &&
          getline(listFile,owner,',') &&
          getline(listFile,aid,',') &&
          getline(listFile,type,',') &&
          getline(listFile,sector,',') &&
          getline(listFile,pprice,',') &&
          getline(listFile,status)){
 
            int pid_val;
            double price_val;
 
            if (!toIntSafe(pid, pid_val) || !toDoubleSafe(pprice, price_val)) {
                continue;
            }
 
            if(pid_val == property_id && trim(status) == "For_Sale"){
 
                found = true;
                price = price_val;
                agent_id = stoi(trim(aid));   //  CAPTURE AGENT
 
                tempList << trim(pid) << "," << trim(owner) << "," << trim(aid) << ","
                    << trim(type) << "," << trim(sector) << ","
                    << trim(pprice) << ",Sold" << endl;
            }
        
            else{
                tempList << trim(pid) << "," << trim(owner) << "," << trim(aid) << ","
                    << trim(type) << "," << trim(sector) << ","
                    << trim(pprice) << "," << trim(status) << endl;
            }
        }
 
        listFile.close();
        tempList.close();
 
        if(!found){
            cout<<"Error: Property not found or not available!"<<endl;
            remove("temp/temp_listings.csv");
            return;
        }
 
        // ------------------ STEP 2: GET REAL OWNER ------------------
        
        ifstream propFile1("database/properties.csv");
 
        string p_id, p_type, p_sec, p_base, p_curr, p_area, p_age, p_cond, p_avail, p_owner;
 
        while(getline(propFile1,p_id,',') &&
          getline(propFile1,p_type,',') &&
          getline(propFile1,p_sec,',') &&
          getline(propFile1,p_base,',') &&
          getline(propFile1,p_curr,',') &&
          getline(propFile1,p_area,',') &&
          getline(propFile1,p_age,',') &&
          getline(propFile1,p_cond,',') &&
          getline(propFile1,p_avail,',') &&
          getline(propFile1,p_owner)){
 
            int pid_val, owner_val;
 
            if (!toIntSafe(p_id, pid_val) || !toIntSafe(p_owner, owner_val)) {
                continue;
            }
 
            if(pid_val == property_id){
                seller_id = owner_val;
                break;
            }
        }
 
        propFile1.close();
 
        if(seller_id == -1){
            cout<<"Error: Could not determine property owner!"<<endl;
            remove("temp/temp_listings.csv");
            return;
        }
 
        if(buyer_id == seller_id){
            cout<<"Error: You cannot buy your own property!"<<endl;
            remove("temp/temp_listings.csv");
            return;
        }
 
        // ------------------ STEP 3: AGENT DATA ------------------
        
        double commission_rate = 0;
        int agent_sales = 0;
        double agent_balance = 0;
 
        ifstream agentFile("database/agents.csv");
        ofstream tempAgent("temp/temp_agents.csv");
 
        string a_id, a_name, a_email, a_sales, a_comm;
 
        while(getline(agentFile,a_id,',') &&
          getline(agentFile,a_name,',') &&
          getline(agentFile,a_email,',') &&
          getline(agentFile,a_sales,',') &&
          getline(agentFile,a_comm)){
 
            int aid_val = stoi(trim(a_id));
 
            if(aid_val == agent_id){
                commission_rate = stod(trim(a_comm));
                agent_sales = stoi(trim(a_sales));
                agent_balance = 0; // will rebuild below
            }
 
            tempAgent << trim(a_id) << "," << trim(a_name) << ","
                << trim(a_email) << "," << trim(a_sales) << ","
                << trim(a_comm) << endl;
        }
 
        agentFile.close();
        tempAgent.close();
 
        // ------------------ STEP 4: UPDATE USERS ------------------
        
        ifstream userFile("database/users.csv");
        ofstream tempUser("temp/temp_users.csv");
 
        string id, role, name, email, balance;
        bool buyerFound = false, sellerFound = false;
 
        double commission = price * (commission_rate / 100.0);
        double buyerDeduction = price + commission;   // 💥 buyer pays extra commission
 
        while(getline(userFile,id,',') &&
          getline(userFile,role,',') &&
          getline(userFile,name,',') &&
          getline(userFile,email,',') &&
          getline(userFile,balance)){
 
            int uid_val;
            double bal;
 
            if (!toIntSafe(id, uid_val) || !toDoubleSafe(balance, bal)) {
                continue;
            }
 
            if(uid_val == buyer_id){
                buyerFound = true;
 
                if(bal < buyerDeduction){
                    cout<<"Error: Insufficient balance (including commission)!"<<endl;
                    remove("temp/temp_listings.csv");
                    remove("temp/temp_users.csv");
                    remove("temp/temp_agents.csv");
                    return;
                }
 
                bal -= buyerDeduction;
            }
 
            if(uid_val == seller_id){
                sellerFound = true;
                bal += price;
            }
 
            if(uid_val == agent_id){
                bal += commission;
            }
 
            tempUser << trim(id) << "," << trim(role) << "," << trim(name)
                << "," << trim(email) << "," << bal << endl;
        }
 
        userFile.close();
        tempUser.close();
 
        if(!buyerFound || !sellerFound){
            cout<<"Error: Buyer or Seller not found!"<<endl;
            remove("temp/temp_listings.csv");
            remove("temp/temp_users.csv");
            remove("temp/temp_agents.csv");
            return;
        }
 
        // ------------------ STEP 5: UPDATE PROPERTIES ------------------
        ifstream propFile2("database/properties.csv");
        ofstream tempProp("temp/temp_properties.csv");
 
        while(getline(propFile2,p_id,',') &&
          getline(propFile2,p_type,',') &&
          getline(propFile2,p_sec,',') &&
          getline(propFile2,p_base,',') &&
          getline(propFile2,p_curr,',') &&
          getline(propFile2,p_area,',') &&
          getline(propFile2,p_age,',') &&
          getline(propFile2,p_cond,',') &&
          getline(propFile2,p_avail,',') &&
          getline(propFile2,p_owner)){
 
           int pid_val;
 
            if (!toIntSafe(p_id, pid_val)) {
                continue;
            }
 
            if(pid_val == property_id){
                tempProp << trim(p_id) << "," << trim(p_type) << "," << trim(p_sec)
                    << "," << trim(p_base) << "," << trim(p_curr)
                    << "," << trim(p_area) << "," << trim(p_age)
                    << "," << trim(p_cond) << "," << trim(p_avail)
                    << "," << buyer_id << endl;
            }
        
            else{
                tempProp << trim(p_id) << "," << trim(p_type) << "," << trim(p_sec)
                    << "," << trim(p_base) << "," << trim(p_curr)
                    << "," << trim(p_area) << "," << trim(p_age)
                    << "," << trim(p_cond) << "," << trim(p_avail)
                    << "," << trim(p_owner) << endl;
            }
        }
 
        propFile2.close();
        tempProp.close();
 
        // ------------------ STEP 6: UPDATE AGENT SALES ------------------
        ifstream ag2("database/agents.csv");
        ofstream tempAg2("temp/temp_agents2.csv");
 
        while(getline(ag2,a_id,',') &&
          getline(ag2,a_name,',') &&
          getline(ag2,a_email,',') &&
          getline(ag2,a_sales,',') &&
          getline(ag2,a_comm)){
 
            int aid_val = stoi(trim(a_id));
 
            if(aid_val == agent_id){
               int new_sales = stoi(trim(a_sales)) + 1;
 
                tempAg2 << a_id << "," << a_name << "," << a_email << ","
                    << new_sales << "," << a_comm << endl;
            }
        
            else{
                tempAg2 << a_id << "," << a_name << "," << a_email << ","
                    << a_sales << "," << a_comm << endl;
            }
        }
 
        ag2.close();
        tempAg2.close();
 
        // ------------------ STEP 7: SAVE FILES ------------------
        
        remove("database/listings.csv");
        rename("temp/temp_listings.csv","database/listings.csv");
 
        remove("database/users.csv");
        rename("temp/temp_users.csv","database/users.csv");
 
        remove("database/properties.csv");
        rename("temp/temp_properties.csv","database/properties.csv");
 
        remove("database/agents.csv");
        rename("temp/temp_agents2.csv","database/agents.csv");
 
        // ------------------ STEP 8: TRANSACTION ------------------
        int tid = getLastTransactionId()+1;
 
        ofstream trans("database/transactions.csv", ios::app);
 
        trans << tid << "," << buyer_id << ",Buy_Property(Transfer)," << price << "," << seller_id << endl;
        trans << tid << "," << seller_id << ",Sell_Property(Received)," << price << "," << buyer_id << endl;
        trans << tid << "," << agent_id << ",Commission(Received)," << commission << "," << buyer_id << endl;
 
        trans.close();
 
        cout<<" Property Purchased Successfully (with agent commission)!"<<endl;
}
 
 
 
 
Seller::Seller(string n, int i, double b, string e)
        : User(n, i, b, e) {}
 
 
 
void Seller::displayProfile(){
    cout<<"Seller | ID: "<<id<<" | Name: "<<name<<" | Balance: "<<balance<<endl;
}
 
//seller list property buyer buys it

void Seller::listProperty(int new_property_id, int agent_id) {
 
        ifstream propFile("database/properties.csv");
        
        if (!propFile.is_open()) {
            cout << "Error: properties.csv not found!" << endl;
            return;
        }
 
        // ❌ CHECK AGENT FIRST
        if(!agentExists(agent_id)){
           cout << "Error: Invalid agent ID!" << endl;
           return;
        }
 
        bool propertyFound = false;
        bool ownerVerified = false;
 
        string p_id, p_type, p_sector, p_base, p_curr, p_area, p_age, p_cond, p_avail, p_owner;
 
        string final_id, final_type, final_sector, final_base;
 
        while (getline(propFile, p_id, ',') &&
           getline(propFile, p_type, ',') &&
           getline(propFile, p_sector, ',') &&
           getline(propFile, p_base, ',') &&
           getline(propFile, p_curr, ',') &&
           getline(propFile, p_area, ',') &&
           getline(propFile, p_age, ',') &&
           getline(propFile, p_cond, ',') &&
           getline(propFile, p_avail, ',') &&
           getline(propFile, p_owner)) {
 
            if (stoi(trim(p_id)) == new_property_id) {
                propertyFound = true;
 
                if (stoi(trim(p_owner)) == this->id) {
                    ownerVerified = true;
 
                    final_id = p_id;
                    final_type = p_type;
                    final_sector = p_sector;
                    final_base = p_base;
 
                    break;
                }
            }
        }
 
        propFile.close();
 
        if (!propertyFound) {
            cout << "Error: Property not found." << endl;
            return;
        }
 
        if (!ownerVerified) {
            cout << "Error: You do not own this property!" << endl;
            return;
        }
 
        ifstream listCheck("database/listings.csv");
        string l_id;
 
        while (getline(listCheck, l_id, ',')) {
 
            string clean = trim(l_id);
            
            if(!clean.empty() && stoi(clean) == new_property_id){
                cout << "Already listed!" << endl;
                return;
            }
 
            // skip rest of line
            string dummy;
            getline(listCheck, dummy);
        }
 
        listCheck.close();
 
        // ------------------ WRITE LISTING ------------------
        ofstream outFile("database/listings.csv", ios::app);
 
        outFile << trim(final_id) << ","
            << this->id << ","
            << agent_id << ","
            << trim(final_type) << ","
            << trim(final_sector) << ","
            << trim(final_base) << ","
            << "For_Sale" << endl;
 
        outFile.close();
 
        cout << "Success: Property listed with Agent: " << agent_id << endl;
}

//Remove the listings for the propertty if present in the listings.csv
 
void Seller::removeListing(int property_id){
 
        ifstream inFile("database/listings.csv");
        
        if(!inFile.is_open()) {
            cout<<"Error: No active listings found."<<endl;
            return;
        }
 
        ofstream tempFile("temp/temp_listings.csv");
        string id, owner, type, sector, price, status;
        bool found=false;
 
        while (getline(inFile, id, ',') &&
               getline(inFile, owner, ',') &&
               getline(inFile, type, ',') &&
               getline(inFile, sector, ',') &&
               getline(inFile, price, ',') && 
               getline(inFile, status)) {     
 
            string clean_id = trim(id);
            if(clean_id.empty() || !isdigit(clean_id[0])) continue;
 
            if(stoi(clean_id) == property_id && stoi(trim(owner)) == this->id){
                found = true;
                continue; 
            }
 
            else{
                tempFile<<clean_id << "," << trim(owner) << "," << trim(type) << ","
                        <<trim(sector) << "," << trim(price) << "," << trim(status) << endl;
            }
 
        }
 
        inFile.close();
        tempFile.close();
 
        if(found) {
            remove("database/listings.csv");
            rename("temp/temp_listings.csv", "database/listings.csv");
            cout << "Success: Listing for Property #" << property_id << " removed." << endl;
        }
        else{
            remove("temp/temp_listings.csv"); // Clean up the temp file
            cout << "Error: Listing not found or you are not the owner." << endl;
        }
}
 
 
void Seller::view_myListings(string uid){
 
        ifstream file("database/listings.csv");
 
        if(!file.is_open()){
            cout<<"Error: File could not be Opened!"<<endl;
            return;
        }
 
 
        string id, owner_id, agentid, type, sector, price, status;
        bool found = false;
 
        while (getline(file, id, ',') &&
               getline(file, owner_id, ',') &&
               getline(file, agentid,',') &&
               getline(file, type, ',') &&
               getline(file, sector, ',') &&
               getline(file, price, ',') && 
               getline(file, status)){
 
                if(uid==trim(owner_id)){
                    found=true;
 
                    cout<<"Propery ID: "<<id<<endl;
                    cout<<"Owner ID:: "<<owner_id<<endl;
                    cout<<"Agent Id: "<<agentid<<endl;
                    cout<<"Property Type: "<<type<<endl;
                    cout<<"Sector: "<<sector<<endl;
                    cout<<"Listing Price: "<<price<<endl;
                    cout<<"Status: "<<status<<endl;
                    cout<<"-----------------------------"<<endl;
 
                }
 
            }
 
            file.close();
 
            if(!found){
                cout<<"No Listings Found with the User_ID: "<<uid<<endl;
                return;
            }
 
}


//Updates thhe property price (if owner)

void Seller::updatePropertyPrice(int property_id, double new_price) {
        
        bool updatedInProperties = false;
        bool updatedInListings = false;
 
        // --- PART 1: Update properties.csv ---
        ifstream propIn("database/properties.csv");
 
        if (propIn.is_open()) {
 
            ofstream propTemp("temp/temp_prop.csv");
 
            string p_id, p_type, p_sec, p_base, p_curr, p_area, p_age, p_cond, p_avail, p_owner;
 
            while (getline(propIn, p_id, ',') && 
               getline(propIn, p_type, ',') &&
               getline(propIn, p_sec, ',') && 
               getline(propIn, p_base, ',') &&
               getline(propIn, p_curr, ',') &&
               getline(propIn, p_area, ',') &&
               getline(propIn, p_age, ',') &&
               getline(propIn, p_cond, ',') &&
               getline(propIn, p_avail, ',') &&
               getline(propIn, p_owner)) {
 
                int pid_val, owner_val;
 
                //  SAFE parsing
                if (!toIntSafe(p_id, pid_val) || !toIntSafe(p_owner, owner_val)) {
                    continue; // skip corrupted row
                }
 
                if (pid_val == property_id && owner_val == this->id) {
                    updatedInProperties = true;
 
                    propTemp << trim(p_id) << "," << trim(p_type) << "," << trim(p_sec) << "," 
                        << new_price << "," << new_price << "," << trim(p_area) << "," 
                        << trim(p_age) << "," << trim(p_cond) << "," << trim(p_avail) << "," 
                        << trim(p_owner) << endl;
                } 
                
                else{
 
                    propTemp << trim(p_id) << "," << trim(p_type) << "," << trim(p_sec) << "," 
                        << trim(p_base) << "," << trim(p_curr) << "," << trim(p_area) << "," 
                        << trim(p_age) << "," << trim(p_cond) << "," << trim(p_avail) << "," 
                        << trim(p_owner) << endl;
                }
            }
 
            propIn.close();
            propTemp.close();
 
            remove("database/properties.csv");
            rename("temp/temp_prop.csv", "database/properties.csv");
        }
 
        // --- PART 2: Update listings.csv ---
        ifstream listIn("database/listings.csv");
 
        if (listIn.is_open()) {
 
            ofstream listTemp("temp/temp_list.csv");
 
            string l_id, l_owner, l_type, l_sec, l_price, l_status;
 
            while (getline(listIn, l_id, ',') &&
               getline(listIn, l_owner, ',') &&
               getline(listIn, l_type, ',') &&
               getline(listIn, l_sec, ',') &&
               getline(listIn, l_price, ',') &&
               getline(listIn, l_status)) {
 
                int lid_val;
 
                // ✅ SAFE parsing
                if (!toIntSafe(l_id, lid_val)) {
                    continue;
                }
 
                if (lid_val == property_id) {
                    updatedInListings = true;
 
                    listTemp << trim(l_id) << "," << trim(l_owner) << "," << trim(l_type) << "," 
                        << trim(l_sec) << "," << new_price << "," << trim(l_status) << endl;
                } 
                
                else{
 
                    listTemp << trim(l_id) << "," << trim(l_owner) << "," << trim(l_type) << "," 
                        << trim(l_sec) << "," << trim(l_price) << "," << trim(l_status) << endl;
                }
            }
 
            listIn.close();
            listTemp.close();
 
            remove("database/listings.csv");
            rename("temp/temp_list.csv", "database/listings.csv");
        }
 
        // --- FEEDBACK ---
        if (updatedInProperties) {
 
            cout<<"Success: Price updated in Properties registry."<<endl;
 
            if(updatedInListings){
                cout << "Success: Active Listing price also updated." << endl;
            }
        } 
        
        else{
            cout << "Error: Property ID not found or you are not the owner." << endl;
        }
}
 
  
Agent::Agent(string n,int i,double b,string e)
    : User(n,i,b,e){}
 
void Agent::displayProfile(){
    cout<<"Agent | ID: "<<id<<" | Name: "<<name<<" | Balance: "<<balance<<endl;
}
 
//Input parsing into different parameters

vector<string> parse(string input) {
    stringstream ss(input);
    vector<string> cmd;
    string word;
 
    while(ss>>word){
        cmd.push_back(word);
    }
 
    return cmd;
}

//checks if the user exists in  the database
 
bool userExists(string email) {
    
    ifstream file("database/users.csv");
 
    if (!file.is_open()){
        cout<<"Error: File couldn't be Opened!"<<endl;
        return false;
    }
 
    email=normalize(email);
 
    string id, role, name, fileEmail, balance;
 
    while (getline(file, id, ',') &&
           getline(file, role, ',') &&
           getline(file, name, ',') &&
           getline(file, fileEmail, ',') &&
           getline(file, balance)) {
 
        fileEmail=normalize(fileEmail);
 
        if (fileEmail==email) {
            file.close();
            return true;
        }
 
    }
 
    return false;
}

//gets last user id (Depends upon the role)
 
int getLastId(string role) {
    
    ifstream file("database/users.csv");
    string id, r, name, email, balance;
    
    int last=0;
 
    while (getline(file,id, ',') &&
           getline(file,r, ',') &&
           getline(file,name, ',') &&
           getline(file,email, ',') &&
           getline(file,balance)) {
 
        if (trim(r)==role) {
            last=stoi(trim(id));
        }
    }
 
    if (last == 0){
 
        if(role=="buyer"){
            return 1000;
        }
        if(role=="seller"){
            return 2000;
        }
        if(role=="agent"){
            return 3000;
        }
 
    }
 
    return last;
}
 
// Creates Account if not found in the database
 
void createAccount(string role, string name, string email){
 
    email = normalize(email);
    name = trim(name);
    role = trim(role);
 
    if (userExists(email)) {
        cout<<"Email already exists!"<<endl;
        return;
    }
 
    int id = getLastId(role) + 1;
 
    ofstream file("database/users.csv", ios::app);
    file<<id<<","<<role<<","<<name<<","<<email<<",0"<<endl;
    file.close();
 
    cout<<"Account Created! ID: "<<id<<endl;
 
    if(role == "agent"){
        ofstream agentFile("database/agents.csv", ios::app);
 
        double commission_rate;
        cout<<"Enter the commission_rate: ";
        cin>>commission_rate;
 
        if(!agentFile.is_open()){
            cout<<"Warning: Could not open agents.csv"<<endl;
            return;
        }
 
        agentFile<<id<<","<<name<<","<<email<<","<<0<<","<<commission_rate<<endl;
 
        agentFile.close();
 
        cout<<"Commission Rate Added Successfully for agent: "<<name<<endl;
    }
}
 
User* loadUser(int uid) {
    ifstream file("database/users.csv");
 
    string id, role, name, email, balance;
 
    while (getline(file,id,',') &&
           getline(file,role,',') &&
           getline(file,name,',') &&
           getline(file,email,',') &&
           getline(file,balance)){
 
        int currentId=stoi(trim(id));
 
        if(currentId==uid) {
            email=trim(email);
            name=trim(name);
            
            double bal=stod(trim(balance));
 
            if(role=="buyer"){
                return new Buyer(name,uid,bal,email);
            }
 
            if(role=="seller"){
                return new Seller(name,uid,bal,email);
            }
 
            if(role=="agent"){
                return new Agent(name,uid,bal,email);
            }
             
        }
    }
 
    return nullptr;
}


//Simply displays the user data
 
void showUser(int uid) {
    User* user = loadUser(uid);
 
    if(!user){
        cout<<"Error: User not found!"<<endl;
        return;
    }
 
    user->displayProfile();
    delete user;
}
 
 
//Update profile function

void updateProfile(int uid, string newName, string newEmail) {
 
    newEmail=normalize(newEmail);
    newName=trim(newName);
 
    ifstream file("database/users.csv");
    string id, role, name, email, balance;
 
    // Checks the duplicate (EXCEPT same user)
    while (getline(file,id,',') &&
           getline(file,role,',') &&
           getline(file,name,',') &&
           getline(file,email,',') &&
           getline(file,balance)) {
 
        int currentId=stoi(trim(id));
        email=normalize(email);
 
        if(email==newEmail&&currentId!=uid) {
            cout<<"Email already in use!"<<endl;
            file.close();
            return;
        }
    }
 
    file.close();
 
    //Rewriting file
    ifstream infile("database/users.csv");
    ofstream temp("temp/temp.csv");
 
    while (getline(infile, id, ',') &&
           getline(infile, role, ',') &&
           getline(infile, name, ',') &&
           getline(infile, email, ',') &&
           getline(infile, balance)) {
 
        int currentId=stoi(trim(id));
 
        if(currentId==uid){
            temp<<currentId<<","<<trim(role)<<","
            <<newName<<","<<newEmail<<","<<trim(balance)<<endl;
        } 
 
        else{
            temp<<trim(id)<<","<<trim(role)<<","<<trim(name)
            <<","<<normalize(email)<<","<<trim(balance)<<endl;
        }
    }
 
    infile.close();
    temp.close();
 
    remove("database/users.csv");
    rename("temp/temp.csv", "database/users.csv");
 
    cout<<"Profile Updated Successfully!"<<endl;
}