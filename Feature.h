#pragma once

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