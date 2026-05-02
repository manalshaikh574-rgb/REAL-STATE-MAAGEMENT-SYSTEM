#pragma once

#include <iostream>
#include <vector>
#include <string>

using namespace std;

// ===== Helpers =====

string trim(string str);
string normalize(string str);
bool toIntSafe(string str, int &result);
bool toDoubleSafe(string str, double &result);

// ===== Base Class =====
class User {
protected:
    string name, email;
    int id;
    double balance;

public:
    User(string n, int i, double b, string e);
    virtual void displayProfile() = 0;

    void deposit(string uid, double amount);
    User& operator+=(double amount);
    void withdraw(string uid, double amount);
    void transfer(string sender, string receiver, double amount);
    void show_transactions(string uid);
};

// ===== Buyer =====
class Buyer : public User {
public:
    Buyer(string n, int i, double b, string e);
    void displayProfile() override;

    void search_properties_by_filter(string sector, string type);
    void buy_property(int property_id);
};

// ===== Seller =====
class Seller : public User {
public:
    Seller(string n, int i, double b, string e);
    void displayProfile() override;

    void listProperty(int property_id, int agent_id);
    void removeListing(int property_id);
    void view_myListings(string uid);
    void updatePropertyPrice(int property_id, double new_price);
};

// ===== Agent =====
class Agent : public User {
public:
    Agent(string n, int i, double b, string e);
    void displayProfile() override;
};

// ===== System Functions =====
vector<string> parse(string input);
User* loadUser(int uid);

// account helpers
bool userExists(string email);
int getLastId(string role);
void createAccount(string role, string name, string email);
void showUser(int uid);
void updateProfile(int uid, string newName, string newEmail);
void view_agents();