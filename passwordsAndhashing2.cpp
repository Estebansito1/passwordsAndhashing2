/* The program builds on part one but replaces the std::hash with a custom has function.
 * instead of using the built in hashing library, we define our own algorithm
 * that multiplies and XORs each charactor to produce a 61 bit has value.
 *
 * just like before, each user has a username, salt, and a hashed password
 * that is created from the salt + password + pepper.
 * when logging in the program recreates the hash from the users input and compares it with
 * the stored one. If it matches access granted.
 *
 * This version demonstrates how hashing algorithms can be implemented manually.
 */

#include <iostream> // used for inputs and outputs
#include <string> // used for STD::string type
#include <unordered_map> // used for string users in a key value structured
#include <cstdint> // used for fixed size integer type like unit64_t  t=type

// myhash function, this is a custom hash function based on FNV-1a algorithm.
// It takes a string input and converts it into a 64bit integer hash value.
uint64_t myhash(const std::string& text)
    {
    uint64_t d = 2938745637200918294ULL;  // numbers before we start hashing using the FNV-1 algo.

    for (char c : text) // loop through all characters in the string
        {
        d ^= static_cast<unsigned char>(c); // XOR the hash with character, convert char to unsigned

        d *= 3872982738465ULL; //multiply it by a large prime number
        }
    return d; // the 64bit number is our hash
    }

/////////////////

// the main program
int main ()
    {
    // the pepper is hidden constant knows only to the program
    const std::string PEPPER = "WhatYouKnowAbout2pac";

    // each user in the program is connected to two pieces of data their hashed password and salt
    std::unordered_map<std::string, std::pair<uint64_t, std::string>> users;

    // users with custom hashes myhash(salt + password + pepper)
    users["esteban"] = { myhash("x1a2" + std::string("Duca@123") + PEPPER), "x1a2" };
    users["melanie"] = { myhash("t7p9" + std::string("STEMrocks!") + PEPPER), "t7p9" };
    users["vision"]  = { myhash("z8y3" + std::string("ARvizor2025") + PEPPER), "z8y3" };

    // user login
    std::cout<<"Username: ";
    std::string user;
    std::cin >> user; // ask the user to enter their name

    // search for the user
    auto it = users.find(user);
        if (it == users.end())
            {
            std::cout<<"Usr not found.\n";
            return 1; // if user is not found return 1 print the message and end program
            }
    //ask for the password
    std::cout<<"Enter password: ";
    std::string password;
    std::cin >> password;

    //now we create a new hash using the password the user just typed,
    //and the same salt and pepper tha were used when the account was first created
    uint64_t test = myhash(it->second.second + password + PEPPER);

    // compare the stored hash with the one just created
    if (test == it->second.first)
        std::cout<<"Access granted.\n";
    else
        std::cout<<"Access dennied.\n";

    }





















