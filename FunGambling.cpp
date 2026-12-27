#include <iostream>
#include <fstream>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <thread>   
#include <chrono>   
#include "Feature.h"
#include <cstring>
#include <cstdio>
#include <iomanip>

using namespace std;
using namespace std::this_thread;
using namespace std::chrono;

void FunGambling(){
    srand(time(NULL));
    char choice[101];
    bool game_continue = true;
    bool invalid_choice = true;
    
    while(game_continue){
        show_menu();

        while(invalid_choice){
            
            while(true){
                cout << BOLD << "> ";
                cin.getline(choice,101);
                if(cin.fail()){
                    cout << ERROR_STYLE << "ERROR : too long sentence\n" << RESET;
                    cin.clear();
                    cin.ignore(1000,'\n');
                }
                else break;
            }
            cout << RESET << endl;
            
            choose(choice, invalid_choice, game_continue);
        }

        invalid_choice = true;
    }

    cout << "End" << endl;
}

void show_menu(){
    cout << BG_BLUE << BOLD << "                   Let's Roll !                  " << RESET << endl;
    cout <<  GREEN << BOLD << left << setw(15) << "[1] Roll" << RESET
         << LIGHTBLUE << BOLD << left << setw(15) << "[2] Check" << RESET
         << PURPLE << BOLD << left << setw(15) << "[3] Add" << RESET << endl;
    cout << ORANGE << BOLD << left << setw(15) << "[4] Remove" << RESET
         << RED << BOLD << left << setw(15) << "[5] Quit" << RESET << endl;
}

void choose(char choice[], bool &invalid_choice, bool &game_continue){

    uncapitalize_word(choice);

    if(strcmp(choice,"1") == 0 || strcmp(choice,"roll") == 0) roll();
    
    else if(strcmp(choice,"2") == 0 || strcmp(choice,"check") == 0) check();

    else if(strcmp(choice,"3") == 0 || strcmp(choice,"add") == 0) add();

    else if(strcmp(choice,"4") == 0 || strcmp(choice,"remove") == 0) remove();

    else if(strcmp(choice,"5") == 0 || strcmp(choice,"quit") == 0) game_continue = false;

    else{
        cout << RED<< "Invalid choice, please choose again." <<RESET << endl;
        return;
    }

    invalid_choice = false;
}

void add(){
    
    char reward[151];
    cout << DIM << "Write something \n" <<RESET;
    while(true){
        cout << "> ";
        cin.getline(reward,151);
        if(cin.fail()){
            cout << RED << "Cannot add this sentence, your sentence must be <= 150 characters. \n" << RESET;
            cin.clear();
            cin.ignore(1000,'\n');
            continue;
        }
        
        break;
    }
    check_files();
    bool cond1,cond2;
    cond1 = add_sentence(reward);
    cond2 = quantity_plus_or_minor_by_one();
    if(cond1 && cond2){
        cout << GREEN<< "Added successfully !" << RESET<< endl << endl;
    }
    else if(cond1 && !cond2){
        cout <<ERROR_STYLE << "ERROR : cannot update quantity" << RESET << endl;
    }
    else if(!cond1 && cond2){
        cout << ERROR_STYLE << "ERROR : cannot add sentence" <<RESET << endl;
    }
    else{
        cout << ERROR_STYLE << "ERROR : cannot add" << RESET << endl;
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

bool quantity_plus_or_minor_by_one(bool plus){
    int n;
    ifstream f("quantity.txt");
    if(!f.is_open()){
        cerr <<  ERROR_STYLE << "cannot open quantity.txt" << RESET << endl;
        return false;
    }
    f >> n;
    f.close();

    if(plus) n++;
    else n--;
    

    ofstream fout("quantity.txt");
    if(!fout.is_open()){
        cerr << ERROR_STYLE  << "cannot open quantity.txt" << RESET << endl;
        return false;
    }
    fout << n;
    fout.close();

    return true;
}

int get_the_quatity(){
    int n;
    check_files();
    ifstream f("quantity.txt");
    if(!f.is_open()){
        cerr << ERROR_STYLE<< "cannot open quantity.txt" << RESET << endl;
        return 0;
    }
    f >> n;
    f.close();
    return n;
}

void remove(){
    int n = get_the_quatity();
    if(n == 0){
        cout << DIM << "There is nothing to remove" << RESET << endl << endl;
        return;
    }
    check();
    int choice;
    while(true){
        choice = only_Integer_input();

        if(choice <= n && choice > 0) break;

        cout << RED << "Invalid choice, please choose again" <<RESET << endl;
    }

    ifstream fin("data.txt");
    ofstream fout("dataBuffer.txt");
    char lineBuffer[151];

    if(!fin.is_open() || !fout.is_open()){
        cerr << ERROR_STYLE << "cannot open data or databuffer" << RESET << endl;
        return;
    }

    for(int i = 1; i <= n; i++){
        fin.getline(lineBuffer,151);
        if(i == choice) continue;
        fout << lineBuffer << endl;
    }
    fin.close();
    fout.close();

    remove("data.txt");
    rename("dataBuffer.txt","data.txt");
    quantity_plus_or_minor_by_one(false);
    cout << GREEN << "remove successfully" << RESET << endl << endl;
}

int only_Integer_input(){
    char line[10];
    bool is_valid = true;
    bool is_longer_than_nothing = false;
    while(true){
        cout << "choose the number you want to remove : ";
        cin.getline(line,10);

        if(cin.fail()){ //trường hợp nhập quá dài
            cin.clear();
            cin.ignore(1000,'\n');
            cout << RED << "Too long, please type again" << RESET << endl;
            continue;
        }
        
        for(int i = 0; line[i] != '\0' ;i++){ //check xem nếu có ký tự không hợp lệ
            is_longer_than_nothing = true;
            if(line[i] < '0' || line[i] >'9'){
                is_valid = false;
                break;
            }
        }

        if(is_valid && is_longer_than_nothing) break; //nhập hợp lệ

        cout << RED << "Invalid number, please type again\n" << RESET;
        is_valid = true;
        is_longer_than_nothing = false;
    }

    return string_to_integer(line);
}

int string_to_integer(char number[]){
    int ten = 1;
    int sum = 0;
    for(int i = strlen(number)-1; i >= 0; i--){
        sum = (number[i] - 48) * ten + sum;
        ten = ten * 10;
    }
    return sum;
}

void check(){
    check_files();
    ifstream f("data.txt");
    if(!f.is_open()){
        cerr << RED << "cannot open data.txt" << RESET << endl;
        return;
    }
    char line[151];
    int i = 1;
    cout << BOLD << "======================= List =======================" << endl;
    while(f.getline(line,150)){
        cout << i << ". " << line << endl;
        i++;
    }
    cout << RESET;
    cout << endl;
}

void roll(){
    int n = get_the_quatity();
    if(n == 0){
        cout << DIM << ITALIC << "There is nothing to roll" << RESET << endl << endl;
        return;
    }
    
    int random = rand() % n + 1 ;

    char line[151];
    ifstream f("data.txt");
    if(!f.is_open()){
        cerr << ERROR_STYLE << "cannot open data.txt" << RESET << endl;
        return;
    }

    for(int i = 1; i <= n; i++){
        f.getline(line,151);
        if(i == random){
            cout << BOLD << BLACK << BG_GOLD << " Your reward is " << RESET << flush;
            int sec = 20;
            for(int i = 0; i < 40 ;i++){
                sleep_for(milliseconds(sec));
                cout << YELLOW << "." << flush;
                sec = 0.28*i*i;
            }
            cout << " ";
            cout << BOLD << BLACK << BG_GOLD << " "<< line << " !!! "  << RESET << endl << endl;
            break;
        }
    }
    f.close();
}

void create_quantityFile(){
    ofstream file("quantity.txt");
    if(!file.is_open()){
        cerr << ERROR_STYLE << "Cannot open quantity.txt" <<RESET << endl;
        return;
    }
    file << "0";
    file.close();
}

void create_dataFile(){
    ofstream file("data.txt");
    if(!file.is_open()){
        cerr << ERROR_STYLE << "Cannot open data.txt" << RESET << endl;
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

