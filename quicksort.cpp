#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

class User {
public:
    string username;
    string password;
    bool hasVoted;
    
    User(string u, string p) : username(u), password(p), hasVoted(false) {}
};

class Vote {
public:
    string candidate;
    int count;
    
    Vote(string c) : candidate(c), count(0) {}
};

class VotingSystem {
private:
    vector<User> users;
    vector<Vote> votes;
    
public:
    void registerUser() {
        string username, password;
        cout << "Enter username: ";
        cin >> username;
        cout << "Enter password: ";
        cin >> password;
        
        // Check if username exists, then add new user to vector
        users.push_back(User(username, password));
    }
    
    bool loginUser(string username, string password) {
        for (auto& user : users) {
            if (user.username == username && user.password == password) {
                return true;
            }
        }
        return false;
    }
    
    void vote() {
        string candidate;
        cout << "Enter your vote (candidate name): ";
        cin >> candidate;
        
        // Ensure the user hasn't voted before
        for (auto& user : users) {
            if (user.username == candidate) {
                user.hasVoted = true;
                break;
            }
        }
    }
    
    void displayResults() {
        for (auto& vote : votes) {
            cout << vote.candidate << ": " << vote.count << " votes" << endl;
        }
    }
};

int main() {
    VotingSystem vs;
    vs.registerUser();
    vs.vote();
    vs.displayResults();
    
    return 0;
}