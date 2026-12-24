#include <iostream>
#include <fstream>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include "Feature.h"
#include <cstring>

using namespace std;

void FunGambling(){
    char choice[101];
    bool game_continue = true;
    bool invalid_choice = true;
    
    while(game_continue){
        show_menu();

        while(invalid_choice){
            cin.getline(choice,101);
            choose(choice, invalid_choice, game_continue);
        }

        invalid_choice = true;
    }

    cout << "End" << endl;
}

void show_menu(){
    cout << "Let's Roll !" << endl;
    cout << "[1] Roll"     << endl;
    cout << "[2] Check"    << endl;
    cout << "[3] Add"      << endl;
    cout << "[4] Remove"   << endl;
    cout << "[5] Quit"     << endl << endl;
    cout << "> ";
}

void choose(char choice[], bool &invalid_choice, bool &game_continue){
    uncapitalize_word(choice);
    if(strcmp(choice,"1") == 0 || strcmp(choice,"roll") == 0){
        //choice 1
        cout << "test 1 ok" << endl;
    }
    else if (strcmp(choice,"2") == 0 || strcmp(choice,"check") == 0){
        //choice 2
        cout << "test 2 ok" << endl;
    }
    else if(strcmp(choice,"3") == 0 || strcmp(choice,"add") == 0){
        //choice 3
        cout << "test 3 ok" << endl;
    }
    else if(strcmp(choice,"4") == 0 || strcmp(choice,"remove") == 0){
        //choice 4
        cout << "test 4 ok" << endl;
    }
    else if(strcmp(choice,"5") == 0 || strcmp(choice,"quit") == 0){
        //choice 5
        cout << "test 5 ok" << endl;
        game_continue = false;
    }
    else{
        cout << "Invalid choice, please choose again." << endl;
        cout << "> ";
        return;
    }

    invalid_choice = false;
}

void uncapitalize_word(char sentence[]){
    for(int i = 0; sentence[i] != '\0'; i++){
        if(sentence[i] >= 'A' && sentence[i] <= 'Z'){
            sentence[i] = sentence[i] + 32;
        }
    }
}

