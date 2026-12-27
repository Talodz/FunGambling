#pragma once

#define RESET   "\033[0m"
#define DIM "\033[2m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define BLUE "\033[34m"
#define PURPLE  "\033[35m"
#define ORANGE      "\033[38;5;208m"
#define YELLOW "\033[33m"
#define LIGHTBLUE "\033[36m"
#define BOLD      "\033[1m"
#define ITALIC "\033[3m"
#define UNDERLINE "\033[4m"
#define BG_RED    "\033[41m"
#define BG_BLUE   "\033[44m"
#define BG_GOLD        "\033[48;2;255;215;0m"
#define ERROR_STYLE   "\033[1;37;41m" 
#define BLACK          "\033[30m"


//Program
void FunGambling();

//Feature
void show_menu();

void choose(char choice[], bool &invalid_choice, bool &game_continue);

void uncapitalize_word(char sentence[]);

void add();

bool add_sentence(char reward[]);

bool quantity_plus_or_minor_by_one(bool plus = true);

int get_the_quatity();

void remove();

int only_Integer_input();

int string_to_integer(char number[]);

void check();

void roll();

void create_quantityFile();

void create_dataFile();

void check_files();