#pragma once

//Program
void FunGambling();

//Feature
void show_menu();

void choose(char choice[], bool &invalid_choice, bool &game_continue);

void uncapitalize_word(char sentence[]);

void add();

bool add_sentence(char reward[]);

bool quantity_increase_by_one();

void remove();

void check();

void roll();

void create_quantityFile();

void create_dataFile();

void check_files();