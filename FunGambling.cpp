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
            
            while(true){
                cout << "> ";
                cin.getline(choice,101);
                if(cin.fail()){
                    cout << "ERROR : too long sentence\n";
                    cin.clear();
                    cin.ignore(1000,'\n');
                }
                else break;
            }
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
}

void choose(char choice[], bool &invalid_choice, bool &game_continue){

    uncapitalize_word(choice);

    if(strcmp(choice,"1") == 0 || strcmp(choice,"roll") == 0) roll();
    
    else if(strcmp(choice,"2") == 0 || strcmp(choice,"check") == 0) check();

    else if(strcmp(choice,"3") == 0 || strcmp(choice,"add") == 0) add();

    else if(strcmp(choice,"4") == 0 || strcmp(choice,"remove") == 0) remove();

    else if(strcmp(choice,"5") == 0 || strcmp(choice,"quit") == 0) game_continue = false;

    else{
        cout << "Invalid choice, please choose again." << endl;
        return;
    }

    invalid_choice = false;
}

void add(){
    
    char reward[151];
    cout << "Write something \n";
    while(true){
        cout << "> ";
        cin.getline(reward,151);
        if(cin.fail()){
            cout << "Cannot add this sentence, your sentence must be <= 150 characters. \n";
            cin.clear();
            cin.ignore(1000,'\n');
            continue;
        }
        
        break;
    }
    check_files();
    bool cond1,cond2;
    cond1 = add_sentence(reward);
    cond2 = quantity_increase_by_one();
    if(cond1 && cond2){
        cout << "Added successfully !" << endl;
    }
    else if(cond1 && !cond2){
        cout << "ERROR : cannot update quantity" << endl;
    }
    else if(!cond1 && cond2){
        cout << "ERROR : cannot add sentence" << endl;
    }
    else{
        cout << "ERROR : cannot add" << endl;
    }
    
}

bool add_sentence(char reward[]){
    ofstream f("data.txt",ios::app);
    if(!f.is_open()){
        cerr << "cannot open data.txt" << endl;
        return false;
    }
    f << reward << endl;
    f.close();
    return true;
}

bool quantity_increase_by_one(){
    int n;
    ifstream f("quantity.txt");
    if(!f.is_open()){
        cerr << "cannot open quantity.txt";
        return false;
    }
    f >> n;
    f.close();

    n++;

    ofstream fout("quantity.txt");
    if(!fout.is_open()){
        cerr << "cannot open quantity.txt";
        return false;
    }
    fout << n;
    fout.close();

    return true;
}

void remove(){
    cout << "remove updating..." << endl;
}

void check(){
    check_files();
    ifstream f("data.txt");
    if(!f.is_open()){
        cerr << "cannot open data.txt" << endl;
        return;
    }
    char line[151];
    int i = 1;
    cout <<"=============== List ===============" << endl;
    while(f.getline(line,150)){
        cout << i << ". " << line << endl;
        i++;
    }
    cout << endl;
}

void roll(){
    cout << "roll updating..." << endl;
}

void create_quantityFile(){
    ofstream file("quantity.txt");
    if(!file.is_open()){
        cerr << "Cannot open quantity.txt" << endl;
        return;
    }
    file << "0";
    file.close();
}

void create_dataFile(){
    ofstream file("data.txt");
    if(!file.is_open()){
        cerr << "Cannot open data.txt" << endl;
        return;
    }
    file.close();
}

//mỗi khi dùng một chức năng, check_files() đảm bảo luôn có các file cần thiết để thực thi
void check_files(){
    ifstream checkQuantity("quantity.txt");
    ifstream checkData("data.txt");
    if(!checkQuantity.is_open() && !checkData.is_open()){
        create_quantityFile();
        create_dataFile();
    }
    else if(!checkQuantity.is_open() && checkData.is_open()){
        checkData.close();
        create_quantityFile();
        create_dataFile();
    }
    else if(checkQuantity.is_open() && !checkData.is_open()){
        checkQuantity.close();
        create_quantityFile();
        create_dataFile();
    }
    else{
        checkQuantity.close();
        checkData.close();
    }
}



void uncapitalize_word(char sentence[]){
    for(int i = 0; sentence[i] != '\0'; i++){
        if(sentence[i] >= 'A' && sentence[i] <= 'Z'){
            sentence[i] = sentence[i] + 32;
        }
    }
}

